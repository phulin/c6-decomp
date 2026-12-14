#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IDistrict : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance">> {
public:
    // XP2 declaration 0x277abd0
    static const char * GetTypeName();
    // XP2 declaration 0x27815a0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781610
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781620
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2781a80
    // DWARF: static int32 lGetLocation(lua_State * L);
    static int32_t lGetLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781ac0
    // DWARF: static int32 lGetCity(lua_State * L);
    static int32_t lGetCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781b20
    // DWARF: static int32 lGetComponentID(lua_State * L);
    static int32_t lGetComponentID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781b60
    // DWARF: static int32 lGetAirUnits(lua_State * L);
    static int32_t lGetAirUnits(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781d10
    // DWARF: static int32 lGetReligionHealRate(lua_State * L);
    static int32_t lGetReligionHealRate(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2781d50
    IDistrict();
protected:
    // XP2 declaration 0x2781d70
    // DWARF: static int32 lGetX(lua_State * L);
    static int32_t lGetX(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781d80
    // DWARF: static int32 lGetY(lua_State * L);
    static int32_t lGetY(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781d90
    // DWARF: static int32 lGetID(lua_State * L);
    static int32_t lGetID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781da0
    // DWARF: static int32 lIsComplete(lua_State * L);
    static int32_t lIsComplete(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781db0
    // DWARF: static int32 lIsPillaged(lua_State * L);
    static int32_t lIsPillaged(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781dc0
    // DWARF: static int32 lGetOwner(lua_State * L);
    static int32_t lGetOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781dd0
    // DWARF: static int32 lGetType(lua_State * L);
    static int32_t lGetType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781de0
    // DWARF: static int32 lGetDamage(lua_State * L);
    static int32_t lGetDamage(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781df0
    // DWARF: static int32 lGetMaxDamage(lua_State * L);
    static int32_t lGetMaxDamage(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781e00
    // DWARF: static int32 lGetBaseDefenseStrength(lua_State * L);
    static int32_t lGetBaseDefenseStrength(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781e10
    // DWARF: static int32 lGetDefenseStrength(lua_State * L);
    static int32_t lGetDefenseStrength(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781e20
    // DWARF: static int32 lGetAttackStrength(lua_State * L);
    static int32_t lGetAttackStrength(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781e30
    // DWARF: static int32 lCanAttack(lua_State * L);
    static int32_t lCanAttack(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781e40
    // DWARF: static int32 lGetYield(lua_State * L);
    static int32_t lGetYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781e50
    // DWARF: static int32 lGetAdjacencyYield(lua_State * L);
    static int32_t lGetAdjacencyYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781e60
    // DWARF: static int32 lGetAirUnitCount(lua_State * L);
    static int32_t lGetAirUnitCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781e70
    // DWARF: static int32 lGetAirSlots(lua_State * L);
    static int32_t lGetAirSlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781e80
    // DWARF: static int32 lGetExtraRegionalRange(lua_State * L);
    static int32_t lGetExtraRegionalRange(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781e90
    // DWARF: static int32 lGetExtraRegionalEntertainment(lua_State * L);
    static int32_t lGetExtraRegionalEntertainment(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2781ea0
    // DWARF: static int32 lIsUnderSiege(lua_State * L);
    static int32_t lIsUnderSiege(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
