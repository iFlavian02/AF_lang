#include "Compiler.hpp"
#include "ErrorHandler.hpp"

#include <iostream>
#include <unordered_set>

Compiler::Compiler()
    : globalScope(new SymTable("global", nullptr)),
      currentScope(globalScope),
      runScope(nullptr),
      activeFuncScope(nullptr),
      allTables(),
      queryStack(),
      semanticErrors(0),
      syntaxErrors(0),
      runtimeError(false),
      queryCounter(0),
      inRecordDef(false),
      pendingRecordValid(false),
      pendingRecord(),
      inFuncDef(false),
      pendingFuncValid(false),
      pendingFunc(),
      currentFuncReturnType(TypeInfo::makeVoid()) {
    allTables.push_back(globalScope);
}

Compiler::~Compiler() {
    for (SymTable* table : allTables) {
        delete table;
    }
    allTables.clear();
}

void Compiler::reportError(int line, const std::string& msg) {
    std::cerr << "Semantic error at line " << line << ": " << msg << "\n";
    ++semanticErrors;
}

void Compiler::recordSyntaxError() {
    ++syntaxErrors;
}

int Compiler::getSemanticErrorCount() const {
    return semanticErrors;
}

int Compiler::getSyntaxErrorCount() const {
    return syntaxErrors;
}

bool Compiler::hasRuntimeError() const {
    return runtimeError;
}

SymTable* Compiler::getGlobalScope() const {
    return globalScope;
}

SymTable* Compiler::getCurrentScope() const {
    return currentScope;
}

SymTable* Compiler::getRunScope() const {
    return runScope;
}

const std::vector<SymTable*>& Compiler::getAllTables() const {
    return allTables;
}

bool Compiler::validateType(const TypeInfo& type, bool allowVoid, int line, const std::string& context) {
    switch (type.base) {
        case BaseType::ERROR:
            return false;
        case BaseType::VOID:
            if (!allowVoid) {
                reportError(line, "type 'void' is not allowed for " + context);
                return false;
            }
            return true;
        case BaseType::INT:
        case BaseType::FLOAT:
        case BaseType::STRING:
        case BaseType::BOOL:
            return true;
        case BaseType::RECORD:
            if (inRecordDef && type.recordName == pendingRecord.name) {
                reportError(line, "recursive field type '" + type.recordName + "' in " + context);
                return false;
            }
            if (globalScope->lookupRecord(type.recordName) == nullptr) {
                reportError(line, "undeclared record type '" + type.recordName + "' in " + context);
                return false;
            }
            return true;
        case BaseType::TABLE:
            if (globalScope->lookupRecord(type.recordName) == nullptr) {
                reportError(line, "undeclared record type '" + type.recordName + "' for table type '" + type.toString() + "' in " + context);
                return false;
            }
            return true;
    }
    reportError(line, "invalid type in " + context);
    return false;
}

void Compiler::enterRecordScope(const std::string& name, int line) {
    pendingRecord = RecordSymbol{};
    pendingRecord.name = name;
    pendingRecord.declLine = line;
    inRecordDef = true;

    if (globalScope->hasLocal(name)) {
        reportError(line, "redeclaration of identifier '" + name + "' as record in global scope");
        pendingRecordValid = false;
    } else {
        pendingRecordValid = true;
    }

    SymTable* recScope = new SymTable("record:" + name, globalScope);
    allTables.push_back(recScope);
    pendingRecord.recordScope = recScope;
    currentScope = recScope;
}

void Compiler::addRecordField(const std::string& name, const TypeInfo& type, int line) {
    if (currentScope->hasLocal(name)) {
        reportError(line, "duplicate field '" + name + "' in record '" + pendingRecord.name + "'");
        return;
    }

    bool typeOk = validateType(type, false, line, "field '" + name + "' of record '" + pendingRecord.name + "'");
    TypeInfo storedType = typeOk ? type : TypeInfo::makeError();
    Value defaultVal = typeOk ? Value::defaultFor(type, globalScope) : Value::makeError();

    currentScope->addVar(name, storedType, defaultVal, line);
    pendingRecord.fields.push_back(ParamInfo{name, storedType});
}

void Compiler::exitRecordScope() {
    if (pendingRecordValid) {
        globalScope->addRecord(pendingRecord);
    }
    inRecordDef = false;
    pendingRecordValid = false;
    pendingRecord = RecordSymbol{};
    exitScope();
}

void Compiler::beginFunc(const std::string& name, int line) {
    pendingFunc = FuncSymbol{};
    pendingFunc.name = name;
    pendingFunc.declLine = line;
    pendingFunc.returnType = TypeInfo::makeError();
    inFuncDef = true;
    currentFuncReturnType = TypeInfo::makeError();

    if (globalScope->hasLocal(name)) {
        reportError(line, "redeclaration of identifier '" + name + "' as function in global scope");
        pendingFuncValid = false;
    } else {
        pendingFuncValid = true;
    }

    SymTable* fnScope = new SymTable("func:" + name, globalScope);
    allTables.push_back(fnScope);
    activeFuncScope = fnScope;
    currentScope = fnScope;
}

void Compiler::addFuncParam(const std::string& name, const TypeInfo& type, int line) {
    if (currentScope->hasLocal(name)) {
        reportError(line, "duplicate parameter '" + name + "' in function '" + pendingFunc.name + "'");
        return;
    }

    bool typeOk = validateType(type, false, line, "parameter '" + name + "' of function '" + pendingFunc.name + "'");
    TypeInfo storedType = typeOk ? type : TypeInfo::makeError();
    Value defaultVal = typeOk ? Value::defaultFor(type, globalScope) : Value::makeError();

    currentScope->addVar(name, storedType, defaultVal, line);
    pendingFunc.params.push_back(ParamInfo{name, storedType});
}

