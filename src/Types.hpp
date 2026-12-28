#ifndef TYPES_HPP
#define TYPES_HPP

#include <string>

enum class BaseType {
    INT,
    FLOAT,
    STRING,
    BOOL,
    RECORD,
    TABLE,
    VOID,
    ERROR
};

struct TypeInfo {
    BaseType base = BaseType::VOID;
    std::string recordName;

    bool operator==(const TypeInfo& other) const;
    bool operator!=(const TypeInfo& other) const;
    std::string toString() const;
    bool isNumeric() const;
    bool isPrimitive() const;
    bool isError() const;

    static TypeInfo makeInt();
    static TypeInfo makeFloat();
    static TypeInfo makeString();
    static TypeInfo makeBool();
    static TypeInfo makeVoid();
    static TypeInfo makeError();
    static TypeInfo makeRecord(const std::string& name);
    static TypeInfo makeTable(const std::string& name);
};

#endif
