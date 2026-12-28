#include "SymTable.hpp"

#include <fstream>
#include <iostream>

const ParamInfo* RecordSymbol::findField(const std::string& fieldName) const {
    for (const ParamInfo& field : fields) {
        if (field.name == fieldName) {
            return &field;
        }
    }
    return nullptr;
}

SymTable::SymTable(const std::string& name, SymTable* parent)
    : name(name),
      parent(parent) {}

bool SymTable::addVar(const VarSymbol& sym) {
    if (hasLocal(sym.name)) {
        return false;
    }
    vars.emplace(sym.name, sym);
    varOrder.push_back(sym.name);
    return true;
}

bool SymTable::addVar(const std::string& varName, const TypeInfo& type, const Value& value, int declLine) {
    return addVar(VarSymbol{varName, type, value, declLine});
}

bool SymTable::addFunc(const FuncSymbol& sym) {
    if (hasLocal(sym.name)) {
        return false;
    }
    funcs.emplace(sym.name, sym);
    funcOrder.push_back(sym.name);
    return true;
}

bool SymTable::addRecord(const RecordSymbol& sym) {
    if (hasLocal(sym.name)) {
        return false;
    }
    records.emplace(sym.name, sym);
    recordOrder.push_back(sym.name);
    return true;
}

bool SymTable::hasLocal(const std::string& id) const {
    return vars.find(id) != vars.end() ||
           funcs.find(id) != funcs.end() ||
           records.find(id) != records.end();
}

VarSymbol* SymTable::lookupLocalVar(const std::string& id) {
    auto it = vars.find(id);
    return it == vars.end() ? nullptr : &it->second;
}

const VarSymbol* SymTable::lookupLocalVar(const std::string& id) const {
    auto it = vars.find(id);
    return it == vars.end() ? nullptr : &it->second;
}

VarSymbol* SymTable::lookupVar(const std::string& id) {
    for (SymTable* cur = this; cur != nullptr; cur = cur->parent) {
        auto it = cur->vars.find(id);
        if (it != cur->vars.end()) {
            return &it->second;
        }
    }
    return nullptr;
}

const VarSymbol* SymTable::lookupVar(const std::string& id) const {
    for (const SymTable* cur = this; cur != nullptr; cur = cur->parent) {
        auto it = cur->vars.find(id);
        if (it != cur->vars.end()) {
            return &it->second;
        }
    }
    return nullptr;
}

FuncSymbol* SymTable::lookupFunc(const std::string& id) {
    for (SymTable* cur = this; cur != nullptr; cur = cur->parent) {
        auto it = cur->funcs.find(id);
        if (it != cur->funcs.end()) {
            return &it->second;
        }
    }
    return nullptr;
}

const FuncSymbol* SymTable::lookupFunc(const std::string& id) const {
    for (const SymTable* cur = this; cur != nullptr; cur = cur->parent) {
        auto it = cur->funcs.find(id);
        if (it != cur->funcs.end()) {
            return &it->second;
        }
    }
    return nullptr;
}

RecordSymbol* SymTable::lookupRecord(const std::string& id) {
    for (SymTable* cur = this; cur != nullptr; cur = cur->parent) {
        auto it = cur->records.find(id);
        if (it != cur->records.end()) {
            return &it->second;
        }
    }
    return nullptr;
}

const RecordSymbol* SymTable::lookupRecord(const std::string& id) const {
    for (const SymTable* cur = this; cur != nullptr; cur = cur->parent) {
        auto it = cur->records.find(id);
        if (it != cur->records.end()) {
            return &it->second;
        }
    }
    return nullptr;
}

const std::string& SymTable::getName() const {
    return name;
}

SymTable* SymTable::getParent() const {
    return parent;
}

const std::vector<std::string>& SymTable::getVarOrder() const {
    return varOrder;
}

const std::vector<std::string>& SymTable::getFuncOrder() const {
    return funcOrder;
}

const std::vector<std::string>& SymTable::getRecordOrder() const {
    return recordOrder;
}

const std::unordered_map<std::string, VarSymbol>& SymTable::getVars() const {
    return vars;
}

const std::unordered_map<std::string, FuncSymbol>& SymTable::getFuncs() const {
    return funcs;
}

const std::unordered_map<std::string, RecordSymbol>& SymTable::getRecords() const {
    return records;
}

void SymTable::writeToStream(std::ostream& out) const {
    out << "SymTable: " << name << "\n";
    out << "Parent: " << (parent != nullptr ? parent->name : "NULL") << "\n";

    out << "Variables:\n";
    if (varOrder.empty()) {
        out << "  (none)\n";
    } else {
        for (const std::string& varName : varOrder) {
            const VarSymbol& var = vars.at(varName);
            std::string formatted = var.value.toPrintString();
            if (var.value.getBaseType() == BaseType::STRING) {
                formatted = "\"" + formatted + "\"";
            }
            out << "  " << var.name << " : " << var.type.toString()
                << " = " << formatted << " (line " << var.declLine << ")\n";
        }
    }

    out << "Functions:\n";
    if (funcOrder.empty()) {
        out << "  (none)\n";
    } else {
        for (const std::string& funcName : funcOrder) {
            const FuncSymbol& fn = funcs.at(funcName);
            out << "  " << fn.name << "(";
            for (std::size_t i = 0; i < fn.params.size(); ++i) {
                if (i > 0) {
                    out << ", ";
                }
                out << fn.params[i].name << ": " << fn.params[i].type.toString();
            }
            out << ") -> " << fn.returnType.toString()
                << " (line " << fn.declLine << ")\n";
        }
    }

    out << "Records:\n";
    if (recordOrder.empty()) {
        out << "  (none)\n";
    } else {
        for (const std::string& recName : recordOrder) {
            const RecordSymbol& rec = records.at(recName);
            out << "  " << rec.name << " { ";
            for (std::size_t i = 0; i < rec.fields.size(); ++i) {
                if (i > 0) {
                    out << ", ";
                }
                out << rec.fields[i].name << ": " << rec.fields[i].type.toString();
            }
            out << " } (line " << rec.declLine << ")\n";
        }
    }

    out << "\n";
}

void SymTable::dumpAll(const std::vector<SymTable*>& tables, const std::string& filename) {
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Error: cannot open " << filename << " for writing\n";
        return;
    }
    for (SymTable* table : tables) {
        if (table != nullptr) {
            table->writeToStream(out);
        }
    }
}
