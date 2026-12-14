#pragma once

#include "Database/interfaces.hpp"

struct sqlite3;

namespace Database {

// The caller retains the connection. Each successful Query owns its statement.
class SQLiteConnection final : public IDatabaseConnection1 {
    sqlite3* db;

public:
    explicit SQLiteConnection(sqlite3* database) : db(database) {}
    void Destroy() override;
    IDatabaseQuery1* Query(const char* sql, int length) override;
};

} // namespace Database
