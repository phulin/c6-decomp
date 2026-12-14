#pragma once

#include "GameCore/Lua/api.hpp"
#include "xp2/types.hpp"

namespace GameCore::Lua {

class IFractal {
public:
    // XP2 declaration 0x2cb1cd0
    static void Register(lua_State * L);
protected:
    // XP2 declaration 0x2cb1ce0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cb1da0
    static int32_t lCreate(lua_State * L);
    // XP2 declaration 0x2cb1ea0
    static int32_t lCreateRifts(lua_State * L);
    // XP2 declaration 0x2cb1f90
    static int32_t lBuildRidges(lua_State * L);
    // XP2 declaration 0x2cb2130
    static GameCore::Fractal::Instance * CreateFractal(lua_State * L);
    // XP2 declaration 0x2cb2240
    static int32_t lGetHeight(lua_State * L);
    // XP2 declaration 0x2cb22e0
    static int32_t lDestroy(lua_State * L);
};

} // namespace GameCore::Lua
