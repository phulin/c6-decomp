#pragma once

#include "GameCore/Lua/API.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Lua {

class IEnums {
public:
    static void Register(lua_State * L);
protected:
    static int pRegister(lua_State * L);
public:
    // XP2 declaration 0x2cb14f0
    static void RegisterForUI(lua_State * L);
protected:
    static void EnumStart(lua_State * L, const char * enumType);
    static void pRegisterEnum(lua_State * L, const char * enumName, const int enumVal);
    static void EnumEnd(lua_State * L);
};

} // namespace GameCore::Lua
