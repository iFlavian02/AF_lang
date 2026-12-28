#include "Value.hpp"
#include "SymTable.hpp"

#include <sstream>
#include <unordered_set>

namespace {

std::string formatRecord(const RecordVal& rec) {
    std::string out = rec.recordName + " { ";
    for (std::size_t i = 0; i < rec.fieldOrder.size(); ++i) {
        if (i > 0) {
            out += ", ";
        }
        const std::string& fieldName = rec.fieldOrder[i];
        out += fieldName + ": ";
        auto it = rec.fields.find(fieldName);
        if (it == rec.fields.end()) {
            out += "<missing>";
        } else if (it->second.getBaseType() == BaseType::STRING) {
            out += "\"" + it->second.toPrintString() + "\"";
        } else {
            out += it->second.toPrintString();
        }
    }
    out += " }";
    return out;
}

std::string formatFloat(float v) {
    if (v == 0.0f) {
        v = 0.0f;
    }
    std::ostringstream oss;
    oss << v;
    std::string s = oss.str();
    if (s.find('.') == std::string::npos &&
        s.find('e') == std::string::npos &&
        s.find('E') == std::string::npos &&
        s.find("nan") == std::string::npos &&
        s.find("inf") == std::string::npos) {
        s += ".0";
    }
    return s;
}

std::string padRight(const std::string& s, std::size_t width) {
    if (s.size() >= width) {
        return s;
    }
    return s + std::string(width - s.size(), ' ');
}

Value defaultForImpl(const TypeInfo& type,
                     const SymTable* globalScope,
                     std::unordered_set<std::string>& visiting) {
    switch (type.base) {
        case BaseType::INT:
            return Value::makeInt(0);
        case BaseType::FLOAT:
            return Value::makeFloat(0.0f);
        case BaseType::STRING:
            return Value::makeString("");
        case BaseType::BOOL:
            return Value::makeBool(false);
        case BaseType::RECORD: {
            RecordVal rec{type.recordName, {}, {}};
            if (globalScope != nullptr && visiting.insert(type.recordName).second) {
                const RecordSymbol* sym = globalScope->lookupRecord(type.recordName);
                if (sym != nullptr) {
                    for (const ParamInfo& field : sym->fields) {
                        rec.fieldOrder.push_back(field.name);
                        rec.fields.emplace(field.name, defaultForImpl(field.type, globalScope, visiting));
                    }
                }
                visiting.erase(type.recordName);
            }
            return Value::makeRecord(rec);
        }
        case BaseType::TABLE: {
            TableVal tbl{type.recordName, {}, {}};
            if (globalScope != nullptr) {
                const RecordSymbol* sym = globalScope->lookupRecord(type.recordName);
                if (sym != nullptr) {
                    for (const ParamInfo& field : sym->fields) {
                        tbl.columns.push_back(field.name);
                    }
                }
            }
            return Value::makeTable(tbl);
        }
        case BaseType::VOID:
            return Value::makeVoid();
        case BaseType::ERROR:
            return Value::makeError();
    }
    return Value::makeError();
}

}

Value::Value()
    : type(TypeInfo::makeVoid()),
      intVal(0),
      floatVal(0.0f),
      stringVal(),
      boolVal(false),
      recordVal(),
      tableVal() {}

Value::Value(const Value& other)
    : type(other.type),
      intVal(other.intVal),
      floatVal(other.floatVal),
      stringVal(other.stringVal),
      boolVal(other.boolVal),
      recordVal(other.recordVal ? std::make_unique<RecordVal>(*other.recordVal) : nullptr),
      tableVal(other.tableVal ? std::make_unique<TableVal>(*other.tableVal) : nullptr) {}

Value::Value(Value&& other) noexcept
    : type(std::move(other.type)),
      intVal(other.intVal),
      floatVal(other.floatVal),
      stringVal(std::move(other.stringVal)),
      boolVal(other.boolVal),
      recordVal(std::move(other.recordVal)),
      tableVal(std::move(other.tableVal)) {}

Value& Value::operator=(const Value& other) {
    if (this == &other) {
        return *this;
    }
    type = other.type;
    intVal = other.intVal;
    floatVal = other.floatVal;
    stringVal = other.stringVal;
    boolVal = other.boolVal;
    recordVal = other.recordVal ? std::make_unique<RecordVal>(*other.recordVal) : nullptr;
    tableVal = other.tableVal ? std::make_unique<TableVal>(*other.tableVal) : nullptr;
    return *this;
}

Value& Value::operator=(Value&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    type = std::move(other.type);
    intVal = other.intVal;
    floatVal = other.floatVal;
    stringVal = std::move(other.stringVal);
    boolVal = other.boolVal;
    recordVal = std::move(other.recordVal);
    tableVal = std::move(other.tableVal);
    return *this;
}

Value::~Value() = default;

Value Value::makeInt(int v) {
    Value val;
    val.type = TypeInfo::makeInt();
    val.intVal = v;
    return val;
}