void Compiler::finalizeFunc(const TypeInfo& returnType, int line) {
    bool typeOk = validateType(returnType, true, line, "return type of function '" + pendingFunc.name + "'");
    TypeInfo storedType = typeOk ? returnType : TypeInfo::makeError();
    pendingFunc.returnType = storedType;
    currentFuncReturnType = storedType;

    if (pendingFuncValid) {
        globalScope->addFunc(pendingFunc);
    }
}

void Compiler::enterRunScope() {
    SymTable* scope = new SymTable("run", globalScope);
    allTables.push_back(scope);
    runScope = scope;
    currentScope = scope;
}

void Compiler::enterQueryScope(const std::string& kind, const std::string& tableName, int line) {
    ++queryCounter;
    SymTable* qs = new SymTable("query:" + kind + "#" + std::to_string(queryCounter), currentScope);
    allTables.push_back(qs);

    QueryScopeInfo info;
    info.scope = qs;
    info.tableName = tableName;
    info.recordSym = nullptr;
    info.valid = false;

    VarSymbol* tblVar = currentScope->lookupVar(tableName);
    if (tblVar == nullptr) {
        reportError(line, "undeclared table '" + tableName + "' in " + kind + " query");
    } else if (tblVar->type.isError()) {
        info.valid = false;
    } else if (tblVar->type.base != BaseType::TABLE) {
        reportError(line, "'" + tableName + "' has type '" + tblVar->type.toString() + "', expected a table in " + kind + " query");
    } else {
        RecordSymbol* recSym = globalScope->lookupRecord(tblVar->type.recordName);
        if (recSym == nullptr) {
            reportError(line, "unknown record type '" + tblVar->type.recordName + "' for table '" + tableName + "' in " + kind + " query");
        } else {
            info.recordSym = recSym;
            info.valid = true;
            for (const ParamInfo& field : recSym->fields) {
                qs->addVar(field.name, field.type, Value::defaultFor(field.type, globalScope), line);
            }
        }
    }

    queryStack.push_back(info);
    currentScope = qs;
}

void Compiler::exitScope() {
    if (currentScope == activeFuncScope) {
        activeFuncScope = nullptr;
        inFuncDef = false;
        pendingFuncValid = false;
        pendingFunc = FuncSymbol{};
        currentFuncReturnType = TypeInfo::makeVoid();
    }
    if (!queryStack.empty() && queryStack.back().scope == currentScope) {
        queryStack.pop_back();
    }
    if (currentScope != nullptr && currentScope->getParent() != nullptr) {
        currentScope = currentScope->getParent();
    }
}

ASTNode* Compiler::declareVar(const std::string& name, const TypeInfo& type, ASTNode* initAST, int line) {
    if (currentScope->hasLocal(name)) {
        reportError(line, "redeclaration of identifier '" + name + "' in scope '" + currentScope->getName() + "'");
        delete initAST;
        return nullptr;
    }

    bool typeOk = validateType(type, false, line, "variable '" + name + "'");
    TypeInfo storedType = typeOk ? type : TypeInfo::makeError();
    Value defaultVal = typeOk ? Value::defaultFor(type, globalScope) : Value::makeError();
    currentScope->addVar(name, storedType, defaultVal, line);

    if (initAST == nullptr) {
        return nullptr;
    }
    if (!typeOk) {
        delete initAST;
        return nullptr;
    }

    if (!checkAssignCompatibility(name, type, initAST, line) || initAST->getTypeInfo().isError()) {
        delete initAST;
        return nullptr;
    }

    ASTNode* lhs = new ASTNode(NodeKind::ID, name, type, line);
    return new ASTNode(NodeKind::ASSIGN, ":=", type, line, {lhs, initAST});
}

ASTNode* Compiler::makeConstNode(const TypeInfo& type, const std::string& text, int line) {
    return new ASTNode(NodeKind::CONST, text, type, line);
}

ASTNode* Compiler::makeIdNode(const std::string& name, int line) {
    VarSymbol* sym = currentScope->lookupVar(name);
    if (sym == nullptr) {
        if (globalScope->lookupFunc(name) != nullptr) {
            reportError(line, "identifier '" + name + "' is a function, not a variable");
        } else if (globalScope->lookupRecord(name) != nullptr) {
            reportError(line, "identifier '" + name + "' is a record type, not a variable");
        } else {
            reportError(line, "undeclared variable '" + name + "'");
        }
        return new ASTNode(NodeKind::ID, name, TypeInfo::makeError(), line);
    }
    return new ASTNode(NodeKind::ID, name, sym->type, line);
}

ASTNode* Compiler::makeFieldAccessNode(const std::string& base, const std::string& field, int line) {
    return makeFieldAccessNode(makeIdNode(base, line), field, line);
}

