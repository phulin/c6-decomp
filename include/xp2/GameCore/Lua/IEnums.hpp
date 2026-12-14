#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Lua {

class IEnums {
public:
    // XP2 declaration 0x2cac3a0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cac3b0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cb14f0
    // DWARF: static void RegisterForUI(lua_State * L);
    static void RegisterForUI(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cb1500
    // DWARF: static void EnumStart(lua_State * L, const char * enumType);
    static void EnumStart(xp2::Type<"lua_State"> * L, const char * enumType);
    // XP2 declaration 0x2cb1560
    // DWARF: static void pRegisterEnum(lua_State * L, const char * enumName, const int enumVal);
    static void pRegisterEnum(xp2::Type<"lua_State"> * L, const char * enumName, const int enumVal);
    // XP2 declaration 0x2cb1590
    // DWARF: static void EnumEnd(lua_State * L);
    static void EnumEnd(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
