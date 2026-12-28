#ifndef COMPILER_HPP
#define COMPILER_HPP

#include "AST.hpp"
#include "SymTable.hpp"
#include "Types.hpp"

#include <string>
#include <vector>

struct FieldInit {
    std::string name;
    ASTNode* value = nullptr;
    int line = 0;
};

class Compiler {
public:
    Compiler();
    Compiler(const Compiler&) = delete;
    Compiler& operator=(const Compiler&) = delete;
    ~Compiler();

    void reportError(int line, const std::string& msg);
    void recordSyntaxError();
    int getSemanticErrorCount() const;
    int getSyntaxErrorCount() const;
    bool hasRuntimeError() const;
    SymTable* getGlobalScope() const;
    SymTable* getCurrentScope() const;
    SymTable* getRunScope() const;
    const std::vector<SymTable*>& getAllTables() const;

    void enterRecordScope(const std::string& name, int line);
    void addRecordField(const std::string& name, const TypeInfo& type, int line);
    void exitRecordScope();

    void beginFunc(const std::string& name, int line);
    void addFuncParam(const std::string& name, const TypeInfo& type, int line);
    void finalizeFunc(const TypeInfo& returnType, int line);

    void enterRunScope();
    void enterQueryScope(const std::string& kind, const std::string& tableName, int line);
    void exitScope();

    ASTNode* declareVar(const std::string& name, const TypeInfo& type, ASTNode* initAST, int line);
    ASTNode* makeConstNode(const TypeInfo& type, const std::string& text, int line);
    ASTNode* makeIdNode(const std::string& name, int line);
    ASTNode* makeFieldAccessNode(const std::string& base, const std::string& field, int line);
    ASTNode* makeFieldAccessNode(ASTNode* baseNode, const std::string& field, int line);
    ASTNode* makeRecordLitNode(const std::string& recName, const std::vector<FieldInit>& fieldInits, int line);
    ASTNode* makeUnaryOpNode(const std::string& op, ASTNode* operand, int line);
    ASTNode* makeBinaryOpNode(const std::string& op, ASTNode* lhs, ASTNode* rhs, int line);
    ASTNode* checkFuncCall(const std::string& name, const std::vector<ASTNode*>& argASTs, int line);
    bool checkCondition(ASTNode* condAST, const std::string& contextName, int line);
    void checkIfCondition(ASTNode* condAST, int line);
    void checkForeach(const std::string& iterVar, const std::string& tableVar, int line);
    void checkReturn(ASTNode* exprAST, int line);

    ASTNode* makeAssignNode(ASTNode* lhsAST, ASTNode* rhsAST, int line);
    ASTNode* makeInsertNode(const std::string& tableName, ASTNode* recordExprAST, int line);
    ASTNode* makeUpdateFieldNode(const std::string& fieldName, ASTNode* exprAST, int line);
    ASTNode* makeUpdateNode(const std::string& tableName, const std::vector<ASTNode*>& updateFields, ASTNode* condAST, int line);
    ASTNode* makeDeleteNode(const std::string& tableName, ASTNode* condAST, int line);
    ASTNode* makeSelectNode(const std::string& tableName, const std::vector<std::string>& fields, ASTNode* condAST, int line);
    ASTNode* makePrintNode(ASTNode* exprAST, int line);
    ASTNode* makeShowNode(ASTNode* tableExprAST, int line);

    void finishProgram(const std::vector<ASTNode*>& globalInitASTs, const std::vector<ASTNode*>& runStmtASTs);
    void finishProgram(std::vector<ASTNode*>* globalInitASTs, std::vector<ASTNode*>* runStmtASTs);

