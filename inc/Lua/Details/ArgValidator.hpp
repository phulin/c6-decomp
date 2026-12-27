#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "lua_Number.hpp"

namespace Lua::Details {

template<class T>
struct ArgValidator {
    // XP2 declaration 0x2ce89e0
    static void Validate(lua_Number & iArg, bool & bValid, lua_State * luaState);
    // XP2 declaration 0x27a19a0
    // XP2 declaration 0x2ce8ab0
    template<class MethodT0>
    static void Validate(MethodT0&, bool &, lua_State *);
};

} // namespace Lua::Details
