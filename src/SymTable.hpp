#ifndef SYMTABLE_HPP
#define SYMTABLE_HPP

#include "Types.hpp"
#include "Value.hpp"

#include <ostream>
#include <string>
#include <unordered_map>
#include <vector>

class SymTable;

struct VarSymbol {
    std::string name;
    TypeInfo type;
    Value value;
    int declLine = 0;
};

struct ParamInfo {
    std::string name;
    TypeInfo type;
};

struct FuncSymbol {
    std::string name;
    TypeInfo returnType;
    std::vector<ParamInfo> params;
    int declLine = 0;
};

struct RecordSymbol {
    std::string name;
    std::vector<ParamInfo> fields;
    SymTable* recordScope = nullptr;
    int declLine = 0;

    const ParamInfo* findField(const std::string& fieldName) const;
};

class SymTable {
public:
    explicit SymTable(const std::string& name, SymTable* parent = nullptr);
    SymTable(const SymTable&) = delete;
    SymTable& operator=(const SymTable&) = delete;

    bool addVar(const VarSymbol& sym);
    bool addVar(const std::string& name, const TypeInfo& type, const Value& value, int declLine);
    bool addFunc(const FuncSymbol& sym);
    bool addRecord(const RecordSymbol& sym);

    bool hasLocal(const std::string& id) const;

    VarSymbol* lookupLocalVar(const std::string& id);
    const VarSymbol* lookupLocalVar(const std::string& id) const;

    VarSymbol* lookupVar(const std::string& id);
    const VarSymbol* lookupVar(const std::string& id) const;

    FuncSymbol* lookupFunc(const std::string& id);
    const FuncSymbol* lookupFunc(const std::string& id) const;

    RecordSymbol* lookupRecord(const std::string& id);
    const RecordSymbol* lookupRecord(const std::string& id) const;

    const std::string& getName() const;
    SymTable* getParent() const;
    const std::vector<std::string>& getVarOrder() const;
    const std::vector<std::string>& getFuncOrder() const;
    const std::vector<std::string>& getRecordOrder() const;
    const std::unordered_map<std::string, VarSymbol>& getVars() const;
    const std::unordered_map<std::string, FuncSymbol>& getFuncs() const;
    const std::unordered_map<std::string, RecordSymbol>& getRecords() const;

    void writeToStream(std::ostream& out) const;
    static void dumpAll(const std::vector<SymTable*>& tables, const std::string& filename);

private:
    std::string name;
    SymTable* parent;
    std::unordered_map<std::string, VarSymbol> vars;
    std::vector<std::string> varOrder;
    std::unordered_map<std::string, FuncSymbol> funcs;
    std::vector<std::string> funcOrder;
    std::unordered_map<std::string, RecordSymbol> records;
    std::vector<std::string> recordOrder;
};

#endif