Value Value::makeFloat(float v) {
    Value val;
    val.type = TypeInfo::makeFloat();
    val.floatVal = v;
    return val;
}

Value Value::makeString(const std::string& v) {
    Value val;
    val.type = TypeInfo::makeString();
    val.stringVal = v;
    return val;
}

Value Value::makeBool(bool v) {
    Value val;
    val.type = TypeInfo::makeBool();
    val.boolVal = v;
    return val;
}

Value Value::makeRecord(const RecordVal& v) {
    Value val;
    val.type = TypeInfo::makeRecord(v.recordName);
    val.recordVal = std::make_unique<RecordVal>(v);
    return val;
}

Value Value::makeTable(const TableVal& v) {
    Value val;
    val.type = TypeInfo::makeTable(v.recordName);
    val.tableVal = std::make_unique<TableVal>(v);
    return val;
}

Value Value::makeVoid() {
    Value val;
    val.type = TypeInfo::makeVoid();
    return val;
}

Value Value::makeError() {
    Value val;
    val.type = TypeInfo::makeError();
    return val;
}

Value Value::defaultFor(const TypeInfo& type, const SymTable* globalScope) {
    std::unordered_set<std::string> visiting;
    return defaultForImpl(type, globalScope, visiting);
}

const TypeInfo& Value::getType() const {
    return type;
}

BaseType Value::getBaseType() const {
    return type.base;
}

int Value::asInt() const {
    return intVal;
}

float Value::asFloat() const {
    return floatVal;
}

const std::string& Value::asString() const {
    return stringVal;
}

bool Value::asBool() const {
    return boolVal;
}

RecordVal& Value::asRecord() {
    if (!recordVal) {
        recordVal = std::make_unique<RecordVal>();
        recordVal->recordName = type.recordName;
    }
    return *recordVal;
}

const RecordVal& Value::asRecord() const {
    static const RecordVal empty{};
    if (!recordVal) {
        return empty;
    }
    return *recordVal;
}

TableVal& Value::asTable() {
    if (!tableVal) {
        tableVal = std::make_unique<TableVal>();
        tableVal->recordName = type.recordName;
    }
    return *tableVal;
}

const TableVal& Value::asTable() const {
    static const TableVal empty{};
    if (!tableVal) {
        return empty;
    }
    return *tableVal;
}

std::string Value::toPrintString() const {
    switch (type.base) {
        case BaseType::INT:
            return std::to_string(intVal);
        case BaseType::FLOAT:
            return formatFloat(floatVal);
        case BaseType::STRING:
            return stringVal;
        case BaseType::BOOL:
            return boolVal ? "true" : "false";
        case BaseType::RECORD:
            if (!recordVal) {
                return type.recordName + " { }";
            }
            return formatRecord(*recordVal);
        case BaseType::TABLE: {
            std::string out = "table<" + type.recordName + "> [";
            if (tableVal) {
                for (std::size_t i = 0; i < tableVal->rows.size(); ++i) {
                    if (i > 0) {
                        out += ", ";
                    }
                    out += formatRecord(tableVal->rows[i]);
                }
            }
            out += "]";
            return out;
        }
        case BaseType::VOID:
            return "void";
        case BaseType::ERROR:
            return "<error>";
    }
    return "<error>";
}

std::string Value::toTableString() const {
    if (type.base != BaseType::TABLE || !tableVal) {
        return toPrintString() + "\n";
    }
    if (tableVal->columns.empty()) {
        return "(empty table)\n";
    }

    const std::size_t colCount = tableVal->columns.size();
    std::vector<std::size_t> widths(colCount, 0);
    for (std::size_t c = 0; c < colCount; ++c) {
        widths[c] = tableVal->columns[c].size();
    }

    std::vector<std::vector<std::string>> renderedRows;
    renderedRows.reserve(tableVal->rows.size());
    for (const RecordVal& row : tableVal->rows) {
        std::vector<std::string> cells;
        cells.reserve(colCount);
        for (std::size_t c = 0; c < colCount; ++c) {
            auto it = row.fields.find(tableVal->columns[c]);
            std::string cell = (it == row.fields.end()) ? "" : it->second.toPrintString();
            if (cell.size() > widths[c]) {
                widths[c] = cell.size();
            }
            cells.push_back(std::move(cell));
        }
        renderedRows.push_back(std::move(cells));
    }

    std::string out;
    out += "|";
    for (std::size_t c = 0; c < colCount; ++c) {
        out += " " + padRight(tableVal->columns[c], widths[c]) + " |";
    }
    out += "\n";

    out += "|";
    for (std::size_t c = 0; c < colCount; ++c) {
        out += std::string(widths[c] + 2, '-') + "|";
    }
    out += "\n";

    for (const std::vector<std::string>& row : renderedRows) {
        out += "|";
        for (std::size_t c = 0; c < colCount; ++c) {
            out += " " + padRight(row[c], widths[c]) + " |";
        }
        out += "\n";
    }

    return out;
}
