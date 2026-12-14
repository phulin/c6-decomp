#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Lua {

class IFractal {
public:
    // XP2 declaration 0x2cb1cd0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cb1ce0
    // DWARF: static int pRegister(lua_State * L);
    static int pRegister(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb1da0
    // DWARF: static int32 lCreate(lua_State * L);
    static int32_t lCreate(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb1ea0
    // DWARF: static int32 lCreateRifts(lua_State * L);
    static int32_t lCreateRifts(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb1f90
    // DWARF: static int32 lBuildRidges(lua_State * L);
    static int32_t lBuildRidges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2130
    // DWARF: static GameCore::Fractal::Instance * CreateFractal(lua_State * L);
    static GameCore::Fractal::Instance * CreateFractal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb2240
    // DWARF: static int32 lGetHeight(lua_State * L);
    static int32_t lGetHeight(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb22e0
    // DWARF: static int32 lDestroy(lua_State * L);
    static int32_t lDestroy(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
