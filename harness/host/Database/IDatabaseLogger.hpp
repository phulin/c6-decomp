#pragma once

#include "Database/LogTypes.hpp"

namespace Database {

// XP2 defines these out of line. Civ6's database code sees them inline.
class IDatabaseLogger {
public:
    virtual ~IDatabaseLogger() {}
    virtual void Log(const char* message, LogTypes type) = 0;
};

} // namespace Database
