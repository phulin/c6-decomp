#pragma once

#include "Libraries.hpp"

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