ASTNode* Compiler::makeFieldAccessNode(ASTNode* baseNode, const std::string& field, int line) {
    if (baseNode == nullptr) {
        reportError(line, "invalid base expression for field access '." + field + "'");
        return new ASTNode(NodeKind::FIELD_ACCESS, "." + field, TypeInfo::makeError(), line);
    }

    std::string baseLabel = baseNode->label;
    TypeInfo baseType = baseNode->getTypeInfo();
    delete baseNode;

    std::string fullLabel = baseLabel + "." + field;
    if (baseType.isError()) {
        return new ASTNode(NodeKind::FIELD_ACCESS, fullLabel, TypeInfo::makeError(), line);
    }

    if (baseType.base != BaseType::RECORD) {
        reportError(line, "cannot access field '" + field + "' on '" + baseLabel + "' of non-record type '" + baseType.toString() + "'");
        return new ASTNode(NodeKind::FIELD_ACCESS, fullLabel, TypeInfo::makeError(), line);
    }

    RecordSymbol* recSym = globalScope->lookupRecord(baseType.recordName);
    if (recSym == nullptr) {
        reportError(line, "unknown record type '" + baseType.recordName + "' for '" + baseLabel + "'");
        return new ASTNode(NodeKind::FIELD_ACCESS, fullLabel, TypeInfo::makeError(), line);
    }

    const ParamInfo* fieldInfo = recSym->findField(field);
    if (fieldInfo == nullptr) {
        reportError(line, "record '" + recSym->name + "' has no field '" + field + "'");
        return new ASTNode(NodeKind::FIELD_ACCESS, fullLabel, TypeInfo::makeError(), line);
    }

    return new ASTNode(NodeKind::FIELD_ACCESS, fullLabel, fieldInfo->type, line);
}

ASTNode* Compiler::makeRecordLitNode(const std::string& recName, const std::vector<FieldInit>& fieldInits, int line) {
    RecordSymbol* recSym = globalScope->lookupRecord(recName);
    if (recSym == nullptr) {
        reportError(line, "undeclared record type '" + recName + "' in record literal");
        for (const FieldInit& fi : fieldInits) {
            delete fi.value;
        }
        return new ASTNode(NodeKind::RECORD_LIT, recName, TypeInfo::makeError(), line);
    }

    bool ok = true;
    std::unordered_set<std::string> seen;
    std::vector<ASTNode*> children;

    for (const FieldInit& fi : fieldInits) {
        if (!seen.insert(fi.name).second) {
            reportError(fi.line > 0 ? fi.line : line, "duplicate field '" + fi.name + "' in '" + recName + "' literal");
            delete fi.value;
            ok = false;
            continue;
        }

        const ParamInfo* expectedField = recSym->findField(fi.name);
        if (expectedField == nullptr) {
            reportError(fi.line > 0 ? fi.line : line, "record '" + recName + "' has no field '" + fi.name + "'");
            delete fi.value;
            ok = false;
            continue;
        }

        if (fi.value == nullptr) {
            reportError(fi.line > 0 ? fi.line : line, "missing initializer value for field '" + fi.name + "' in '" + recName + "' literal");
            ok = false;
            continue;
        }

        TypeInfo valType = fi.value->getTypeInfo();
        if (valType.isError()) {
            ok = false;
        } else if (valType != expectedField->type) {
            reportError(fi.line > 0 ? fi.line : line,
                        "field '" + fi.name + "' of record '" + recName + "' expects type '" +
                        expectedField->type.toString() + "', got '" + valType.toString() + "'");
            ok = false;
        }

        children.push_back(new ASTNode(NodeKind::FIELD_INIT, fi.name, expectedField->type, fi.line > 0 ? fi.line : line, {fi.value}));
    }

    for (const ParamInfo& field : recSym->fields) {
        if (seen.find(field.name) == seen.end()) {
            reportError(line, "missing field '" + field.name + "' in '" + recName + "' literal");
            ok = false;
        }
    }

    TypeInfo resultType = ok ? TypeInfo::makeRecord(recName) : TypeInfo::makeError();
    return new ASTNode(NodeKind::RECORD_LIT, recName, resultType, line, std::move(children));
}

ASTNode* Compiler::makeUnaryOpNode(const std::string& op, ASTNode* operand, int line) {
    if (operand == nullptr) {
        reportError(line, "missing operand for unary operator '" + op + "'");
        return new ASTNode(NodeKind::UNARY_OP, op, TypeInfo::makeError(), line);
    }

    TypeInfo opType = operand->getTypeInfo();
    TypeInfo resultType = TypeInfo::makeError();

    if (!opType.isError()) {
        if (op == "-") {
            if (opType.isNumeric()) {
                resultType = opType;
            } else {
                reportError(line, "unary operator '-' requires numeric operand, got '" + opType.toString() + "'");
            }
        } else if (op == "!") {
            if (opType.base == BaseType::BOOL) {
                resultType = TypeInfo::makeBool();
            } else {
                reportError(line, "unary operator '!' requires bool operand, got '" + opType.toString() + "'");
            }
        } else {
            reportError(line, "unknown unary operator '" + op + "'");
        }
    }

    return new ASTNode(NodeKind::UNARY_OP, op, resultType, line, {operand});
}

