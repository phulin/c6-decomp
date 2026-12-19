#include "Database/Sqlite.hpp"

#include <memory>

extern "C" {
struct sqlite3_stmt;
int sqlite3_prepare_v2(sqlite3*, const char*, int, sqlite3_stmt**, const char**);
int sqlite3_bind_int(sqlite3_stmt*, int, int);
int sqlite3_bind_text(sqlite3_stmt*, int, const char*, int, void (*)(void*));
int sqlite3_step(sqlite3_stmt*);
const unsigned char* sqlite3_column_text(sqlite3_stmt*, int);
int sqlite3_column_int(sqlite3_stmt*, int);
int sqlite3_column_type(sqlite3_stmt*, int);
const char* sqlite3_column_decltype(sqlite3_stmt*, int);
int sqlite3_stricmp(const char*, const char*);
double sqlite3_column_double(sqlite3_stmt*, int);
int sqlite3_reset(sqlite3_stmt*);
int sqlite3_clear_bindings(sqlite3_stmt*);
int sqlite3_finalize(sqlite3_stmt*);
}

namespace Database {

// Civ6 VA 0x53b3440 is the Database::Query vtable address point. Only the definition loader's slots.
class SQLiteQuery final : public IDatabaseQuery1 {
    sqlite3_stmt* stmt;

public:
    explicit SQLiteQuery(sqlite3_stmt* statement) : stmt(statement) {}
    void Destroy() override {
        sqlite3_finalize(stmt);
        std::destroy_at(this);
        ::operator delete(this);
    }
    bool Step() override { return sqlite3_step(stmt) == 100; }
    bool Reset() override {
        return sqlite3_reset(stmt) == 0 && sqlite3_clear_bindings(stmt) == 0;
    }
    bool Bind(int index, const char* value, bool copy) override {
        auto destroy = copy ? reinterpret_cast<void (*)(void*)>(-1) : nullptr;
        return sqlite3_bind_text(stmt, index, value, -1, destroy) == 0;
    }
    bool Bind(int index, int value) override { return sqlite3_bind_int(stmt, index, value) == 0; }
    // Linux Civ6 VA 0x395d778
    int ColumnType(int column) override {
        const int type = sqlite3_column_type(stmt, column);
        if (type == 1) {
            const auto* declared = sqlite3_column_decltype(stmt, column);
            if (declared && sqlite3_stricmp(declared, "boolean") == 0) return 6;
        }
        return type;
    }
    const char* GetText(int column) override {
        return reinterpret_cast<const char*>(sqlite3_column_text(stmt, column));
    }
    // Linux Civ6 VA 0x395d870
    bool GetBool(int column) override {
        switch (ColumnType(column)) {
        case 1: case 6: return GetInt(column) != 0;
        case 3: {
            const char c = *GetText(column);
            return c == '1' || c == 'T' || c == 't';
        }
        default: return false;
        }
    }
    int GetInt(int column) override { return sqlite3_column_int(stmt, column); }
    float GetFloat(int column) override { return static_cast<float>(sqlite3_column_double(stmt, column)); }
};

void SQLiteConnection::Destroy() {
    std::destroy_at(this);
    ::operator delete(this);
}

IDatabaseQuery1* SQLiteConnection::Query(const char* sql, int length) {
    sqlite3_stmt* statement{};
    if (sqlite3_prepare_v2(db, sql, length, &statement, nullptr) || !statement) return nullptr;
    std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)> guard(statement, sqlite3_finalize);
    return new SQLiteQuery(guard.release());
}

SQLiteConnection::SQLiteConnection(sqlite3* database) : db(database) {}

} // namespace Database
