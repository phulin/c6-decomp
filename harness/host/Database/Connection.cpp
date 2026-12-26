#include <cstring>
#include <sstream>

#include <sqlite3.h>

#include "Database/Database.hpp"

namespace Database {
namespace {
constexpr GUID UnknownId = {0x6329246f, 0x1199, 0x440f, {0xbd, 0x8c, 0x35, 0x28, 0xcc, 0x03, 0xbb, 0x7d}};
constexpr GUID ConnectionId = {0x23fc7afd, 0xa1db, 0x4820, {0xaa, 0xd8, 0xa8, 0x4a, 0x6e, 0x0f, 0xba, 0x50}};
inline GUID GetUnknownId() { return UnknownId; }
inline GUID GetConnectionId() { return ConnectionId; }
} // namespace

// Linux Civ6 VA 0x395b1a4
Connection::Connection(sqlite3* database, IDatabaseLogger* logger)
    : m_iReferences(1), m_pDatabase(database), m_pLogger(logger) {
    if (!logger) m_pLogger.reset(new DefaultLogger);
    sqlite3_busy_handler(m_pDatabase, [](void* self, int attempts) -> int {
        char message[128] = {};
        sqlite3_snprintf(sizeof(message), message, "Database is busy. (%i) attempt(s).", attempts);
        static_cast<Connection*>(self)->Connection::LogWarning(message);
        return attempts < 30;
    }, this);
}

// Linux Civ6 VA 0x395b2a6
Connection::~Connection() {
    if (m_pDatabase) Connection::Close();
}

// Linux Civ6 VA 0x395b30e
void Connection::Close() {
    if (m_pDatabase && Report(sqlite3_close_v2(m_pDatabase))) m_pDatabase = nullptr;
}

// Linux Civ6 VA 0x395b338
void* Connection::QueryInterface(GUID id) {
    if (id == GetUnknownId() || id == GetConnectionId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

// Linux Civ6 VA 0x395b38e
int Connection::IncrementReference() { return ++m_iReferences; }

// Linux Civ6 VA 0x395b398
int Connection::DecrementReference() {
    int references = m_iReferences;
    if (references == 1) {
        delete this;
        return 0;
    }
    m_iReferences = --references;
    return references;
}

// Linux Civ6 VA 0x395b3d4
void Connection::operator delete(void* data) { sqlite3_free(data); }

// Linux Civ6 VA 0x395b3e4
int Connection::GetReferenceCount() { return m_iReferences; }

// Linux Civ6 VA 0x395b3e8
void Connection::Destroy() { DecrementReference(); }

// Linux Civ6 VA 0x395b3ee
void* Connection::operator new(std::size_t bytes) { return sqlite3_malloc(bytes); }

// Linux Civ6 VA 0x395b3f4
bool Connection::Report(int result) const {
    if (result == SQLITE_OK) return true;
    Connection::LogError(Connection::ErrorMessage());
    return false;
}

// Linux Civ6 VA 0x395b42e
IDatabaseQuery1* Connection::Query(const char* sql, int length) {
    if (sqlite3_stmt* statement = AcquireStatement(sql, length)) return new Database::Query(*this, statement);
    return nullptr;
}

// Linux Civ6 VA 0x395b480
sqlite3_stmt* Connection::AcquireStatement(const char* sql, int length) const {
    sqlite3_stmt* statement = nullptr;
    if (Report(sqlite3_prepare_v2(m_pDatabase, sql, length, &statement, nullptr)) && statement) return statement;
    ReleaseStatement(statement);
    char message[512];
    sqlite3_snprintf(sizeof(message), message, "In Query - %s", sql);
    Connection::LogMessage(message);
    return nullptr;
}

// Linux Civ6 VA 0x395b510
bool Connection::Execute(const char* sql, int length) const {
    sqlite3_stmt* statement = nullptr;
    if (!Report(sqlite3_prepare_v2(m_pDatabase, sql, length, &statement, nullptr)) || !statement) return false;
    int result;
    do {
        result = sqlite3_step(statement);
    } while (result == SQLITE_ROW || result == SQLITE_OK);
    Report(sqlite3_finalize(statement));
    if (result == SQLITE_DONE) return true;
    Connection::LogError(Connection::ErrorMessage());
    return false;
}

// Linux Civ6 VA 0x395b5b6
void Connection::LogError(const char* message) const {
    if (m_pLogger) m_pLogger->Log(message, TYPE_ERROR);
}

// Linux Civ6 VA 0x395b5ce
const char* Connection::ErrorMessage() const { return m_pDatabase ? sqlite3_errmsg(m_pDatabase) : nullptr; }

// Linux Civ6 VA 0x395b5de
bool Connection::ExecuteMultiple(const char* sql, int length) const {
    if (length < 0) length = strlen(sql);
    sqlite3_stmt* statement = nullptr;
    const char* tail = sql;
    int result = sqlite3_prepare_v2(m_pDatabase, sql, length, &statement, &tail);
    while (statement) {
        const int rest = length - static_cast<int>(tail - sql);
        int step;
        do {
            step = sqlite3_step(statement);
        } while (step == SQLITE_ROW || step == SQLITE_OK);
        Report(sqlite3_finalize(statement));
        if (step != SQLITE_DONE) {
            Connection::LogError(Connection::ErrorMessage());
            return false;
        }
        length = rest;
        sql = tail;
        result = sqlite3_prepare_v2(m_pDatabase, sql, length, &statement, &tail);
    }
    if (result != SQLITE_OK && result != SQLITE_DONE) {
        Connection::LogError(Connection::ErrorMessage());
        return false;
    }
    return result == SQLITE_DONE || result == SQLITE_OK;
}

// Linux Civ6 VA 0x395b6ec
int Connection::TotalChanges() const { return m_pDatabase ? sqlite3_total_changes(m_pDatabase) : 0; }

// Linux Civ6 VA 0x395b6fc
long Connection::LastInsertRowId() const { return m_pDatabase ? sqlite3_last_insert_rowid(m_pDatabase) : 0; }

// Linux Civ6 VA 0x395b70c
void Connection::Analyze() const {
    if (m_pDatabase) Report(sqlite3_exec(m_pDatabase, "ANALYZE", nullptr, nullptr, nullptr));
}

// Linux Civ6 VA 0x395b738
void Connection::Vacuum() const {
    if (m_pDatabase) Report(sqlite3_exec(m_pDatabase, "VACUUM", nullptr, nullptr, nullptr));
}

// Linux Civ6 VA 0x395b764
void Connection::SetLogger(IDatabaseLogger* logger) {
    m_pLogger.reset();
    m_pLogger.reset(logger);
}

// Linux Civ6 VA 0x395b7aa
void Connection::LogMessage(const char* message) const {
    if (m_pLogger) m_pLogger->Log(message, TYPE_MESSAGE);
}

// Linux Civ6 VA 0x395b7c0
void Connection::LogWarning(const char* message) const {
    if (m_pLogger) m_pLogger->Log(message, TYPE_WARNING);
}

// Linux Civ6 VA 0x395c9ca
int Connection::QueryCount() const {
    int count = 0;
    sqlite3_stmt* statement = sqlite3_next_stmt(m_pDatabase, nullptr);
    while (statement) {
        ++count;
        statement = sqlite3_next_stmt(m_pDatabase, statement);
    }
    return count;
}

// Linux Civ6 VA 0x395ca02
const char* Connection::QuerySQL(int query) const {
    sqlite3_stmt* statement = sqlite3_next_stmt(m_pDatabase, nullptr);
    while (statement) {
        if (query-- == 0) return sqlite3_sql(statement);
        statement = sqlite3_next_stmt(m_pDatabase, statement);
    }
    return nullptr;
}

// Linux Civ6 VA 0x395ca4c
bool Connection::SetBusyTimeout(int milliseconds) { return Report(sqlite3_busy_timeout(m_pDatabase, milliseconds)); }

// Linux Civ6 VA 0x395ca64
bool Connection::BeginTransaction() { return Connection::Execute("BEGIN", -1); }

// Linux Civ6 VA 0x395ca76
bool Connection::BeginImmediateTransaction() { return Connection::Execute("BEGIN IMMEDIATE TRANSACTION", -1); }

// Linux Civ6 VA 0x395ca88
bool Connection::BeginExclusiveTransaction() { return Connection::Execute("BEGIN EXCLUSIVE TRANSACTION", -1); }

// Linux Civ6 VA 0x395ca9a
bool Connection::Commit() { return Connection::Execute("COMMIT", -1); }

// Linux Civ6 VA 0x395caac
bool Connection::Rollback() { return Connection::Execute("ROLLBACK", -1); }

// Linux Civ6 VA 0x395cabe
bool Connection::SavePoint(const char* name) {
    char* sql = sqlite3_mprintf("SAVEPOINT %s", name);
    const bool result = Connection::Execute(sql, -1);
    sqlite3_free(sql);
    return result;
}

// Linux Civ6 VA 0x395caf8
bool Connection::ReleaseSavePoint(const char* name) {
    char* sql = sqlite3_mprintf("RELEASE %s", name);
    const bool result = Connection::Execute(sql, -1);
    sqlite3_free(sql);
    return result;
}

// Linux Civ6 VA 0x395cb32
bool Connection::RollbackTo(const char* name) {
    char* sql = sqlite3_mprintf("ROLLBACK TO %s", name);
    const bool result = Connection::Execute(sql, -1);
    sqlite3_free(sql);
    return result;
}

// Linux Civ6 VA 0x395cb6c
bool Connection::BackupTo(IDatabaseConnection1* target) const { return Connection::BackupTo(target, "main", "main"); }

// Linux Civ6 VA 0x395cb7c
bool Connection::BackupTo(IDatabaseConnection1* target, const char* targetName, const char* sourceName) const {
    sqlite3* database = static_cast<Connection*>(target)->Sqlite3();
    if (sqlite3_backup* backup = sqlite3_backup_init(database, targetName, m_pDatabase, sourceName)) {
        sqlite3_backup_step(backup, -1);
        sqlite3_backup_finish(backup);
    }
    const int result = sqlite3_errcode(database);
    if (result != SQLITE_OK) Connection::LogError("Failed to Backup Database.");
    return result == SQLITE_OK;
}

// Linux Civ6 VA 0x395cc06
bool Connection::RestoreFrom(IDatabaseConnection1* source) { return Connection::RestoreFrom(source, "main", "main"); }

// Linux Civ6 VA 0x395cc16
bool Connection::RestoreFrom(IDatabaseConnection1* source, const char* sourceName, const char* targetName) {
    sqlite3* database = static_cast<Connection*>(source)->Sqlite3();
    if (sqlite3_backup* backup = sqlite3_backup_init(m_pDatabase, targetName, database, sourceName)) {
        sqlite3_backup_step(backup, -1);
        sqlite3_backup_finish(backup);
    }
    const int result = sqlite3_errcode(m_pDatabase);
    if (result != SQLITE_OK) Connection::LogError("Failed to Restore Database.");
    return result == SQLITE_OK;
}

// Linux Civ6 VA 0x395cc92
int Connection::ErrorCode() const { return m_pDatabase ? sqlite3_errcode(m_pDatabase) : -1; }

// Linux Civ6 VA 0x395cca6
int Connection::SqliteVersionCode() const { return sqlite3_libversion_number(); }

// Linux Civ6 VA 0x395ccac
const char* Connection::SqliteVersionString() const { return sqlite3_libversion(); }

// Linux Civ6 VA 0x395ccb2
sqlite3* Connection::Sqlite3() { return m_pDatabase; }

// Linux Civ6 VA 0x395ccb8
sqlite3* Connection::GetSQLite() { return m_pDatabase; }

// Linux Civ6 VA 0x395ccbe
void Connection::ReleaseStatement(sqlite3_stmt* statement) const {
    if (sqlite3_finalize(statement) != SQLITE_OK) Connection::LogError(Connection::ErrorMessage());
}

static void CallScalerFunction(sqlite3_context* context, int arguments, sqlite3_value** values) {
    if (auto* function = static_cast<IDatabaseScalerFunction*>(sqlite3_user_data(context))) {
        FunctionContext call(context, arguments, values);
        function->Execute(&call);
    }
}

static void DeleteScalerFunction(void* data) { delete static_cast<IDatabaseScalerFunction*>(data); }

// Linux Civ6 VA 0x395b7d8
void Connection::RegisterFunction(const char* name, int arguments, bool deterministic,
                                  IDatabaseScalerFunction* function) {
    const int flags = deterministic ? SQLITE_UTF8 | SQLITE_DETERMINISTIC : SQLITE_UTF8;
    sqlite3_create_function_v2(m_pDatabase, name, arguments, flags, function, CallScalerFunction, nullptr,
                                      nullptr, DeleteScalerFunction);
}

static void StepAggregateFunction(sqlite3_context* context, int arguments, sqlite3_value** values) {
    if (auto* function = static_cast<IDatabaseAggregateFunction*>(sqlite3_user_data(context))) {
        FunctionContext call(context, arguments, values);
        function->Step(&call);
    }
}

static void FinalizeAggregateFunction(sqlite3_context* context) {
    if (auto* function = static_cast<IDatabaseAggregateFunction*>(sqlite3_user_data(context))) {
        FunctionContext call(context, 0, nullptr);
        function->Finalize(&call);
    }
}

static void DeleteAggregateFunction(void* data) { delete static_cast<IDatabaseAggregateFunction*>(data); }

// Linux Civ6 VA 0x395b886
void Connection::RegisterFunction(const char* name, int arguments, bool deterministic,
                                  IDatabaseAggregateFunction* function) {
    const int flags = deterministic ? SQLITE_UTF8 | SQLITE_DETERMINISTIC : SQLITE_UTF8;
    sqlite3_create_function_v2(m_pDatabase, name, arguments, flags, function, nullptr, StepAggregateFunction,
                                      FinalizeAggregateFunction, DeleteAggregateFunction);
}

// Linux Civ6 VA 0x395b9ce
void Connection::LogMemoryStats() {
    int unused;
    int mallocCurrent, mallocMax, pageCurrent, pageMax, scratchCurrent, scratchMax, lookAsideCurrent, lookAsideMax;
    int pageOverflow, pageOverflowMax, scratchOverflow, scratchOverflowMax;
    int mallocLargest, pageLargest, scratchLargest;
    sqlite3_status(SQLITE_STATUS_MEMORY_USED, &mallocCurrent, &mallocMax, 0);
    sqlite3_status(SQLITE_STATUS_PAGECACHE_USED, &pageCurrent, &pageMax, 0);
    sqlite3_status(SQLITE_STATUS_SCRATCH_USED, &scratchCurrent, &scratchMax, 0);
    sqlite3_status(SQLITE_STATUS_MALLOC_SIZE, &unused, &mallocLargest, 0);
    sqlite3_status(SQLITE_STATUS_PAGECACHE_SIZE, &unused, &pageLargest, 0);
    sqlite3_status(SQLITE_STATUS_SCRATCH_SIZE, &unused, &scratchLargest, 0);
    sqlite3_status(SQLITE_STATUS_PAGECACHE_OVERFLOW, &pageOverflow, &pageOverflowMax, 0);
    sqlite3_status(SQLITE_STATUS_SCRATCH_OVERFLOW, &scratchOverflow, &scratchOverflowMax, 0);
    sqlite3_db_status(m_pDatabase, SQLITE_DBSTATUS_LOOKASIDE_USED, &lookAsideCurrent, &lookAsideMax, 0);
    int statements = -1;
    sqlite3_stmt* statement = nullptr;
    do {
        statement = sqlite3_next_stmt(m_pDatabase, statement);
        ++statements;
    } while (statement);

    std::stringstream text;
    text << std::endl;
    text << "-- SQLite Memory Statistics --" << std::endl;
    text << "Memory Usage:" << std::endl;
    text << "\t\t[Cur]\t\t[Max]" << std::endl;
    text << "Malloc:\t\t" << mallocCurrent << "\t\t" << mallocMax << std::endl;
    text << "PageCache:\t" << pageCurrent << "\t\t" << pageMax << std::endl;
    text << "LookAside:\t" << lookAsideCurrent << "\t\t" << lookAsideMax << std::endl;
    text << "Scratch:\t" << scratchCurrent << "\t\t" << scratchMax << std::endl;
    text << std::endl;
    text << "Static Buffer Overflows:" << std::endl;
    text << "\t\t[TooLarge]\t[NoSpace]" << std::endl;
    text << "PageCache:\t" << pageOverflow << "\t\t" << pageOverflowMax << std::endl;
    text << "Scratch:\t" << scratchOverflow << "\t\t" << scratchOverflowMax << std::endl;
    text << std::endl;
    text << "Largest Allocations:" << std::endl;
    text << "Malloc:\t\t" << mallocLargest << std::endl;
    text << "PageCache:\t" << pageLargest << std::endl;
    text << "Scratch:\t" << scratchLargest << std::endl;
    text << std::endl;
    text << "Prepared Statements:" << std::endl;
    text << "Current:\t\t" << statements << std::endl;
    text << "------------------------------";
    if (m_pLogger) m_pLogger->Log(text.str().c_str(), TYPE_MESSAGE);
}

// Linux Civ6 VA 0x395b99e
int Connection::UnRegisterFunction(const char* name) {
    return sqlite3_create_function_v2(m_pDatabase, name, 0, SQLITE_UTF8, nullptr, nullptr, nullptr, nullptr, nullptr);
}

// Linux Civ6 VA 0x395c6f6
bool Connection::ValidateFKConstraints() const {
    if (m_pLogger) m_pLogger->Log("Validating Foreign Key Constraints...", TYPE_MESSAGE);
    sqlite3_stmt* tables;
    sqlite3_stmt* keys;
    sqlite3_stmt* missing;
    char list[512];
    char message[1024];
    char check[512];
    if (sqlite3_prepare_v2(m_pDatabase, "select name from sqlite_master where type = 'table'", -1, &tables, nullptr) != SQLITE_OK) return false;
    bool valid = true;
    bool aborted = false;
    while (sqlite3_step(tables) == SQLITE_ROW) {
        const auto table = reinterpret_cast<const char*>(sqlite3_column_text(tables, 0));
        sqlite3_snprintf(sizeof(list), list, "pragma foreign_key_list(%s);", table);
        if (sqlite3_prepare_v2(m_pDatabase, list, -1, &keys, nullptr) != SQLITE_OK) {
            sqlite3_finalize(tables);
            valid = false;
            aborted = true;
            break;
        }
        while (sqlite3_step(keys) == SQLITE_ROW) {
            const auto target = reinterpret_cast<const char*>(sqlite3_column_text(keys, 2));
            const auto column = reinterpret_cast<const char*>(sqlite3_column_text(keys, 3));
            const auto targetColumn = reinterpret_cast<const char*>(sqlite3_column_text(keys, 4));
            sqlite3_snprintf(sizeof(check), check, "select \"%s\" from %s where %s not null and %s not in (select \"%s\" from %s);", column,
                             table, column, column, targetColumn, target);
            if (sqlite3_prepare_v2(m_pDatabase, check, -1, &missing, nullptr) != SQLITE_OK) {
                sqlite3_snprintf(512, message, "Failure to check references for foreign key %s(%s).", table, column);
                if (m_pLogger) m_pLogger->Log(message, TYPE_ERROR);
                const char* error = sqlite3_errmsg(m_pDatabase);
                if (m_pLogger) m_pLogger->Log(error, TYPE_ERROR);
                sqlite3_finalize(tables);
                sqlite3_finalize(keys);
                valid = false;
                aborted = true;
                break;
            }
            while (sqlite3_step(missing) == SQLITE_ROW) {
                const auto value = reinterpret_cast<const char*>(sqlite3_column_text(missing, 0));
                sqlite3_snprintf(sizeof(message), message, "Invalid Reference on %s.%s - \"%s\" does not exist in %s", table, column, value,
                                 target);
                if (m_pLogger) m_pLogger->Log(message, TYPE_ERROR);
                valid = false;
            }
            sqlite3_finalize(missing);
        }
        if (aborted) break;
        sqlite3_finalize(keys);
    }
    if (!aborted) sqlite3_finalize(tables);
    const char* const text = valid ? "Passed Validation." : "Failed Validation.";
    if (m_pLogger) m_pLogger->Log(text, TYPE_MESSAGE);
    return valid;
}

} // namespace Database
