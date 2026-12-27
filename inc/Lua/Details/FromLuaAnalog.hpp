#pragma once

#include "Libraries.hpp"

#include "lua_Number.hpp"

namespace Lua::Details {

template<class T>
struct FromLuaAnalog {
    // XP2 declaration 0x2ce89f0
    static T Convert(const lua_Number fArg);
    // XP2 declaration 0x27a19b0
    // XP2 declaration 0x2ce8ac0
    template<class MethodT0>
    static MethodT0& Convert(MethodT0& arg);
};

} // namespace Lua::Details
