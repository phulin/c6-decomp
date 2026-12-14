#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IDistrict : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance> {
public:
    // Linux XP2 RVA 0x277abd0
    static const char* GetTypeName() { return "CacheDistrict"; }
    // XP2 declaration 0x27815a0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2781610
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2781620
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2781a80
    static int32_t lGetLocation(lua_State * L);
    // XP2 declaration 0x2781ac0
    static int32_t lGetCity(lua_State * L);
    // XP2 declaration 0x2781b20
    static int32_t lGetComponentID(lua_State * L);
    // XP2 declaration 0x2781b60
    static int32_t lGetAirUnits(lua_State * L);
    // XP2 declaration 0x2781d10
    static int32_t lGetReligionHealRate(lua_State * L);
public:
    // XP2 declaration 0x2781d50
    IDistrict();
protected:
    // XP2 declaration 0x2781d70
    static int32_t lGetX(lua_State * L);
    // XP2 declaration 0x2781d80
    static int32_t lGetY(lua_State * L);
    // XP2 declaration 0x2781d90
    static int32_t lGetID(lua_State * L);
    // XP2 declaration 0x2781da0
    static int32_t lIsComplete(lua_State * L);
    // XP2 declaration 0x2781db0
    static int32_t lIsPillaged(lua_State * L);
    // XP2 declaration 0x2781dc0
    static int32_t lGetOwner(lua_State * L);
    // XP2 declaration 0x2781dd0
    static int32_t lGetType(lua_State * L);
    // XP2 declaration 0x2781de0
    static int32_t lGetDamage(lua_State * L);
    // XP2 declaration 0x2781df0
    static int32_t lGetMaxDamage(lua_State * L);
    // XP2 declaration 0x2781e00
    static int32_t lGetBaseDefenseStrength(lua_State * L);
    // XP2 declaration 0x2781e10
    static int32_t lGetDefenseStrength(lua_State * L);
    // XP2 declaration 0x2781e20
    static int32_t lGetAttackStrength(lua_State * L);
    // XP2 declaration 0x2781e30
    static int32_t lCanAttack(lua_State * L);
    // XP2 declaration 0x2781e40
    static int32_t lGetYield(lua_State * L);
    // XP2 declaration 0x2781e50
    static int32_t lGetAdjacencyYield(lua_State * L);
    // XP2 declaration 0x2781e60
    static int32_t lGetAirUnitCount(lua_State * L);
    // XP2 declaration 0x2781e70
    static int32_t lGetAirSlots(lua_State * L);
    // XP2 declaration 0x2781e80
    static int32_t lGetExtraRegionalRange(lua_State * L);
    // XP2 declaration 0x2781e90
    static int32_t lGetExtraRegionalEntertainment(lua_State * L);
    // XP2 declaration 0x2781ea0
    static int32_t lIsUnderSiege(lua_State * L);
};

} // namespace GameCore::Cache::Lua