ASTNode* Compiler::makeBinaryOpNode(const std::string& op, ASTNode* lhs, ASTNode* rhs, int line) {
    if (lhs == nullptr || rhs == nullptr) {
        reportError(line, "missing operand for binary operator '" + op + "'");
        delete lhs;
        delete rhs;
        return new ASTNode(NodeKind::BINARY_OP, op, TypeInfo::makeError(), line);
    }

    TypeInfo lhsType = lhs->getTypeInfo();
    TypeInfo rhsType = rhs->getTypeInfo();
    TypeInfo resultType = TypeInfo::makeError();

    if (!lhsType.isError() && !rhsType.isError()) {
        if (lhsType != rhsType) {
            reportError(line, "operator '" + op + "' requires operands of the same type, got '" +
                        lhsType.toString() + "' and '" + rhsType.toString() + "'");
        } else if (op == "+") {
            if (lhsType.base == BaseType::INT || lhsType.base == BaseType::FLOAT || lhsType.base == BaseType::STRING) {
                resultType = lhsType;
            } else {
                reportError(line, "operator '+' is not supported for type '" + lhsType.toString() + "'");
            }
        } else if (op == "-" || op == "*" || op == "/") {
            if (lhsType.isNumeric()) {
                resultType = lhsType;
            } else {
                reportError(line, "operator '" + op + "' requires numeric operands, got '" + lhsType.toString() + "'");
            }
        } else if (op == "%") {
            if (lhsType.base == BaseType::INT) {
                resultType = TypeInfo::makeInt();
            } else {
                reportError(line, "operator '%' requires int operands, got '" + lhsType.toString() + "'");
            }
        } else if (op == "==" || op == "!=") {
            if (lhsType.isPrimitive()) {
                resultType = TypeInfo::makeBool();
            } else {
                reportError(line, "operator '" + op + "' is not supported for type '" + lhsType.toString() + "'");
            }
        } else if (op == "<" || op == "<=" || op == ">" || op == ">=") {
            if (lhsType.base == BaseType::INT || lhsType.base == BaseType::FLOAT || lhsType.base == BaseType::STRING) {
                resultType = TypeInfo::makeBool();
            } else {
                reportError(line, "operator '" + op + "' is not supported for type '" + lhsType.toString() + "'");
            }
        } else if (op == "&&" || op == "||") {
            if (lhsType.base == BaseType::BOOL) {
                resultType = TypeInfo::makeBool();
            } else {
                reportError(line, "operator '" + op + "' requires bool operands, got '" + lhsType.toString() + "'");
            }
        } else {
            reportError(line, "unknown binary operator '" + op + "'");
        }
    }

    return new ASTNode(NodeKind::BINARY_OP, op, resultType, line, {lhs, rhs});
}

ASTNode* Compiler::checkFuncCall(const std::string& name, const std::vector<ASTNode*>& argASTs, int line) {
    FuncSymbol* fn = globalScope->lookupFunc(name);
    TypeInfo retType = TypeInfo::makeError();

    if (fn == nullptr) {
        reportError(line, "undeclared function '" + name + "'");
    } else {
        retType = fn->returnType;
        if (argASTs.size() != fn->params.size()) {
            reportError(line, "function '" + name + "' expects " + std::to_string(fn->params.size()) +
                        " argument(s), got " + std::to_string(argASTs.size()));
        } else {
            for (std::size_t i = 0; i < argASTs.size(); ++i) {
                if (argASTs[i] == nullptr) {
                    continue;
                }
                TypeInfo argType = argASTs[i]->getTypeInfo();
                if (!argType.isError() && argType != fn->params[i].type) {
                    reportError(line, "argument " + std::to_string(i + 1) + " ('" + fn->params[i].name +
                                "') of function '" + name + "' expects type '" + fn->params[i].type.toString() +
                                "', got '" + argType.toString() + "'");
                }
            }
        }
    }

    for (ASTNode* arg : argASTs) {
        delete arg;
    }

    return new ASTNode(NodeKind::OTHER, "OTHER", retType, line);
}

bool Compiler::checkCondition(ASTNode* condAST, const std::string& contextName, int line) {
    if (condAST == nullptr) {
        return true;
    }
    TypeInfo condType = condAST->getTypeInfo();
    if (condType.isError()) {
        return false;
    }
    if (condType.base != BaseType::BOOL) {
        reportError(line, contextName + " condition must have type 'bool', got '" + condType.toString() + "'");
        return false;
    }
    return true;
}

void Compiler::checkIfCondition(ASTNode* condAST, int line) {
    checkCondition(condAST, "if", line);
    delete condAST;
}

void Compiler::checkForeach(const std::string& iterVar, const std::string& tableVar, int line) {
    VarSymbol* iterSym = currentScope->lookupVar(iterVar);
    VarSymbol* tblSym = currentScope->lookupVar(tableVar);

    if (iterSym == nullptr) {
        reportError(line, "undeclared loop variable '" + iterVar + "' in foreach");
    }
    if (tblSym == nullptr) {
        reportError(line, "undeclared table '" + tableVar + "' in foreach");
        return;
    }
    if (tblSym->type.isError()) {
        return;
    }
    if (tblSym->type.base != BaseType::TABLE) {
        reportError(line, "'" + tableVar + "' has type '" + tblSym->type.toString() + "', expected a table in foreach");
        return;
    }
    if (iterSym == nullptr || iterSym->type.isError()) {
        return;
    }
    TypeInfo elemType = TypeInfo::makeRecord(tblSym->type.recordName);
    if (iterSym->type != elemType) {
        reportError(line, "foreach loop variable '" + iterVar + "' has type '" + iterSym->type.toString() +
                    "', expected '" + elemType.toString() + "'");
    }
}

void Compiler::checkReturn(ASTNode* exprAST, int line) {
    if (!inFuncDef) {
        reportError(line, "'return' statement is only allowed inside a function");
        delete exprAST;
        return;
    }

    if (currentFuncReturnType.isError()) {
        delete exprAST;
        return;
    }

    if (currentFuncReturnType.base == BaseType::VOID) {
        if (exprAST != nullptr) {
            reportError(line, "void function '" + pendingFunc.name + "' cannot return a value");
        }
    } else {
        if (exprAST == nullptr) {
            reportError(line, "function '" + pendingFunc.name + "' must return a value of type '" +
                        currentFuncReturnType.toString() + "'");
        } else {
            TypeInfo exprType = exprAST->getTypeInfo();
            if (!exprType.isError() && exprType != currentFuncReturnType) {
                reportError(line, "return statement in function '" + pendingFunc.name + "' expects type '" +
                            currentFuncReturnType.toString() + "', got '" + exprType.toString() + "'");
            }
        }
    }

    delete exprAST;
}

