#pragma once

#include "GameCore/Lua/api.hpp"
#include "xp2/types.hpp"

namespace GameCore::Cache::Lua {

class IDefinitions {
public:
    // XP2 declaration 0x27803b0
    static void Register(lua_State * L);
protected:
    // XP2 declaration 0x27803c0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2780460
    static int32_t lGetTypeHash(lua_State * L);
    // XP2 declaration 0x27804f0
    static int32_t lGetTypeName(lua_State * L);
};

} // namespace GameCore::Cache::Lua
