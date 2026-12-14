#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerCities : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities> {
public:
    // Linux XP2 RVA 0x279e980
    static const char* GetTypeName() { return "CachePlayerCities"; }
    // XP2 declaration 0x279ec40
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x279ecb0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x279ecc0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x279ee50
    static int32_t lMembersAux(lua_State * L);
    // XP2 declaration 0x279eee0
    static int32_t lMembers(lua_State * L);
    // XP2 declaration 0x279ef10
    static int32_t lGetCount(lua_State * L);
    // XP2 declaration 0x279ef50
    static int32_t lFindID(lua_State * L);
    // XP2 declaration 0x279efa0
    static int32_t lGetCapitalCity(lua_State * L);
    // XP2 declaration 0x279efd0
    static int32_t lGetNextCapturedCity(lua_State * L);
    // XP2 declaration 0x279f000
    static int32_t lGetFirstRangedAttackCity(lua_State * L);
    // XP2 declaration 0x279f030
    static int32_t lFindClosest(lua_State * L);
    // XP2 declaration 0x279f0d0
    static int32_t lIsCityWithinRange(lua_State * L);
public:
    // XP2 declaration 0x279f170
    IPlayerCities();
};

} // namespace GameCore::Cache::Lua