bool Compiler::checkAssignCompatibility(const std::string& targetLabel, const TypeInfo& lhsType, const ASTNode* rhsAST, int line) {
    if (rhsAST == nullptr) {
        return false;
    }
    TypeInfo rhsType = rhsAST->getTypeInfo();
    if (lhsType.isError() || rhsType.isError()) {
        return false;
    }

    if (rhsAST->kind == NodeKind::SELECT) {
        if (lhsType.base != BaseType::TABLE) {
            reportError(line, "cannot assign select query result to '" + targetLabel + "' of non-table type '" + lhsType.toString() + "'");
            return false;
        }
        RecordSymbol* destRec = globalScope->lookupRecord(lhsType.recordName);
        if (destRec == nullptr) {
            reportError(line, "unknown destination record type '" + lhsType.recordName + "' for table '" + targetLabel + "'");
            return false;
        }

        bool ok = true;
        std::unordered_set<std::string> selectedNames;
        for (std::size_t i = 2; i < rhsAST->children.size(); ++i) {
            const ASTNode* col = rhsAST->children[i];
            if (col == nullptr) {
                continue;
            }
            selectedNames.insert(col->label);
            const ParamInfo* destField = destRec->findField(col->label);
            if (destField == nullptr) {
                reportError(line, "selected field '" + col->label + "' does not exist in destination record '" + destRec->name + "'");
                ok = false;
            } else if (!col->getTypeInfo().isError() && col->getTypeInfo() != destField->type) {
                reportError(line, "selected field '" + col->label + "' has type '" + col->getTypeInfo().toString() +
                            "', expected '" + destField->type.toString() + "' for destination record '" + destRec->name + "'");
                ok = false;
            }
        }

        for (const ParamInfo& field : destRec->fields) {
            if (selectedNames.find(field.name) == selectedNames.end()) {
                reportError(line, "select projection is missing field '" + field.name + "' required by destination record '" + destRec->name + "'");
                ok = false;
            }
        }
        return ok;
    }

    if (lhsType != rhsType) {
        reportError(line, "cannot assign value of type '" + rhsType.toString() + "' to '" + targetLabel +
                    "' of type '" + lhsType.toString() + "'");
        return false;
    }
    return true;
}

RecordSymbol* Compiler::resolveQueryTarget(const std::string& tableName, const std::string& queryKind, int line, TypeInfo& outTableType) {
    if (!queryStack.empty() && queryStack.back().tableName == tableName) {
        const QueryScopeInfo& info = queryStack.back();
        if (!info.valid || info.recordSym == nullptr) {
            outTableType = TypeInfo::makeError();
            return nullptr;
        }
        outTableType = TypeInfo::makeTable(info.recordSym->name);
        return info.recordSym;
    }

    VarSymbol* tblVar = currentScope->lookupVar(tableName);
    if (tblVar == nullptr) {
        reportError(line, "undeclared table '" + tableName + "' in " + queryKind + " query");
        outTableType = TypeInfo::makeError();
        return nullptr;
    }
    if (tblVar->type.isError()) {
        outTableType = TypeInfo::makeError();
        return nullptr;
    }
    if (tblVar->type.base != BaseType::TABLE) {
        reportError(line, "'" + tableName + "' has type '" + tblVar->type.toString() + "', expected a table in " + queryKind + " query");
        outTableType = TypeInfo::makeError();
        return nullptr;
    }
    RecordSymbol* recSym = globalScope->lookupRecord(tblVar->type.recordName);
    if (recSym == nullptr) {
        reportError(line, "unknown record type '" + tblVar->type.recordName + "' for table '" + tableName + "' in " + queryKind + " query");
        outTableType = TypeInfo::makeError();
        return nullptr;
    }
    outTableType = tblVar->type;
    return recSym;
}

ASTNode* Compiler::makeAssignNode(ASTNode* lhsAST, ASTNode* rhsAST, int line) {
    if (lhsAST == nullptr || rhsAST == nullptr) {
        reportError(line, "invalid assignment statement");
        delete lhsAST;
        delete rhsAST;
        return nullptr;
    }

    if (lhsAST->kind != NodeKind::ID && lhsAST->kind != NodeKind::FIELD_ACCESS) {
        reportError(line, "invalid assignment target '" + lhsAST->label + "'");
        return new ASTNode(NodeKind::ASSIGN, ":=", TypeInfo::makeError(), line, {lhsAST, rhsAST});
    }

    bool ok = checkAssignCompatibility(lhsAST->label, lhsAST->getTypeInfo(), rhsAST, line);
    TypeInfo resType = ok ? lhsAST->getTypeInfo() : TypeInfo::makeError();
    return new ASTNode(NodeKind::ASSIGN, ":=", resType, line, {lhsAST, rhsAST});
}

