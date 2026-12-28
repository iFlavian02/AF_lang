#ifndef AST_HPP
#define AST_HPP

#include "Types.hpp"
#include "Value.hpp"

#include <string>
#include <vector>

class SymTable;

enum class NodeKind {
    CONST,
    ID,
    FIELD_ACCESS,
    OTHER,
    RECORD_LIT,
    FIELD_INIT,
    UNARY_OP,
    BINARY_OP,
    ASSIGN,
    PRINT,
    SHOW,
    INSERT,
    UPDATE,
    UPDATE_FIELD,
    DELETE,
    SELECT
};

struct EvalContext {
    SymTable* currentScope = nullptr;
    SymTable* globalScope = nullptr;
    RecordVal* activeRow = nullptr;
    bool runtimeError = false;
};

class ASTNode {
public:
    BaseType exprType;
    std::string recordTypeName;
    NodeKind kind;
    std::string label;
    std::vector<ASTNode*> children;
    int line;

    ASTNode(NodeKind kind,
            const std::string& label,
            const TypeInfo& type,
            int line = 0,
            std::vector<ASTNode*> children = {});

    ASTNode(NodeKind kind,
            const std::string& label,
            BaseType exprType,
            const std::string& recordTypeName,
            int line = 0,
            std::vector<ASTNode*> children = {});

    ASTNode(const ASTNode&) = delete;
    ASTNode& operator=(const ASTNode&) = delete;
    ~ASTNode();

    TypeInfo getTypeInfo() const;
    void addChild(ASTNode* child);
    Value eval(EvalContext& ctx) const;
};

#endif