    void finishRecordScope(std::string* name);
    void addRecordField(std::string* name, TypeInfo* type, int line);
    void addFuncParam(std::string* name, TypeInfo* type, int line);
    void finishFunc(std::string* name, TypeInfo* returnType, std::vector<ASTNode*>* decls, std::vector<ASTNode*>* stmts);
    std::vector<ASTNode*>* finishRunBlock(std::vector<ASTNode*>* decls, std::vector<ASTNode*>* stmts);
    ASTNode* declareVar(std::string* name, TypeInfo* type, ASTNode* initAST, int line);
    ASTNode* makeConstNode(const TypeInfo& type, std::string* text, int line);
    ASTNode* makeIdNode(std::string* name, int line);
    ASTNode* makeFieldAccessNode(ASTNode* baseNode, std::string* field, int line);
    ASTNode* makeRecordLitNode(std::string* recName, std::vector<FieldInit>* fieldInits, int line);
    ASTNode* checkFuncCall(std::string* name, std::vector<ASTNode*>* argASTs, int line);
    void finishIf(ASTNode* condAST, std::vector<ASTNode*>* thenStmts, std::vector<ASTNode*>* elseStmts, int line);
    void finishForeach(std::string* iterVar, std::string* tableVar, std::vector<ASTNode*>* bodyStmts);
    ASTNode* checkReturnAndDiscard(ASTNode* exprAST, int line);
    ASTNode* makeInsertNode(std::string* tableName, ASTNode* recordExprAST, int line);
    ASTNode* makeUpdateFieldNode(std::string* fieldName, ASTNode* exprAST, int line);
    ASTNode* finishUpdate(std::string* tableName, std::vector<ASTNode*>* updateFields, ASTNode* condAST, int line);
    ASTNode* finishDelete(std::string* tableName, ASTNode* condAST, int line);
    ASTNode* finishSelect(std::string* tableName, std::vector<std::string>* fields, ASTNode* condAST, int line);

    static TypeInfo* makeType(const TypeInfo& type);
    static TypeInfo* makeRecordType(std::string* name);
    static TypeInfo* makeTableType(std::string* name);
    static std::vector<ASTNode*>* makeNodeList();
    static std::vector<ASTNode*>* makeNodeList(ASTNode* first);
    static std::vector<ASTNode*>* appendNode(std::vector<ASTNode*>* list, ASTNode* node);
    static std::vector<ASTNode*>* concatNodes(std::vector<ASTNode*>* first, std::vector<ASTNode*>* second);
    static std::vector<std::string>* makeStringList(std::string* first);
    static std::vector<std::string>* appendString(std::vector<std::string>* list, std::string* item);
    static FieldInit* makeFieldInit(std::string* name, ASTNode* value, int line);
    static std::vector<FieldInit>* makeFieldInitList(FieldInit* first);
    static std::vector<FieldInit>* appendFieldInit(std::vector<FieldInit>* list, FieldInit* item);
    static ASTNode* discardNode(ASTNode* node);
    static void freeFieldInit(FieldInit* item);
    static void freeFieldInits(std::vector<FieldInit>* items);
    static void freeNode(ASTNode* node);
    static void freeNodes(std::vector<ASTNode*>* nodes);

private:
    struct QueryScopeInfo {
        SymTable* scope = nullptr;
        std::string tableName;
        RecordSymbol* recordSym = nullptr;
        bool valid = false;
    };

    SymTable* globalScope;
    SymTable* currentScope;
    SymTable* runScope;
    SymTable* activeFuncScope;
    std::vector<SymTable*> allTables;
    std::vector<QueryScopeInfo> queryStack;
    int semanticErrors;
    int syntaxErrors;
    bool runtimeError;
    int queryCounter;
    bool inRecordDef;
    bool pendingRecordValid;
    RecordSymbol pendingRecord;
    bool inFuncDef;
    bool pendingFuncValid;
    FuncSymbol pendingFunc;
    TypeInfo currentFuncReturnType;

    bool validateType(const TypeInfo& type, bool allowVoid, int line, const std::string& context);
    bool checkAssignCompatibility(const std::string& targetLabel, const TypeInfo& lhsType, const ASTNode* rhsAST, int line);
    RecordSymbol* resolveQueryTarget(const std::string& tableName, const std::string& queryKind, int line, TypeInfo& outTableType);
};

#endif
