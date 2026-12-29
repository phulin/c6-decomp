#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Database/include/Database_Prototypes.h"

namespace Database {

class IDatabaseLogger {
public:
    // XP2 declaration 0x2d32a40
    // XP2 declaration 0x2d32a50
    virtual ~IDatabaseLogger() = default;
    virtual void Log(const char *, ::Database::LogTypes) = 0;
    IDatabaseLogger() = default;
};

} // namespace Database

namespace Database { class IDatabaseFunctionContext1; }

namespace Database {

class IDatabaseScalerFunction {
public:
    // XP2 declaration 0x2d322c0
    // XP2 declaration 0x2d322f0
    virtual ~IDatabaseScalerFunction();
    virtual void Execute(::Database::IDatabaseFunctionContext1 *) = 0;
};

} // namespace Database

namespace Database {

// Linux XP2 RVA 0x2d322c0
// Linux XP2 RVA 0x2d322f0
inline IDatabaseScalerFunction::~IDatabaseScalerFunction() = default;

} // namespace Database