ASTNode* Compiler::makeInsertNode(const std::string& tableName, ASTNode* recordExprAST, int line) {
    if (recordExprAST == nullptr) {
        reportError(line, "missing record expression in insert into '" + tableName + "'");
        return nullptr;
    }

    TypeInfo tblType = TypeInfo::makeError();
    VarSymbol* tblVar = currentScope->lookupVar(tableName);
    if (tblVar == nullptr) {
        reportError(line, "undeclared table '" + tableName + "' in insert statement");
    } else if (!tblVar->type.isError()) {
        if (tblVar->type.base != BaseType::TABLE) {
            reportError(line, "'" + tableName + "' has type '" + tblVar->type.toString() + "', expected a table in insert statement");
        } else {
            tblType = tblVar->type;
            TypeInfo expectedRec = TypeInfo::makeRecord(tblType.recordName);
            TypeInfo actualType = recordExprAST->getTypeInfo();
            if (!actualType.isError() && actualType != expectedRec) {
                reportError(line, "insert into table '" + tableName + "' expects record type '" +
                            expectedRec.toString() + "', got '" + actualType.toString() + "'");
            }
        }
    }

    ASTNode* tblId = new ASTNode(NodeKind::ID, tableName, tblType, line);
    return new ASTNode(NodeKind::INSERT, "insert", TypeInfo::makeVoid(), line, {tblId, recordExprAST});
}

ASTNode* Compiler::makeUpdateFieldNode(const std::string& fieldName, ASTNode* exprAST, int line) {
    TypeInfo exprType = (exprAST != nullptr) ? exprAST->getTypeInfo() : TypeInfo::makeError();
    std::vector<ASTNode*> children;
    if (exprAST != nullptr) {
        children.push_back(exprAST);
    }
    return new ASTNode(NodeKind::UPDATE_FIELD, fieldName, exprType, line, std::move(children));
}

ASTNode* Compiler::makeUpdateNode(const std::string& tableName, const std::vector<ASTNode*>& updateFields, ASTNode* condAST, int line) {
    TypeInfo tblType = TypeInfo::makeError();
    RecordSymbol* recSym = resolveQueryTarget(tableName, "update", line, tblType);

    checkCondition(condAST, "update where clause", line);

    std::vector<ASTNode*> children;
    children.push_back(new ASTNode(NodeKind::ID, tableName, tblType, line));
    children.push_back(condAST);

    for (ASTNode* upd : updateFields) {
        if (upd == nullptr) {
            continue;
        }
        if (recSym != nullptr) {
            const ParamInfo* fieldInfo = recSym->findField(upd->label);
            if (fieldInfo == nullptr) {
                reportError(upd->line > 0 ? upd->line : line,
                            "record '" + recSym->name + "' has no field '" + upd->label + "' in update set clause");
            } else if (!upd->children.empty() && upd->children[0] != nullptr) {
                TypeInfo valType = upd->children[0]->getTypeInfo();
                if (!valType.isError() && valType != fieldInfo->type) {
                    reportError(upd->line > 0 ? upd->line : line,
                                "cannot set field '" + upd->label + "' of type '" + fieldInfo->type.toString() +
                                "' to value of type '" + valType.toString() + "' in update");
                }
            }
        }
        children.push_back(upd);
    }

    return new ASTNode(NodeKind::UPDATE, "update", TypeInfo::makeVoid(), line, std::move(children));
}

ASTNode* Compiler::makeDeleteNode(const std::string& tableName, ASTNode* condAST, int line) {
    TypeInfo tblType = TypeInfo::makeError();
    resolveQueryTarget(tableName, "delete", line, tblType);
    checkCondition(condAST, "delete where clause", line);

    ASTNode* tblId = new ASTNode(NodeKind::ID, tableName, tblType, line);
    return new ASTNode(NodeKind::DELETE, "delete", TypeInfo::makeVoid(), line, {tblId, condAST});
}

ASTNode* Compiler::makeSelectNode(const std::string& tableName, const std::vector<std::string>& fields, ASTNode* condAST, int line) {
    TypeInfo tblType = TypeInfo::makeError();
    RecordSymbol* recSym = resolveQueryTarget(tableName, "select", line, tblType);
    checkCondition(condAST, "select where clause", line);

    bool ok = (recSym != nullptr);
    std::vector<ASTNode*> children;
    children.push_back(new ASTNode(NodeKind::ID, tableName, tblType, line));
    children.push_back(condAST);

    std::unordered_set<std::string> seen;
    for (const std::string& fieldName : fields) {
        if (!seen.insert(fieldName).second) {
            reportError(line, "duplicate field '" + fieldName + "' in select projection");
            ok = false;
            continue;
        }

        TypeInfo fieldType = TypeInfo::makeError();
        if (recSym != nullptr) {
            const ParamInfo* fieldInfo = recSym->findField(fieldName);
            if (fieldInfo == nullptr) {
                reportError(line, "record '" + recSym->name + "' has no field '" + fieldName + "' in select projection");
                ok = false;
            } else {
                fieldType = fieldInfo->type;
            }
        }
        children.push_back(new ASTNode(NodeKind::ID, fieldName, fieldType, line));
    }

    TypeInfo resultType = ok ? tblType : TypeInfo::makeError();
    return new ASTNode(NodeKind::SELECT, "select", resultType, line, std::move(children));
}

ASTNode* Compiler::makePrintNode(ASTNode* exprAST, int line) {
    if (exprAST == nullptr) {
        reportError(line, "missing expression in Print statement");
        return nullptr;
    }
    TypeInfo exprType = exprAST->getTypeInfo();
    if (!exprType.isError() && exprType.base == BaseType::VOID) {
        reportError(line, "cannot Print an expression of type 'void'");
    }
    return new ASTNode(NodeKind::PRINT, "Print", TypeInfo::makeVoid(), line, {exprAST});
}

