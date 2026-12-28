#include "AST.hpp"
#include "SymTable.hpp"

#include <exception>
#include <iostream>
#include <limits>
#include <unordered_set>
#include <utility>

namespace {

void reportRuntimeError(EvalContext& ctx, int line, const std::string& msg) {
    std::cerr << "Runtime error at line " << line << ": " << msg << "\n";
    ctx.runtimeError = true;
}

std::vector<std::string> splitDotPath(const std::string& path) {
    std::vector<std::string> parts;
    std::size_t start = 0;
    while (start <= path.size()) {
        std::size_t dot = path.find('.', start);
        if (dot == std::string::npos) {
            parts.push_back(path.substr(start));
            break;
        }
        parts.push_back(path.substr(start, dot - start));
        start = dot + 1;
    }
    return parts;
}

Value* resolveBaseVar(const std::string& name, EvalContext& ctx, int line) {
    if (ctx.activeRow != nullptr) {
        auto it = ctx.activeRow->fields.find(name);
        if (it != ctx.activeRow->fields.end()) {
            return &it->second;
        }
    }
    if (ctx.currentScope != nullptr) {
        VarSymbol* sym = ctx.currentScope->lookupVar(name);
        if (sym != nullptr) {
            return &sym->value;
        }
    }
    reportRuntimeError(ctx, line, "undeclared variable '" + name + "'");
    return nullptr;
}

Value* resolveLValue(const ASTNode& node, EvalContext& ctx) {
    if (node.kind == NodeKind::ID) {
        return resolveBaseVar(node.label, ctx, node.line);
    }
    if (node.kind == NodeKind::FIELD_ACCESS) {
        std::vector<std::string> parts = splitDotPath(node.label);
        if (parts.empty() || parts[0].empty()) {
            reportRuntimeError(ctx, node.line, "invalid field access '" + node.label + "'");
            return nullptr;
        }
        Value* cur = resolveBaseVar(parts[0], ctx, node.line);
        if (cur == nullptr) {
            return nullptr;
        }
        for (std::size_t i = 1; i < parts.size(); ++i) {
            if (cur->getBaseType() != BaseType::RECORD) {
                reportRuntimeError(ctx, node.line, "cannot access field '" + parts[i] + "' on non-record value");
                return nullptr;
            }
            RecordVal& rec = cur->asRecord();
            auto it = rec.fields.find(parts[i]);
            if (it == rec.fields.end()) {
                reportRuntimeError(ctx, node.line, "record '" + rec.recordName + "' has no field '" + parts[i] + "'");
                return nullptr;
            }
            cur = &it->second;
        }
        return cur;
    }
    reportRuntimeError(ctx, node.line, "invalid assignment target '" + node.label + "'");
    return nullptr;
}

Value evalConst(const ASTNode& node, EvalContext& ctx) {
    switch (node.exprType) {
        case BaseType::INT:
            try {
                return Value::makeInt(std::stoi(node.label));
            } catch (const std::exception&) {
                reportRuntimeError(ctx, node.line, "invalid int literal '" + node.label + "'");
                return Value::makeError();
            }
        case BaseType::FLOAT:
            try {
                return Value::makeFloat(std::stof(node.label));
            } catch (const std::exception&) {
                reportRuntimeError(ctx, node.line, "invalid float literal '" + node.label + "'");
                return Value::makeError();
            }
        case BaseType::BOOL:
            return Value::makeBool(node.label == "true");
        case BaseType::STRING:
            return Value::makeString(node.label);
        default:
            reportRuntimeError(ctx, node.line, "unsupported constant type");
            return Value::makeError();
    }
}

Value evalRecordLit(const ASTNode& node, EvalContext& ctx) {
    std::string recName = node.recordTypeName.empty() ? node.label : node.recordTypeName;
    RecordVal rec{recName, {}, {}};
    std::unordered_set<std::string> seenOrder;

    if (ctx.globalScope != nullptr) {
        RecordSymbol* recSym = ctx.globalScope->lookupRecord(recName);
        if (recSym != nullptr) {
            for (const ParamInfo& field : recSym->fields) {
                rec.fieldOrder.push_back(field.name);
                seenOrder.insert(field.name);
            }
        }
    }

    for (ASTNode* child : node.children) {
        if (child == nullptr || child->kind != NodeKind::FIELD_INIT || child->children.empty() || child->children[0] == nullptr) {
            reportRuntimeError(ctx, node.line, "malformed field initializer in record '" + recName + "'");
            return Value::makeError();
        }
        Value fieldVal = child->children[0]->eval(ctx);
        if (ctx.runtimeError || fieldVal.getBaseType() == BaseType::ERROR) {
            return Value::makeError();
        }
        const std::string& fieldName = child->label;
        rec.fields[fieldName] = std::move(fieldVal);
        if (seenOrder.insert(fieldName).second) {
            rec.fieldOrder.push_back(fieldName);
        }
    }

    return Value::makeRecord(rec);
}

Value evalUnaryOp(const ASTNode& node, EvalContext& ctx) {
    if (node.children.size() != 1 || node.children[0] == nullptr) {
        reportRuntimeError(ctx, node.line, "invalid unary operator '" + node.label + "'");
        return Value::makeError();
    }
    Value operand = node.children[0]->eval(ctx);
    if (ctx.runtimeError || operand.getBaseType() == BaseType::ERROR) {
        return Value::makeError();
    }
    if (node.label == "-") {
        if (operand.getBaseType() == BaseType::INT) {
            int v = operand.asInt();
            if (v == std::numeric_limits<int>::min()) {
                reportRuntimeError(ctx, node.line, "integer overflow in unary '-'");
                return Value::makeError();
            }
            return Value::makeInt(-v);
        }
        if (operand.getBaseType() == BaseType::FLOAT) {
            return Value::makeFloat(-operand.asFloat());
        }
    } else if (node.label == "!") {
        if (operand.getBaseType() == BaseType::BOOL) {
            return Value::makeBool(!operand.asBool());
        }
    }
    reportRuntimeError(ctx, node.line, "unsupported unary operator '" + node.label + "'");
    return Value::makeError();
}

Value evalBinaryOp(const ASTNode& node, EvalContext& ctx) {
    if (node.children.size() != 2 || node.children[0] == nullptr || node.children[1] == nullptr) {
        reportRuntimeError(ctx, node.line, "invalid binary operator '" + node.label + "'");
        return Value::makeError();
    }
    Value lhs = node.children[0]->eval(ctx);
    if (ctx.runtimeError || lhs.getBaseType() == BaseType::ERROR) {
        return Value::makeError();
    }
    Value rhs = node.children[1]->eval(ctx);
    if (ctx.runtimeError || rhs.getBaseType() == BaseType::ERROR) {
        return Value::makeError();
    }
    if (lhs.getBaseType() != rhs.getBaseType()) {
        reportRuntimeError(ctx, node.line, "operand type mismatch for operator '" + node.label + "'");
        return Value::makeError();
    }

    const BaseType bt = lhs.getBaseType();
    const std::string& op = node.label;

    if (op == "+") {
        if (bt == BaseType::INT) {
            return Value::makeInt(lhs.asInt() + rhs.asInt());
        }
        if (bt == BaseType::FLOAT) {
            return Value::makeFloat(lhs.asFloat() + rhs.asFloat());
        }
        if (bt == BaseType::STRING) {
            return Value::makeString(lhs.asString() + rhs.asString());
        }
    } else if (op == "-") {
        if (bt == BaseType::INT) {
            return Value::makeInt(lhs.asInt() - rhs.asInt());
        }
        if (bt == BaseType::FLOAT) {
            return Value::makeFloat(lhs.asFloat() - rhs.asFloat());
        }
    } else if (op == "*") {
        if (bt == BaseType::INT) {
            return Value::makeInt(lhs.asInt() * rhs.asInt());
        }
        if (bt == BaseType::FLOAT) {
            return Value::makeFloat(lhs.asFloat() * rhs.asFloat());
        }
    } else if (op == "/") {
        if (bt == BaseType::INT) {
            int r = rhs.asInt();
            if (r == 0) {
                reportRuntimeError(ctx, node.line, "division by zero");
                return Value::makeError();
            }
            if (lhs.asInt() == std::numeric_limits<int>::min() && r == -1) {
                reportRuntimeError(ctx, node.line, "integer overflow in division");
                return Value::makeError();
            }
            return Value::makeInt(lhs.asInt() / r);
        }
        if (bt == BaseType::FLOAT) {
            float r = rhs.asFloat();
            if (r == 0.0f) {
                reportRuntimeError(ctx, node.line, "division by zero");
                return Value::makeError();
            }
            return Value::makeFloat(lhs.asFloat() / r);
        }
    } else if (op == "%") {
        if (bt == BaseType::INT) {
            int r = rhs.asInt();
            if (r == 0) {
                reportRuntimeError(ctx, node.line, "modulo by zero");
                return Value::makeError();
            }
            if (lhs.asInt() == std::numeric_limits<int>::min() && r == -1) {
                return Value::makeInt(0);
            }
            return Value::makeInt(lhs.asInt() % r);
        }
    } else if (op == "==") {
        if (bt == BaseType::INT) {
            return Value::makeBool(lhs.asInt() == rhs.asInt());
        }
        if (bt == BaseType::FLOAT) {
            return Value::makeBool(lhs.asFloat() == rhs.asFloat());
        }
        if (bt == BaseType::STRING) {
            return Value::makeBool(lhs.asString() == rhs.asString());
        }
        if (bt == BaseType::BOOL) {
            return Value::makeBool(lhs.asBool() == rhs.asBool());
        }
    } else if (op == "!=") {
        if (bt == BaseType::INT) {
            return Value::makeBool(lhs.asInt() != rhs.asInt());
        }
        if (bt == BaseType::FLOAT) {
            return Value::makeBool(lhs.asFloat() != rhs.asFloat());
        }
        if (bt == BaseType::STRING) {
            return Value::makeBool(lhs.asString() != rhs.asString());
        }
        if (bt == BaseType::BOOL) {
            return Value::makeBool(lhs.asBool() != rhs.asBool());
        }
    } else if (op == "<") {
        if (bt == BaseType::INT) {
            return Value::makeBool(lhs.asInt() < rhs.asInt());
        }
        if (bt == BaseType::FLOAT) {
            return Value::makeBool(lhs.asFloat() < rhs.asFloat());
        }
        if (bt == BaseType::STRING) {
            return Value::makeBool(lhs.asString() < rhs.asString());
        }
    } else if (op == "<=") {
        if (bt == BaseType::INT) {
            return Value::makeBool(lhs.asInt() <= rhs.asInt());
        }
        if (bt == BaseType::FLOAT) {
            return Value::makeBool(lhs.asFloat() <= rhs.asFloat());
        }
        if (bt == BaseType::STRING) {
            return Value::makeBool(lhs.asString() <= rhs.asString());
        }
    } else if (op == ">") {
        if (bt == BaseType::INT) {
            return Value::makeBool(lhs.asInt() > rhs.asInt());
        }
        if (bt == BaseType::FLOAT) {
            return Value::makeBool(lhs.asFloat() > rhs.asFloat());
        }
        if (bt == BaseType::STRING) {
            return Value::makeBool(lhs.asString() > rhs.asString());
        }
    } else if (op == ">=") {
        if (bt == BaseType::INT) {
            return Value::makeBool(lhs.asInt() >= rhs.asInt());
        }
        if (bt == BaseType::FLOAT) {
            return Value::makeBool(lhs.asFloat() >= rhs.asFloat());
        }
        if (bt == BaseType::STRING) {
            return Value::makeBool(lhs.asString() >= rhs.asString());
        }
    } else if (op == "&&") {
        if (bt == BaseType::BOOL) {
            return Value::makeBool(lhs.asBool() && rhs.asBool());
        }
    } else if (op == "||") {
        if (bt == BaseType::BOOL) {
            return Value::makeBool(lhs.asBool() || rhs.asBool());
        }
    }

    reportRuntimeError(ctx, node.line, "unsupported binary operator '" + op + "'");
    return Value::makeError();
}

Value evalAssign(const ASTNode& node, EvalContext& ctx) {
    if (node.children.size() != 2 || node.children[0] == nullptr || node.children[1] == nullptr) {
        reportRuntimeError(ctx, node.line, "invalid assignment node");
        return Value::makeError();
    }
    Value rhsVal = node.children[1]->eval(ctx);
    if (ctx.runtimeError || rhsVal.getBaseType() == BaseType::ERROR) {
        return Value::makeError();
    }
    Value* target = resolveLValue(*node.children[0], ctx);
    if (target == nullptr) {
        return Value::makeError();
    }
    if (target->getBaseType() == BaseType::TABLE && rhsVal.getBaseType() == BaseType::TABLE) {
        const std::string& destRecName = target->getType().recordName;
        if (!destRecName.empty() && rhsVal.asTable().recordName != destRecName) {
            TableVal adjusted = rhsVal.asTable();
            adjusted.recordName = destRecName;
            for (RecordVal& row : adjusted.rows) {
                row.recordName = destRecName;
            }
            rhsVal = Value::makeTable(adjusted);
        }
    }
    *target = rhsVal;
    return *target;
}

Value evalPrint(const ASTNode& node, EvalContext& ctx) {
    if (node.children.size() != 1 || node.children[0] == nullptr) {
        reportRuntimeError(ctx, node.line, "invalid Print node");
        return Value::makeError();
    }
    Value val = node.children[0]->eval(ctx);
    if (ctx.runtimeError || val.getBaseType() == BaseType::ERROR) {
        return Value::makeError();
    }
    std::cout << val.toPrintString() << "\n";
    return val;
}

Value evalShow(const ASTNode& node, EvalContext& ctx) {
    if (node.children.size() != 1 || node.children[0] == nullptr) {
        reportRuntimeError(ctx, node.line, "invalid Show node");
        return Value::makeError();
    }
    Value val = node.children[0]->eval(ctx);
    if (ctx.runtimeError || val.getBaseType() == BaseType::ERROR) {
        return Value::makeError();
    }
    std::cout << val.toTableString();
    return val;
}

Value evalInsert(const ASTNode& node, EvalContext& ctx) {
    if (node.children.size() != 2 || node.children[0] == nullptr || node.children[1] == nullptr) {
        reportRuntimeError(ctx, node.line, "invalid insert node");
        return Value::makeError();
    }
    Value recVal = node.children[1]->eval(ctx);
    if (ctx.runtimeError || recVal.getBaseType() == BaseType::ERROR) {
        return Value::makeError();
    }
    if (recVal.getBaseType() != BaseType::RECORD) {
        reportRuntimeError(ctx, node.line, "insert expects a record value");
        return Value::makeError();
    }
    Value* tblVal = resolveLValue(*node.children[0], ctx);
    if (tblVal == nullptr) {
        return Value::makeError();
    }
    if (tblVal->getBaseType() != BaseType::TABLE) {
        reportRuntimeError(ctx, node.line, "insert target is not a table");
        return Value::makeError();
    }
    tblVal->asTable().rows.push_back(recVal.asRecord());
    return Value::makeVoid();
}

Value evalDelete(const ASTNode& node, EvalContext& ctx) {
    if (node.children.empty() || node.children[0] == nullptr) {
        reportRuntimeError(ctx, node.line, "invalid delete node");
        return Value::makeError();
    }
    Value* tblVal = resolveLValue(*node.children[0], ctx);
    if (tblVal == nullptr) {
        return Value::makeError();
    }
    if (tblVal->getBaseType() != BaseType::TABLE) {
        reportRuntimeError(ctx, node.line, "delete target is not a table");
        return Value::makeError();
    }
    ASTNode* condAST = (node.children.size() > 1) ? node.children[1] : nullptr;
    if (condAST == nullptr) {
        tblVal->asTable().rows.clear();
        return Value::makeVoid();
    }

    RecordVal* prevRow = ctx.activeRow;
    std::vector<RecordVal> kept;
    kept.reserve(tblVal->asTable().rows.size());
    for (RecordVal& row : tblVal->asTable().rows) {
        ctx.activeRow = &row;
        Value condVal = condAST->eval(ctx);
        if (ctx.runtimeError || condVal.getBaseType() == BaseType::ERROR) {
            ctx.activeRow = prevRow;
            return Value::makeError();
        }
        if (condVal.getBaseType() != BaseType::BOOL) {
            ctx.activeRow = prevRow;
            reportRuntimeError(ctx, node.line, "delete where condition must evaluate to bool");
            return Value::makeError();
        }
        if (!condVal.asBool()) {
            kept.push_back(std::move(row));
        }
    }
    ctx.activeRow = prevRow;
    tblVal->asTable().rows = std::move(kept);
    return Value::makeVoid();
}

Value evalUpdate(const ASTNode& node, EvalContext& ctx) {
    if (node.children.size() < 2 || node.children[0] == nullptr) {
        reportRuntimeError(ctx, node.line, "invalid update node");
        return Value::makeError();
    }
    Value* tblVal = resolveLValue(*node.children[0], ctx);
    if (tblVal == nullptr) {
        return Value::makeError();
    }
    if (tblVal->getBaseType() != BaseType::TABLE) {
        reportRuntimeError(ctx, node.line, "update target is not a table");
        return Value::makeError();
    }

    ASTNode* condAST = node.children[1];
    RecordVal* prevRow = ctx.activeRow;

    for (RecordVal& row : tblVal->asTable().rows) {
        ctx.activeRow = &row;
        bool shouldUpdate = true;
        if (condAST != nullptr) {
            Value condVal = condAST->eval(ctx);
            if (ctx.runtimeError || condVal.getBaseType() == BaseType::ERROR) {
                ctx.activeRow = prevRow;
                return Value::makeError();
            }
            if (condVal.getBaseType() != BaseType::BOOL) {
                ctx.activeRow = prevRow;
                reportRuntimeError(ctx, node.line, "update where condition must evaluate to bool");
                return Value::makeError();
            }
            shouldUpdate = condVal.asBool();
        }

        if (shouldUpdate) {
            std::vector<std::pair<std::string, Value>> updates;
            updates.reserve(node.children.size() - 2);
            for (std::size_t i = 2; i < node.children.size(); ++i) {
                ASTNode* upd = node.children[i];
                if (upd == nullptr || upd->kind != NodeKind::UPDATE_FIELD || upd->children.empty() || upd->children[0] == nullptr) {
                    ctx.activeRow = prevRow;
                    reportRuntimeError(ctx, node.line, "malformed update field assignment");
                    return Value::makeError();
                }
                if (row.fields.find(upd->label) == row.fields.end()) {
                    ctx.activeRow = prevRow;
                    reportRuntimeError(ctx, upd->line, "record '" + row.recordName + "' has no field '" + upd->label + "'");
                    return Value::makeError();
                }
                Value newVal = upd->children[0]->eval(ctx);
                if (ctx.runtimeError || newVal.getBaseType() == BaseType::ERROR) {
                    ctx.activeRow = prevRow;
                    return Value::makeError();
                }
                updates.emplace_back(upd->label, std::move(newVal));
            }
            for (std::pair<std::string, Value>& entry : updates) {
                row.fields[entry.first] = std::move(entry.second);
            }
        }
    }

    ctx.activeRow = prevRow;
    return Value::makeVoid();
}

Value evalSelect(const ASTNode& node, EvalContext& ctx) {
    if (node.children.size() < 2 || node.children[0] == nullptr) {
        reportRuntimeError(ctx, node.line, "invalid select node");
        return Value::makeError();
    }
    Value* tblVal = resolveLValue(*node.children[0], ctx);
    if (tblVal == nullptr) {
        return Value::makeError();
    }
    if (tblVal->getBaseType() != BaseType::TABLE) {
        reportRuntimeError(ctx, node.line, "select source is not a table");
        return Value::makeError();
    }

    TableVal result;
    result.recordName = !node.recordTypeName.empty() ? node.recordTypeName : tblVal->asTable().recordName;
    result.columns.reserve(node.children.size() - 2);
    for (std::size_t i = 2; i < node.children.size(); ++i) {
        if (node.children[i] == nullptr) {
            reportRuntimeError(ctx, node.line, "malformed select column");
            return Value::makeError();
        }
        result.columns.push_back(node.children[i]->label);
    }

    ASTNode* condAST = node.children[1];
    RecordVal* prevRow = ctx.activeRow;

    for (RecordVal& row : tblVal->asTable().rows) {
        ctx.activeRow = &row;
        bool shouldInclude = true;
        if (condAST != nullptr) {
            Value condVal = condAST->eval(ctx);
            if (ctx.runtimeError || condVal.getBaseType() == BaseType::ERROR) {
                ctx.activeRow = prevRow;
                return Value::makeError();
            }
            if (condVal.getBaseType() != BaseType::BOOL) {
                ctx.activeRow = prevRow;
                reportRuntimeError(ctx, node.line, "select where condition must evaluate to bool");
                return Value::makeError();
            }
            shouldInclude = condVal.asBool();
        }

        if (shouldInclude) {
            RecordVal projected{result.recordName, result.columns, {}};
            for (const std::string& col : result.columns) {
                auto it = row.fields.find(col);
                if (it == row.fields.end()) {
                    ctx.activeRow = prevRow;
                    reportRuntimeError(ctx, node.line, "record '" + row.recordName + "' has no field '" + col + "'");
                    return Value::makeError();
                }
                projected.fields.emplace(col, it->second);
            }
            result.rows.push_back(std::move(projected));
        }
    }

    ctx.activeRow = prevRow;
    return Value::makeTable(result);
}

}

