#include "Types.hpp"

bool TypeInfo::operator==(const TypeInfo& other) const {
    if (base != other.base) {
        return false;
    }
    if (base == BaseType::RECORD || base == BaseType::TABLE) {
        return recordName == other.recordName;
    }
    return true;
}

bool TypeInfo::operator!=(const TypeInfo& other) const {
    return !(*this == other);
}

std::string TypeInfo::toString() const {
    switch (base) {
        case BaseType::INT:
            return "int";
        case BaseType::FLOAT:
            return "float";
        case BaseType::STRING:
            return "string";
        case BaseType::BOOL:
            return "bool";
        case BaseType::RECORD:
            return recordName;
        case BaseType::TABLE:
            return "table<" + recordName + ">";
        case BaseType::VOID:
            return "void";
        case BaseType::ERROR:
            return "error";
    }
    return "error";
}

bool TypeInfo::isNumeric() const {
    return base == BaseType::INT || base == BaseType::FLOAT;
}

bool TypeInfo::isPrimitive() const {
    return base == BaseType::INT ||
           base == BaseType::FLOAT ||
           base == BaseType::STRING ||
           base == BaseType::BOOL;
}

bool TypeInfo::isError() const {
    return base == BaseType::ERROR;
}

TypeInfo TypeInfo::makeInt() {
    return TypeInfo{BaseType::INT, ""};
}

TypeInfo TypeInfo::makeFloat() {
    return TypeInfo{BaseType::FLOAT, ""};
}

TypeInfo TypeInfo::makeString() {
    return TypeInfo{BaseType::STRING, ""};
}

TypeInfo TypeInfo::makeBool() {
    return TypeInfo{BaseType::BOOL, ""};
}

TypeInfo TypeInfo::makeVoid() {
    return TypeInfo{BaseType::VOID, ""};
}

TypeInfo TypeInfo::makeError() {
    return TypeInfo{BaseType::ERROR, ""};
}

TypeInfo TypeInfo::makeRecord(const std::string& name) {
    return TypeInfo{BaseType::RECORD, name};
}

TypeInfo TypeInfo::makeTable(const std::string& name) {
    return TypeInfo{BaseType::TABLE, name};
}
