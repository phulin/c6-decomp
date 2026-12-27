#pragma once

#include "Libraries.hpp"

#include "Database/LogTypes.hpp"

namespace Database {

class IDatabaseLogger {
public:
    // XP2 declaration 0x2d32a40
    // XP2 declaration 0x2d32a50
    virtual ~IDatabaseLogger();
    virtual void Log(const char *, ::Database::LogTypes) = 0;
    IDatabaseLogger();
};

} // namespace Database
