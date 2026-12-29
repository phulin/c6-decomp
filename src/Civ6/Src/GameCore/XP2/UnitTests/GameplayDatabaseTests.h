#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseConnection1; }

struct GameplayDatabase_t {
    ::Database::IDatabaseConnection1 * Connection;
    // XP2 declaration 0x290d940
    GameplayDatabase_t(::Database::IDatabaseConnection1 * db);
};

inline GameplayDatabase_t::GameplayDatabase_t(Database::IDatabaseConnection1* db) : Connection(db) {}
