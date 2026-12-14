#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Serializer {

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

} // namespace xp2::GameCore::Serializer
