#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IDefinitions {
public:
    // XP2 declaration 0x27803b0
    static void Register(lua_State * L);
protected:
    // XP2 declaration 0x27803c0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2780460
    static int32 lGetTypeHash(lua_State * L);
    // XP2 declaration 0x27804f0
    static int32 lGetTypeName(lua_State * L);
};

} // namespace GameCore::Cache::Lua
