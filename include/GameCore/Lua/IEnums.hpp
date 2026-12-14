#pragma once

#include "GameCore/Lua/api.hpp"
#include "xp2/types.hpp"

namespace GameCore::Lua {

class IEnums {
public:
    // XP2 declaration 0x2cac3a0
    static void Register(lua_State * L);
protected:
    // XP2 declaration 0x2cac3b0
    static int pRegister(lua_State * L);
public:
    // XP2 declaration 0x2cb14f0
    static void RegisterForUI(lua_State * L);
protected:
    // XP2 declaration 0x2cb1500
    static void EnumStart(lua_State * L, const char * enumType);
    // XP2 declaration 0x2cb1560
    static void pRegisterEnum(lua_State * L, const char * enumName, const int enumVal);
    // XP2 declaration 0x2cb1590
    static void EnumEnd(lua_State * L);
};

} // namespace GameCore::Lua
