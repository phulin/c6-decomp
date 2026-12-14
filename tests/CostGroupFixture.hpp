#pragma once

#include "Database/Sqlite.hpp"

#include <memory>
#include <stdexcept>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_close(sqlite3*);
}

namespace Simulation::Test {

template<class Row>
void ResolveCostGroup(Row& row, const char* group) {
    sqlite3* handle = nullptr;
    const auto result = sqlite3_open(":memory:", &handle);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(handle, sqlite3_close);
    if (result) throw std::runtime_error("cost group database");
    Database::SQLiteConnection connection(db.get());
    std::unique_ptr<Database::IDatabaseQuery1> query(connection.Query(
        "SELECT 'COST_PROGRESSION_GROUP', ?2 WHERE ?1 IS NOT NULL", -1));
    if (!query || !query->Bind(2, group, true)) throw std::runtime_error("cost group query");
    row.ResolveProperties(query.get());
}

} // namespace Simulation::Test
