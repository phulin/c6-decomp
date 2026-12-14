#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Lua {

class IDefinitions {
public:
    // XP2 declaration 0x27803b0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x27803c0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2780460
    // DWARF: static int32 lGetTypeHash(lua_State * L);
    static int32_t lGetTypeHash(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27804f0
    // DWARF: static int32 lGetTypeName(lua_State * L);
    static int32_t lGetTypeName(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
