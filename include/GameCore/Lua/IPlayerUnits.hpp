#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IPlayerUnits : public GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerUnits, GameCore::Player::Units> {
public:
    // Linux XP2 RVA 0x2cd6210
    static const char* GetTypeName() { return "PlayerUnits"; }
    // XP2 declaration 0x2cde050
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cde210
    static int32_t lMembersAux(lua_State * L);
    // XP2 declaration 0x2cde2a0
    static int32_t lMembers(lua_State * L);
    // XP2 declaration 0x2cde2d0
    static int32_t lGetCount(lua_State * L);
    // XP2 declaration 0x2cde310
    static int32_t lFindID(lua_State * L);
    // XP2 declaration 0x2cde360
    static int32_t lCreate(lua_State * L);
    // XP2 declaration 0x2cde440
    static int32_t lDestroy(lua_State * L);
public:
    // Linux XP2 RVA 0x2cde490
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2cde4a0
    static int32_t lIsBuildDisabled(lua_State * L);
    // XP2 declaration 0x2cde4b0
    static int32_t lSetBuildDisabled(lua_State * L);
    // XP2 declaration 0x2cde4c0
    static int32_t lRecomputeCost(lua_State * L);
    // XP2 declaration 0x2cde4d0
    static int32_t lRecomputeAllCosts(lua_State * L);
};

} // namespace GameCore::Lua