ASTNode* Compiler::makeShowNode(ASTNode* tableExprAST, int line) {
    if (tableExprAST == nullptr) {
        reportError(line, "missing table expression in Show statement");
        return nullptr;
    }
    TypeInfo exprType = tableExprAST->getTypeInfo();
    if (!exprType.isError() && exprType.base != BaseType::TABLE) {
        reportError(line, "Show expects a table expression, got '" + exprType.toString() + "'");
    }
    return new ASTNode(NodeKind::SHOW, "Show", TypeInfo::makeVoid(), line, {tableExprAST});
}

void Compiler::finishProgram(const std::vector<ASTNode*>& globalInitASTs, const std::vector<ASTNode*>& runStmtASTs) {
    bool canExecute = (syntaxErrors == 0 && ::getSyntaxErrorCount() == 0 && semanticErrors == 0);
    if (canExecute) {
        EvalContext globalCtx{globalScope, globalScope, nullptr, false};
        for (ASTNode* node : globalInitASTs) {
            if (node != nullptr) {
                node->eval(globalCtx);
                if (globalCtx.runtimeError) {
                    runtimeError = true;
                    break;
                }
            }
        }

        if (!runtimeError && runScope != nullptr) {
            EvalContext runCtx{runScope, globalScope, nullptr, false};
            for (ASTNode* node : runStmtASTs) {
                if (node != nullptr) {
                    node->eval(runCtx);
                    if (runCtx.runtimeError) {
                        runtimeError = true;
                        break;
                    }
                }
            }
        }
    }

    for (ASTNode* node : globalInitASTs) {
        delete node;
    }
    for (ASTNode* node : runStmtASTs) {
        delete node;
    }

    SymTable::dumpAll(allTables, "tables.txt");
}

void Compiler::finishProgram(std::vector<ASTNode*>* globalInitASTs, std::vector<ASTNode*>* runStmtASTs) {
    std::vector<ASTNode*> empty;
    finishProgram(globalInitASTs != nullptr ? *globalInitASTs : empty,
                  runStmtASTs != nullptr ? *runStmtASTs : empty);
    delete globalInitASTs;
    delete runStmtASTs;
}

void Compiler::finishRecordScope(std::string* name) {
    delete name;
    exitRecordScope();
}

void Compiler::addRecordField(std::string* name, TypeInfo* type, int line) {
    if (name != nullptr && type != nullptr) {
        addRecordField(*name, *type, line);
    }
    delete name;
    delete type;
}

void Compiler::addFuncParam(std::string* name, TypeInfo* type, int line) {
    if (name != nullptr && type != nullptr) {
        addFuncParam(*name, *type, line);
    }
    delete name;
    delete type;
}

void Compiler::finishFunc(std::string* name, TypeInfo* returnType, std::vector<ASTNode*>* decls, std::vector<ASTNode*>* stmts) {
    delete name;
    delete returnType;
    freeNodes(decls);
    freeNodes(stmts);
    exitScope();
}

std::vector<ASTNode*>* Compiler::finishRunBlock(std::vector<ASTNode*>* decls, std::vector<ASTNode*>* stmts) {
    exitScope();
    return concatNodes(decls, stmts);
}

ASTNode* Compiler::declareVar(std::string* name, TypeInfo* type, ASTNode* initAST, int line) {
    ASTNode* result = nullptr;
    if (name != nullptr && type != nullptr) {
        result = declareVar(*name, *type, initAST, line);
    } else {
        delete initAST;
    }
    delete name;
    delete type;
    return result;
}

ASTNode* Compiler::makeConstNode(const TypeInfo& type, std::string* text, int line) {
    ASTNode* node = makeConstNode(type, text != nullptr ? *text : std::string(), line);
    delete text;
    return node;
}

ASTNode* Compiler::makeIdNode(std::string* name, int line) {
    ASTNode* node = makeIdNode(name != nullptr ? *name : std::string(), line);
    delete name;
    return node;
}

ASTNode* Compiler::makeFieldAccessNode(ASTNode* baseNode, std::string* field, int line) {
    ASTNode* node = makeFieldAccessNode(baseNode, field != nullptr ? *field : std::string(), line);
    delete field;
    return node;
}

ASTNode* Compiler::makeRecordLitNode(std::string* recName, std::vector<FieldInit>* fieldInits, int line) {
    std::vector<FieldInit> empty;
    ASTNode* node = makeRecordLitNode(recName != nullptr ? *recName : std::string(),
                                      fieldInits != nullptr ? *fieldInits : empty,
                                      line);
    delete recName;
    delete fieldInits;
    return node;
}

ASTNode* Compiler::checkFuncCall(std::string* name, std::vector<ASTNode*>* argASTs, int line) {
    std::vector<ASTNode*> empty;
    ASTNode* node = checkFuncCall(name != nullptr ? *name : std::string(),
                                  argASTs != nullptr ? *argASTs : empty,
                                  line);
    delete name;
    delete argASTs;
    return node;
}

void Compiler::finishIf(ASTNode* condAST, std::vector<ASTNode*>* thenStmts, std::vector<ASTNode*>* elseStmts, int line) {
    int condLine = (condAST != nullptr && condAST->line > 0) ? condAST->line : line;
    checkIfCondition(condAST, condLine);
    freeNodes(thenStmts);
    freeNodes(elseStmts);
}

void Compiler::finishForeach(std::string* iterVar, std::string* tableVar, std::vector<ASTNode*>* bodyStmts) {
    delete iterVar;
    delete tableVar;
    freeNodes(bodyStmts);
}

