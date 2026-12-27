#pragma once

#include "Libraries.hpp"

namespace GameEffects {

struct ModifierFlags {
    bool Permanent : 1;
    bool RunOnce : 1;
    bool NewOnly : 1;
    bool Repeatable : 1;
    // XP2 declaration 0x233b150
    ModifierFlags();
    ~ModifierFlags() = default;
};

} // namespace GameEffects
