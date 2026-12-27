#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Player { class Religion; }
struct lua_State;

#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerReligion : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion> {
public:
    // XP2 declaration 0x27a66c0
    static void Register(lua_State * L);
    // XP2 declaration 0x27a6740
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a6730
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e950
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a6a50
    static int32 lGetFaithYield(lua_State * L);
    // XP2 declaration 0x27a6a60
    static int32 lGetFaithYieldToolTip(lua_State * L);
    // XP2 declaration 0x27a6a70
    static int32 lGetFaithBalance(lua_State * L);
    // XP2 declaration 0x27a6a80
    static int32 lGetReligionTypeCreated(lua_State * L);
    // XP2 declaration 0x27a6a90
    static int32 lGetPantheon(lua_State * L);
    // XP2 declaration 0x27a6aa0
    static int32 lCanCreatePantheon(lua_State * L);
    // XP2 declaration 0x27a6ab0
    static int32 lHasReligiousFoundingUnit(lua_State * L);
    // XP2 declaration 0x27a6ac0
    static int32 lHasLaunchedInquisition(lua_State * L);
    // XP2 declaration 0x27a6ad0
    static int32 lGetReligionInMajorityOfCities(lua_State * L);
    // XP2 declaration 0x27a6ae0
    static int32 lGetNumBeliefsEarned(lua_State * L);
    // XP2 declaration 0x27a6960
    static int32 lGetHolyCityID(lua_State * L);
    // XP2 declaration 0x27a69a0
    static int32 lCanAfford(lua_State * L);
};

} // namespace GameCore::Cache::Lua
