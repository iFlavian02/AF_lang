#ifndef VALUE_HPP
#define VALUE_HPP

#include "Types.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class SymTable;
struct RecordVal;
struct TableVal;

class Value {
public:
    Value();
    Value(const Value& other);
    Value(Value&& other) noexcept;
    Value& operator=(const Value& other);
    Value& operator=(Value&& other) noexcept;
    ~Value();

    static Value makeInt(int v);
    static Value makeFloat(float v);
    static Value makeString(const std::string& v);
    static Value makeBool(bool v);
    static Value makeRecord(const RecordVal& v);
    static Value makeTable(const TableVal& v);
    static Value makeVoid();
    static Value makeError();
    static Value defaultFor(const TypeInfo& type, const SymTable* globalScope);

    const TypeInfo& getType() const;
    BaseType getBaseType() const;
    int asInt() const;
    float asFloat() const;
    const std::string& asString() const;
    bool asBool() const;
    RecordVal& asRecord();
    const RecordVal& asRecord() const;
    TableVal& asTable();
    const TableVal& asTable() const;

    std::string toPrintString() const;
    std::string toTableString() const;

private:
    TypeInfo type;
    int intVal;
    float floatVal;
    std::string stringVal;
    bool boolVal;
    std::unique_ptr<RecordVal> recordVal;
    std::unique_ptr<TableVal> tableVal;
};

struct RecordVal {
    std::string recordName;
    std::vector<std::string> fieldOrder;
    std::unordered_map<std::string, Value> fields;
};

struct TableVal {
    std::string recordName;
    std::vector<std::string> columns;
    std::vector<RecordVal> rows;
};

#endif
