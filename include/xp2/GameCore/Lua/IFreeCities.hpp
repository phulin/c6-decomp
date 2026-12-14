#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IFreeCities : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance">> {
public:
    // XP2 declaration 0x2cb2330
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cb2450
    // DWARF: static int32 lGetLocation(lua_State * L);
    static int32_t lGetLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2480
    // DWARF: static int32 lGetPlot(lua_State * L);
    static int32_t lGetPlot(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cb24f0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cb2500
    // DWARF: static int32 lGetIndex(lua_State * L);
    static int32_t lGetIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2510
    // DWARF: static int32 lGetX(lua_State * L);
    static int32_t lGetX(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2520
    // DWARF: static int32 lGetY(lua_State * L);
    static int32_t lGetY(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2530
    // DWARF: static int32 lGetUrbanDefenses(lua_State * L);
    static int32_t lGetUrbanDefenses(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cb2710
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
