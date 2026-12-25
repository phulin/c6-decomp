#include <sqlite3.h>

#include "Database/Database.hpp"

namespace Database {
namespace {
constexpr GUID UnknownId = {0x6329246f, 0x1199, 0x440f, {0xbd, 0x8c, 0x35, 0x28, 0xcc, 0x03, 0xbb, 0x7d}};
constexpr GUID QueryId = {0x5406fbf5, 0xc9c1, 0x48a4, {0x92, 0x72, 0xd5, 0x0f, 0xde, 0x69, 0xe1, 0xf5}};
inline GUID GetUnknownId() { return UnknownId; }
inline GUID GetQueryId() { return QueryId; }
} // namespace

// Linux Civ6 VA 0x395d124
Query::Query(Connection& connection, sqlite3_stmt* statement)
    : m_iReferences(1), m_pConnection(&connection), m_pStatement(statement) {}

// Linux Civ6 VA 0x395d152
// Linux Civ6 VA 0x395d1da
Query::~Query() { Query::Release(); }

// Linux Civ6 VA 0x395d1ba
void Query::Release() {
    if (m_pStatement) {
        m_pConnection->ReleaseStatement(m_pStatement);
        m_pStatement = nullptr;
    }
}

// Linux Civ6 VA 0x395d1f6
void Query::operator delete(void* data) { sqlite3_free(data); }

// Linux Civ6 VA 0x395d206
void* Query::QueryInterface(GUID id) {
    if (id == GetUnknownId() || id == GetQueryId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

// Linux Civ6 VA 0x395d25c
int Query::IncrementReference() { return ++m_iReferences; }

// Linux Civ6 VA 0x395d266
int Query::DecrementReference() {
    int references = m_iReferences;
    if (references == 1) {
        delete this;
        return 0;
    }
    m_iReferences = --references;
    return references;
}

// Linux Civ6 VA 0x395d286
int Query::GetReferenceCount() { return m_iReferences; }

// Linux Civ6 VA 0x395d28a
void Query::Destroy() { DecrementReference(); }

// Linux Civ6 VA 0x395d2a2
void* Query::operator new(std::size_t bytes) { return sqlite3_malloc(bytes); }

// Linux Civ6 VA 0x395d2a8
bool Query::Execute() {
    if (!m_pStatement) return false;
    const int result = sqlite3_step(m_pStatement);
    if (result == SQLITE_DONE) return true;
    if (result == SQLITE_ROW) m_pConnection->Connection::LogWarning("A row was returned during an Execute command.");
    else m_pConnection->Connection::LogError(m_pConnection->Connection::ErrorMessage());
    char message[512];
    sqlite3_snprintf(sizeof(message), message, "While executing - '%s'", sqlite3_sql(m_pStatement));
    m_pConnection->Connection::LogMessage(message);
    return false;
}

// Linux Civ6 VA 0x395d33e
bool Query::TryExecute() {
    if (!m_pStatement) return false;
    const int result = sqlite3_step(m_pStatement);
    if (result != SQLITE_DONE && result != SQLITE_ABORT && result != SQLITE_CONSTRAINT) {
        if (result == SQLITE_ROW) m_pConnection->Connection::LogWarning("A row was returned during an Execute command.");
        else m_pConnection->Connection::LogError(m_pConnection->Connection::ErrorMessage());
        char message[512];
        sqlite3_snprintf(sizeof(message), message, "While executing - '%s'", sqlite3_sql(m_pStatement));
        m_pConnection->Connection::LogMessage(message);
    }
    return result == SQLITE_DONE || result == SQLITE_ABORT || result == SQLITE_CONSTRAINT;
}

// Linux Civ6 VA 0x395d3f0
bool Query::Step() {
    if (!m_pStatement) return false;
    const int result = sqlite3_step(m_pStatement);
    if (result != SQLITE_ROW && result != SQLITE_DONE) {
        m_pConnection->Connection::LogError(m_pConnection->Connection::ErrorMessage());
        char message[512];
        sqlite3_snprintf(sizeof(message), message, "While executing - '%s'", sqlite3_sql(m_pStatement));
        m_pConnection->Connection::LogMessage(message);
    }
    return result == SQLITE_ROW;
}

// Linux Civ6 VA 0x395d476
bool Query::IsBusy() const { return sqlite3_stmt_busy(m_pStatement) != 0; }

// Linux Civ6 VA 0x395d488
bool Query::IsReadOnly() const { return sqlite3_stmt_readonly(m_pStatement) != 0; }

// Linux Civ6 VA 0x395d49a
bool Query::Reset() {
    if (!m_pStatement || sqlite3_reset(m_pStatement) != SQLITE_OK) return false;
    return sqlite3_clear_bindings(m_pStatement) == SQLITE_OK;
}

// Linux Civ6 VA 0x395d4c4
bool Query::TryReset() {
    if (!m_pStatement) return false;
    sqlite3_reset(m_pStatement);
    return sqlite3_clear_bindings(m_pStatement) == SQLITE_OK;
}

// Linux Civ6 VA 0x395d4ea
bool Query::Bind(int parameter, const char* text, int length, bool copy) {
    const int result = sqlite3_bind_text(m_pStatement, parameter, text, length, copy ? SQLITE_TRANSIENT : SQLITE_STATIC);
    if (result != SQLITE_OK) m_pConnection->Connection::LogError(m_pConnection->Connection::ErrorMessage());
    return result == SQLITE_OK;
}

// Linux Civ6 VA 0x395d528
bool Query::Bind(int parameter, const char* text, bool copy) { return Query::Bind(parameter, text, -1, copy); }

// Linux Civ6 VA 0x395d538
bool Query::Bind(int parameter, double value) {
    const int result = sqlite3_bind_double(m_pStatement, parameter, value);
    if (result != SQLITE_OK) m_pConnection->Connection::LogError(m_pConnection->Connection::ErrorMessage());
    return result == SQLITE_OK;
}

// Linux Civ6 VA 0x395d572
bool Query::Bind(int parameter, int value) {
    const int result = sqlite3_bind_int(m_pStatement, parameter, value);
    if (result != SQLITE_OK) m_pConnection->Connection::LogError(m_pConnection->Connection::ErrorMessage());
    return result == SQLITE_OK;
}

// Linux Civ6 VA 0x395d5ac
bool Query::Bind(int parameter, long value) {
    const int result = sqlite3_bind_int64(m_pStatement, parameter, value);
    if (result != SQLITE_OK) m_pConnection->Connection::LogError(m_pConnection->Connection::ErrorMessage());
    return result == SQLITE_OK;
}

// Linux Civ6 VA 0x395d5e6
bool Query::BindNULL(int parameter) {
    const int result = sqlite3_bind_null(m_pStatement, parameter);
    if (result != SQLITE_OK) m_pConnection->Connection::LogError(m_pConnection->Connection::ErrorMessage());
    return result == SQLITE_OK;
}

// Linux Civ6 VA 0x395d61e
bool Query::BindBlob(int parameter, void* data, int length) {
    const int result = sqlite3_bind_blob(m_pStatement, parameter, data, length, SQLITE_STATIC);
    if (result != SQLITE_OK) m_pConnection->Connection::LogError(m_pConnection->Connection::ErrorMessage());
    return result == SQLITE_OK;
}

// Linux Civ6 VA 0x395d65a
bool Query::BindBlobCopy(int parameter, void* data, int length) {
    const int result = sqlite3_bind_blob(m_pStatement, parameter, data, length, SQLITE_TRANSIENT);
    if (result != SQLITE_OK) m_pConnection->Connection::LogError(m_pConnection->Connection::ErrorMessage());
    return result == SQLITE_OK;
}

// Linux Civ6 VA 0x395d69c
bool Query::BindText(int parameter, const char* text, int length) {
    const int result = sqlite3_bind_text(m_pStatement, parameter, text, length, SQLITE_STATIC);
    if (result != SQLITE_OK) m_pConnection->Connection::LogError(m_pConnection->Connection::ErrorMessage());
    return result == SQLITE_OK;
}

// Linux Civ6 VA 0x395d6d8
bool Query::BindTextCopy(int parameter, const char* text, int length) {
    const int result = sqlite3_bind_text(m_pStatement, parameter, text, length, SQLITE_TRANSIENT);
    if (result != SQLITE_OK) m_pConnection->Connection::LogError(m_pConnection->Connection::ErrorMessage());
    return result == SQLITE_OK;
}

// Linux Civ6 VA 0x395d71a
int Query::ParameterCount() const { return sqlite3_bind_parameter_count(m_pStatement); }

// Linux Civ6 VA 0x395d724
int Query::ParameterIndex(const char* name) const { return sqlite3_bind_parameter_index(m_pStatement, name); }

// Linux Civ6 VA 0x395d72e
const char* Query::ParameterName(int parameter) const { return sqlite3_bind_parameter_name(m_pStatement, parameter); }

// Linux Civ6 VA 0x395d738
int Query::ColumnCount() const { return m_pStatement ? sqlite3_column_count(m_pStatement) : 0; }

// Linux Civ6 VA 0x395d748
const char* Query::ColumnName(int column) { return m_pStatement ? sqlite3_column_name(m_pStatement, column) : nullptr; }

// Linux Civ6 VA 0x395d758
const char* Query::ColumnTypeName(int column) {
    switch (Query::ColumnType(column)) {
    case ColumnTypes::COLTYPE_INT: return "integer";
    case ColumnTypes::COLTYPE_REAL: return "real";
    case ColumnTypes::COLTYPE_TEXT: return "text";
    case ColumnTypes::COLTYPE_NULL: return "null";
    case ColumnTypes::COLTYPE_BOOL: return "boolean";
    default: return nullptr;
    }
}

// Linux Civ6 VA 0x395d778
ColumnTypes Query::ColumnType(int column) {
    if (!m_pStatement) return ColumnTypes::COLTYPE_NULL;
    const int type = sqlite3_column_type(m_pStatement, column);
    if (type == SQLITE_INTEGER) {
        const char* declared = sqlite3_column_decltype(m_pStatement, column);
        if (!declared) return ColumnTypes::COLTYPE_INT;
        return sqlite3_stricmp(declared, "boolean") == 0 ? ColumnTypes::COLTYPE_BOOL : ColumnTypes::COLTYPE_INT;
    }
    return static_cast<ColumnTypes>(type);
}

// Linux Civ6 VA 0x395d7d6
const char* Query::GetText(const char* column) { return Query::GetText(Query::ColumnPosition(column)); }

// Linux Civ6 VA 0x395d7f4
const char* Query::GetText(int column) {
    return m_pStatement ? reinterpret_cast<const char*>(sqlite3_column_text(m_pStatement, column)) : nullptr;
}

// Linux Civ6 VA 0x395d804
int Query::ColumnPosition(const char* name) {
    if (m_ColumnHashes.empty()) HashColumnPositions();
    const unsigned int hash = Hash(name);
    for (std::size_t column = 0; column < m_ColumnHashes.size(); ++column)
        if (m_ColumnHashes[column] == hash) return static_cast<int>(column);
    return -1;
}

// Linux Civ6 VA 0x395d85c
bool Query::GetBool(const char* column) { return Query::GetBool(Query::ColumnPosition(column)); }

// Linux Civ6 VA 0x395d870
bool Query::GetBool(int column) {
    const ColumnTypes type = Query::ColumnType(column);
    bool value = false;
    switch (type) {
    case ColumnTypes::COLTYPE_TEXT: {
        const char first = *reinterpret_cast<const char*>(sqlite3_column_text(m_pStatement, column));
        if (first == '0' || first == 'f' || first == 'F') value = false;
        else value = first == '1' || first == 't' || first == 'T';
        break;
    }
    case ColumnTypes::COLTYPE_INT:
    case ColumnTypes::COLTYPE_BOOL:
        value = Query::GetInt(column) != 0;
        break;
    default:
        break;
    }
    return value;
}

// Linux Civ6 VA 0x395d8f0
int Query::GetInt(const char* column) { return Query::GetInt(Query::ColumnPosition(column)); }

// Linux Civ6 VA 0x395d90e
int Query::GetInt(int column) { return m_pStatement ? sqlite3_column_int(m_pStatement, column) : 0; }

// Linux Civ6 VA 0x395d91e
long Query::GetInt64(const char* column) { return Query::GetInt64(Query::ColumnPosition(column)); }

// Linux Civ6 VA 0x395d93c
long Query::GetInt64(int column) { return m_pStatement ? sqlite3_column_int64(m_pStatement, column) : 0; }

// Linux Civ6 VA 0x395d94c
double Query::GetReal(const char* column) { return Query::GetReal(Query::ColumnPosition(column)); }

// Linux Civ6 VA 0x395d96c
double Query::GetReal(int column) { return m_pStatement ? sqlite3_column_double(m_pStatement, column) : 0.0; }

// Linux Civ6 VA 0x395d97e
double Query::GetDouble(const char* column) { return Query::GetDouble(Query::ColumnPosition(column)); }

// Linux Civ6 VA 0x395d99e
double Query::GetDouble(int column) { return m_pStatement ? sqlite3_column_double(m_pStatement, column) : 0.0; }

// Linux Civ6 VA 0x395d9b0
float Query::GetFloat(const char* column) { return Query::GetFloat(Query::ColumnPosition(column)); }

// Linux Civ6 VA 0x395d9d4
float Query::GetFloat(int column) { return m_pStatement ? static_cast<float>(sqlite3_column_double(m_pStatement, column)) : 0.0f; }

// Linux Civ6 VA 0x395d9ee
bool Query::HasColumn(const char* name) { return Query::ColumnPosition(name) != -1; }

// Linux Civ6 VA 0x395d9fc
void Query::HashColumnPositions() {
    m_ColumnHashes.reserve(Query::ColumnCount());
    m_ColumnHashes.clear();
    for (int column = 0; column < Query::ColumnCount(); ++column) m_ColumnHashes.emplace_back(Hash(Query::ColumnName(column)));
}

// Linux Civ6 VA 0x395daa0
sqlite3_stmt* Query::Sqlite3Stmt() { return m_pStatement; }

} // namespace Database
