#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Units; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IPlayerUnits : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units> {
public:
    // XP2 declaration 0x2cde050
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cde490
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd6210
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cde2a0
    static int32 lMembers(lua_State * L);
    // XP2 declaration 0x2cde210
    static int32 lMembersAux(lua_State * L);
    // XP2 declaration 0x2cde2d0
    static int32 lGetCount(lua_State * L);
    // XP2 declaration 0x2cde310
    static int32 lFindID(lua_State * L);
    // XP2 declaration 0x2cde360
    static int32 lCreate(lua_State * L);
    // XP2 declaration 0x2cde440
    static int32 lDestroy(lua_State * L);
    // XP2 declaration 0x2cde4a0
    static int32 lIsBuildDisabled(lua_State * L);
    // XP2 declaration 0x2cde4b0
    static int32 lSetBuildDisabled(lua_State * L);
    // XP2 declaration 0x2cde4c0
    static int32 lRecomputeCost(lua_State * L);
    // XP2 declaration 0x2cde4d0
    static int32 lRecomputeAllCosts(lua_State * L);
};

} // namespace GameCore::Lua
