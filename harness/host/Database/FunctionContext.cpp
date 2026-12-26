#include "Database/Database.hpp"

#include <sqlite3.h>

namespace Database {
namespace {
constexpr GUID UnknownId = {0x6329246f, 0x1199, 0x440f, {0xbd, 0x8c, 0x35, 0x28, 0xcc, 0x03, 0xbb, 0x7d}};
constexpr GUID FunctionContextId = {0x1fc07c4c, 0x361a, 0x41e9, {0x84, 0x86, 0x09, 0x9a, 0x98, 0xc6, 0x21, 0x83}};
inline GUID GetUnknownId() { return UnknownId; }
inline GUID GetFunctionContextId() { return FunctionContextId; }
} // namespace

// Linux Civ6 VA 0x395cd74
FunctionContext::FunctionContext(sqlite3_context* context, unsigned int arguments, sqlite3_value** values)
    : m_pContext(context), m_uiArguments(arguments), m_pValues(values) {}

// Linux Civ6 VA 0x395cd8e
// Linux Civ6 VA 0x395cd90
FunctionContext::~FunctionContext() {}

// Linux Civ6 VA 0x395cda0
void FunctionContext::operator delete(void* data) { sqlite3_free(data); }

// Linux Civ6 VA 0x395cdb0
void* FunctionContext::QueryInterface(GUID id) {
    if (id == GetUnknownId() || id == GetFunctionContextId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

// Linux Civ6 VA 0x395ce06
int FunctionContext::IncrementReference() { return ++m_iReferences; }

// Linux Civ6 VA 0x395ce10
int FunctionContext::DecrementReference() {
    int references = m_iReferences;
    if (references == 1) {
        delete this;
        return 0;
    }
    m_iReferences = --references;
    return references;
}

// Linux Civ6 VA 0x395ce30
int FunctionContext::GetReferenceCount() { return m_iReferences; }

// Linux Civ6 VA 0x395ce34
void FunctionContext::Destroy() { DecrementReference(); }

// Linux Civ6 VA 0x395ce4c
void* FunctionContext::operator new(std::size_t bytes) { return sqlite3_malloc(bytes); }

// Linux Civ6 VA 0x395ce52
unsigned int FunctionContext::GetArgumentCount() const { return m_uiArguments; }

// Linux Civ6 VA 0x395ce56
ColumnTypes FunctionContext::GetArgumentType(unsigned int argument) const {
    if (argument < m_uiArguments) {
        switch (sqlite3_value_type(m_pValues[argument])) {
        case SQLITE_INTEGER: return ColumnTypes::COLTYPE_INT;
        case SQLITE_FLOAT: return ColumnTypes::COLTYPE_REAL;
        case SQLITE_TEXT: return ColumnTypes::COLTYPE_TEXT;
        case SQLITE_NULL: return ColumnTypes::COLTYPE_NULL;
        }
    }
    return ColumnTypes(-1);
}

// Linux Civ6 VA 0x395ce88
const char* FunctionContext::GetText(unsigned int argument) {
    if (argument < m_uiArguments) return reinterpret_cast<const char*>(sqlite3_value_text(m_pValues[argument]));
    return nullptr;
}

// Linux Civ6 VA 0x395cea0
bool FunctionContext::GetBool(unsigned int argument) {
    if (argument < m_uiArguments) {
        switch (sqlite3_value_type(m_pValues[argument])) {
        case SQLITE_TEXT: {
            const char first = *reinterpret_cast<const char*>(sqlite3_value_text(m_pValues[argument]));
            if (first == 't' || first == 'T') return true;
            if (first == 'f' || first == 'F') return false;
            break;
        }
        case SQLITE_INTEGER:
            return FunctionContext::GetInt(argument) != 0;
        }
    }
    return false;
}

// Linux Civ6 VA 0x395cf24
int FunctionContext::GetInt(unsigned int argument) {
    if (argument < m_uiArguments) return sqlite3_value_int(m_pValues[argument]);
    return 0;
}

// Linux Civ6 VA 0x395cf3c
long FunctionContext::GetInt64(unsigned int argument) {
    if (argument < m_uiArguments) return sqlite3_value_int64(m_pValues[argument]);
    return 0;
}

// Linux Civ6 VA 0x395cf54
double FunctionContext::GetReal(unsigned int argument) {
    if (argument < m_uiArguments) return sqlite3_value_double(m_pValues[argument]);
    return 0;
}

// Linux Civ6 VA 0x395cf6c
void FunctionContext::SetErrorResult(const char* message) { sqlite3_result_error(m_pContext, message, -1); }

// Linux Civ6 VA 0x395cf7a
void FunctionContext::SetNULLResult() { sqlite3_result_null(m_pContext); }

// Linux Civ6 VA 0x395cf84
void FunctionContext::SetResult(int value) { sqlite3_result_int(m_pContext, value); }

// Linux Civ6 VA 0x395cf8e
void FunctionContext::SetResult(long value) { sqlite3_result_int64(m_pContext, value); }

// Linux Civ6 VA 0x395cf98
void FunctionContext::SetResult(double value) { sqlite3_result_double(m_pContext, value); }

// Linux Civ6 VA 0x395cfa2
void FunctionContext::SetResult(const char* text) { sqlite3_result_text(m_pContext, text, -1, SQLITE_TRANSIENT); }

// Linux Civ6 VA 0x395cfb8
void FunctionContext::SetResult(const char* text, int length) {
    sqlite3_result_text(m_pContext, text, length, SQLITE_TRANSIENT);
}

// Linux Civ6 VA 0x395cfc8
void FunctionContext::SetResultLiteral(const char* text) { sqlite3_result_text(m_pContext, text, -1, SQLITE_STATIC); }

// Linux Civ6 VA 0x395cfd8
sqlite3_context* FunctionContext::Sqlite3Context() { return m_pContext; }

// Linux Civ6 VA 0x395cfde
sqlite3_value** FunctionContext::Sqlite3Values() { return m_pValues; }

} // namespace Database
