#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseFunctionContext1; }

#include "Database/IDatabaseScalerFunction.hpp"

namespace GameCore::Serializer {

class DatabaseHashFunction : public ::Database::IDatabaseScalerFunction {
public:
    // XP2 declaration 0x2d32220
    DatabaseHashFunction() = default;
    // XP2 declaration 0x2d32240
    virtual void Execute(::Database::IDatabaseFunctionContext1 * context);
};

} // namespace GameCore::Serializer
