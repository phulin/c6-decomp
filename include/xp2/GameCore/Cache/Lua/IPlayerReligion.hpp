#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerReligion : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion">> {
public:
    // XP2 declaration 0x279e950
    static const char * GetTypeName();
    // XP2 declaration 0x27a66c0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6730
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6740
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27a6960
    // DWARF: static int32 lGetHolyCityID(lua_State * L);
    static int32_t lGetHolyCityID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a69a0
    // DWARF: static int32 lCanAfford(lua_State * L);
    static int32_t lCanAfford(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a6a30
    IPlayerReligion();
protected:
    // XP2 declaration 0x27a6a50
    // DWARF: static int32 lGetFaithYield(lua_State * L);
    static int32_t lGetFaithYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6a60
    // DWARF: static int32 lGetFaithYieldToolTip(lua_State * L);
    static int32_t lGetFaithYieldToolTip(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6a70
    // DWARF: static int32 lGetFaithBalance(lua_State * L);
    static int32_t lGetFaithBalance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6a80
    // DWARF: static int32 lGetReligionTypeCreated(lua_State * L);
    static int32_t lGetReligionTypeCreated(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6a90
    // DWARF: static int32 lGetPantheon(lua_State * L);
    static int32_t lGetPantheon(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6aa0
    // DWARF: static int32 lCanCreatePantheon(lua_State * L);
    static int32_t lCanCreatePantheon(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6ab0
    // DWARF: static int32 lHasReligiousFoundingUnit(lua_State * L);
    static int32_t lHasReligiousFoundingUnit(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6ac0
    // DWARF: static int32 lHasLaunchedInquisition(lua_State * L);
    static int32_t lHasLaunchedInquisition(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6ad0
    // DWARF: static int32 lGetReligionInMajorityOfCities(lua_State * L);
    static int32_t lGetReligionInMajorityOfCities(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a6ae0
    // DWARF: static int32 lGetNumBeliefsEarned(lua_State * L);
    static int32_t lGetNumBeliefsEarned(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