ASTNode::ASTNode(NodeKind kind,
                 const std::string& label,
                 const TypeInfo& type,
                 int line,
                 std::vector<ASTNode*> children)
    : exprType(type.base),
      recordTypeName(type.recordName),
      kind(kind),
      label(label),
      children(std::move(children)),
      line(line) {}

ASTNode::ASTNode(NodeKind kind,
                 const std::string& label,
                 BaseType exprType,
                 const std::string& recordTypeName,
                 int line,
                 std::vector<ASTNode*> children)
    : exprType(exprType),
      recordTypeName(recordTypeName),
      kind(kind),
      label(label),
      children(std::move(children)),
      line(line) {}

ASTNode::~ASTNode() {
    for (ASTNode* child : children) {
        delete child;
    }
}

TypeInfo ASTNode::getTypeInfo() const {
    return TypeInfo{exprType, recordTypeName};
}

void ASTNode::addChild(ASTNode* child) {
    children.push_back(child);
}

Value ASTNode::eval(EvalContext& ctx) const {
    switch (kind) {
        case NodeKind::CONST:
            return evalConst(*this, ctx);
        case NodeKind::ID:
        case NodeKind::FIELD_ACCESS: {
            Value* val = resolveLValue(*this, ctx);
            if (val == nullptr) {
                return Value::makeError();
            }
            return *val;
        }
        case NodeKind::OTHER:
            return Value::defaultFor(TypeInfo{exprType, recordTypeName}, ctx.globalScope);
        case NodeKind::RECORD_LIT:
            return evalRecordLit(*this, ctx);
        case NodeKind::FIELD_INIT:
            if (!children.empty() && children[0] != nullptr) {
                return children[0]->eval(ctx);
            }
            reportRuntimeError(ctx, line, "malformed field initializer '" + label + "'");
            return Value::makeError();
        case NodeKind::UNARY_OP:
            return evalUnaryOp(*this, ctx);
        case NodeKind::BINARY_OP:
            return evalBinaryOp(*this, ctx);
        case NodeKind::ASSIGN:
            return evalAssign(*this, ctx);
        case NodeKind::PRINT:
            return evalPrint(*this, ctx);
        case NodeKind::SHOW:
            return evalShow(*this, ctx);
        case NodeKind::INSERT:
            return evalInsert(*this, ctx);
        case NodeKind::DELETE:
            return evalDelete(*this, ctx);
        case NodeKind::UPDATE:
            return evalUpdate(*this, ctx);
        case NodeKind::UPDATE_FIELD:
            if (!children.empty() && children[0] != nullptr) {
                return children[0]->eval(ctx);
            }
            reportRuntimeError(ctx, line, "malformed update field '" + label + "'");
            return Value::makeError();
        case NodeKind::SELECT:
            return evalSelect(*this, ctx);
    }
    reportRuntimeError(ctx, line, "unknown AST node kind");
    return Value::makeError();
}
