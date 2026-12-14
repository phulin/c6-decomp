#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Serializer {

// Native base: public Database::IDatabaseScalerFunction
class DatabaseHashFunction {
public:
    // XP2 declaration 0x2d32220
    DatabaseHashFunction();
    // XP2 declaration 0x2d32240
    virtual void Execute(Database::IDatabaseFunctionContext1 * context);
    // XP2 declaration 0x2d322d0
    virtual ~DatabaseHashFunction();
};

} // namespace GameCore::Serializer
