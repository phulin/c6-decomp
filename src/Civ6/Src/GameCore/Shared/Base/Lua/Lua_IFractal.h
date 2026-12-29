#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Fractal { class Instance; }
struct lua_State;

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IFractal {
public:
    // XP2 declaration 0x2cb1cd0
    static void Register(lua_State * L);
protected:
    // XP2 declaration 0x2cb1ce0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cb1da0
    static int32 lCreate(lua_State * L);
    // XP2 declaration 0x2cb1ea0
    static int32 lCreateRifts(lua_State * L);
    // XP2 declaration 0x2cb1f90
    static int32 lBuildRidges(lua_State * L);
    // XP2 declaration 0x2cb22e0
    static int32 lDestroy(lua_State * L);
    // XP2 declaration 0x2cb2240
    static int32 lGetHeight(lua_State * L);
    // XP2 declaration 0x2cb2130
    static GameCore::Fractal::Instance * CreateFractal(lua_State * L);
};

} // namespace GameCore::Lua