ASTNode* Compiler::checkReturnAndDiscard(ASTNode* exprAST, int line) {
    checkReturn(exprAST, line);
    return nullptr;
}

ASTNode* Compiler::makeInsertNode(std::string* tableName, ASTNode* recordExprAST, int line) {
    ASTNode* node = makeInsertNode(tableName != nullptr ? *tableName : std::string(), recordExprAST, line);
    delete tableName;
    return node;
}

ASTNode* Compiler::makeUpdateFieldNode(std::string* fieldName, ASTNode* exprAST, int line) {
    ASTNode* node = makeUpdateFieldNode(fieldName != nullptr ? *fieldName : std::string(), exprAST, line);
    delete fieldName;
    return node;
}

ASTNode* Compiler::finishUpdate(std::string* tableName, std::vector<ASTNode*>* updateFields, ASTNode* condAST, int line) {
    std::vector<ASTNode*> empty;
    ASTNode* node = makeUpdateNode(tableName != nullptr ? *tableName : std::string(),
                                   updateFields != nullptr ? *updateFields : empty,
                                   condAST,
                                   line);
    delete tableName;
    delete updateFields;
    exitScope();
    return node;
}

ASTNode* Compiler::finishDelete(std::string* tableName, ASTNode* condAST, int line) {
    ASTNode* node = makeDeleteNode(tableName != nullptr ? *tableName : std::string(), condAST, line);
    delete tableName;
    exitScope();
    return node;
}

ASTNode* Compiler::finishSelect(std::string* tableName, std::vector<std::string>* fields, ASTNode* condAST, int line) {
    std::vector<std::string> empty;
    ASTNode* node = makeSelectNode(tableName != nullptr ? *tableName : std::string(),
                                   fields != nullptr ? *fields : empty,
                                   condAST,
                                   line);
    delete tableName;
    delete fields;
    exitScope();
    return node;
}

TypeInfo* Compiler::makeType(const TypeInfo& type) {
    return new TypeInfo(type);
}

TypeInfo* Compiler::makeRecordType(std::string* name) {
    TypeInfo* type = new TypeInfo(TypeInfo::makeRecord(name != nullptr ? *name : std::string()));
    delete name;
    return type;
}

TypeInfo* Compiler::makeTableType(std::string* name) {
    TypeInfo* type = new TypeInfo(TypeInfo::makeTable(name != nullptr ? *name : std::string()));
    delete name;
    return type;
}

std::vector<ASTNode*>* Compiler::makeNodeList() {
    return new std::vector<ASTNode*>();
}

std::vector<ASTNode*>* Compiler::makeNodeList(ASTNode* first) {
    auto* list = new std::vector<ASTNode*>();
    if (first != nullptr) {
        list->push_back(first);
    }
    return list;
}

std::vector<ASTNode*>* Compiler::appendNode(std::vector<ASTNode*>* list, ASTNode* node) {
    if (list == nullptr) {
        list = new std::vector<ASTNode*>();
    }
    if (node != nullptr) {
        list->push_back(node);
    }
    return list;
}

std::vector<ASTNode*>* Compiler::concatNodes(std::vector<ASTNode*>* first, std::vector<ASTNode*>* second) {
    if (first == nullptr) {
        first = new std::vector<ASTNode*>();
    }
    if (second != nullptr) {
        for (ASTNode* node : *second) {
            if (node != nullptr) {
                first->push_back(node);
            }
        }
        delete second;
    }
    return first;
}

std::vector<std::string>* Compiler::makeStringList(std::string* first) {
    auto* list = new std::vector<std::string>();
    if (first != nullptr) {
        list->push_back(*first);
        delete first;
    }
    return list;
}

std::vector<std::string>* Compiler::appendString(std::vector<std::string>* list, std::string* item) {
    if (list == nullptr) {
        list = new std::vector<std::string>();
    }
    if (item != nullptr) {
        list->push_back(*item);
        delete item;
    }
    return list;
}

FieldInit* Compiler::makeFieldInit(std::string* name, ASTNode* value, int line) {
    auto* init = new FieldInit{name != nullptr ? *name : std::string(), value, line};
    delete name;
    return init;
}

std::vector<FieldInit>* Compiler::makeFieldInitList(FieldInit* first) {
    auto* list = new std::vector<FieldInit>();
    if (first != nullptr) {
        list->push_back(*first);
        delete first;
    }
    return list;
}

std::vector<FieldInit>* Compiler::appendFieldInit(std::vector<FieldInit>* list, FieldInit* item) {
    if (list == nullptr) {
        list = new std::vector<FieldInit>();
    }
    if (item != nullptr) {
        list->push_back(*item);
        delete item;
    }
    return list;
}

ASTNode* Compiler::discardNode(ASTNode* node) {
    delete node;
    return nullptr;
}

void Compiler::freeFieldInit(FieldInit* item) {
    if (item == nullptr) {
        return;
    }
    delete item->value;
    delete item;
}

void Compiler::freeFieldInits(std::vector<FieldInit>* items) {
    if (items == nullptr) {
        return;
    }
    for (FieldInit& fi : *items) {
        delete fi.value;
    }
    delete items;
}

void Compiler::freeNode(ASTNode* node) {
    delete node;
}

void Compiler::freeNodes(std::vector<ASTNode*>* nodes) {
    if (nodes == nullptr) {
        return;
    }
    for (ASTNode* node : *nodes) {
        delete node;
    }
    delete nodes;
}
