#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerReligion : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion> {
public:
    // Linux XP2 RVA 0x279e950
    static const char* GetTypeName() { return "CachePlayerReligion"; }
    // XP2 declaration 0x27a66c0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27a6730
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27a6740
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27a6960
    static int32_t lGetHolyCityID(lua_State * L);
    // XP2 declaration 0x27a69a0
    static int32_t lCanAfford(lua_State * L);
public:
    // XP2 declaration 0x27a6a30
    IPlayerReligion();
protected:
    // XP2 declaration 0x27a6a50
    static int32_t lGetFaithYield(lua_State * L);
    // XP2 declaration 0x27a6a60
    static int32_t lGetFaithYieldToolTip(lua_State * L);
    // XP2 declaration 0x27a6a70
    static int32_t lGetFaithBalance(lua_State * L);
    // XP2 declaration 0x27a6a80
    static int32_t lGetReligionTypeCreated(lua_State * L);
    // XP2 declaration 0x27a6a90
    static int32_t lGetPantheon(lua_State * L);
    // XP2 declaration 0x27a6aa0
    static int32_t lCanCreatePantheon(lua_State * L);
    // XP2 declaration 0x27a6ab0
    static int32_t lHasReligiousFoundingUnit(lua_State * L);
    // XP2 declaration 0x27a6ac0
    static int32_t lHasLaunchedInquisition(lua_State * L);
    // XP2 declaration 0x27a6ad0
    static int32_t lGetReligionInMajorityOfCities(lua_State * L);
    // XP2 declaration 0x27a6ae0
    static int32_t lGetNumBeliefsEarned(lua_State * L);
};

} // namespace GameCore::Cache::Lua
