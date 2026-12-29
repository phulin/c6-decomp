#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseFunctionContext1; }

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

namespace GameCore::Serializer {

class DatabaseHashFunction : public ::Database::IDatabaseScalerFunction {
public:
    // XP2 declaration 0x2d32220
    DatabaseHashFunction();
    // XP2 declaration 0x2d32240
    virtual void Execute(::Database::IDatabaseFunctionContext1 * context);
};

} // namespace GameCore::Serializer
