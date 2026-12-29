#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::District { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IDistrict : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance> {
public:
    // XP2 declaration 0x27815a0
    static void Register(lua_State * L);
    // XP2 declaration 0x2781620
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2781610
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x277abd0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2781d70
    static int32 lGetX(lua_State * L);
    // XP2 declaration 0x2781d80
    static int32 lGetY(lua_State * L);
    // XP2 declaration 0x2781a80
    static int32 lGetLocation(lua_State * L);
    // XP2 declaration 0x2781d90
    static int32 lGetID(lua_State * L);
    // XP2 declaration 0x2781dc0
    static int32 lGetOwner(lua_State * L);
    // XP2 declaration 0x2781da0
    static int32 lIsComplete(lua_State * L);
    // XP2 declaration 0x2781db0
    static int32 lIsPillaged(lua_State * L);
    // XP2 declaration 0x2781ac0
    static int32 lGetCity(lua_State * L);
    // XP2 declaration 0x2781b20
    static int32 lGetComponentID(lua_State * L);
    // XP2 declaration 0x2781dd0
    static int32 lGetType(lua_State * L);
    // XP2 declaration 0x2781de0
    static int32 lGetDamage(lua_State * L);
    // XP2 declaration 0x2781df0
    static int32 lGetMaxDamage(lua_State * L);
    // XP2 declaration 0x2781e00
    static int32 lGetBaseDefenseStrength(lua_State * L);
    // XP2 declaration 0x2781e10
    static int32 lGetDefenseStrength(lua_State * L);
    // XP2 declaration 0x2781e20
    static int32 lGetAttackStrength(lua_State * L);
    // XP2 declaration 0x2781e30
    static int32 lCanAttack(lua_State * L);
    // XP2 declaration 0x2781e40
    static int32 lGetYield(lua_State * L);
    // XP2 declaration 0x2781e50
    static int32 lGetAdjacencyYield(lua_State * L);
    // XP2 declaration 0x2781e60
    static int32 lGetAirUnitCount(lua_State * L);
    // XP2 declaration 0x2781b60
    static int32 lGetAirUnits(lua_State * L);
    // XP2 declaration 0x2781e70
    static int32 lGetAirSlots(lua_State * L);
    // XP2 declaration 0x2781d10
    static int32 lGetReligionHealRate(lua_State * L);
    // XP2 declaration 0x2781e80
    static int32 lGetExtraRegionalRange(lua_State * L);
    // XP2 declaration 0x2781e90
    static int32 lGetExtraRegionalEntertainment(lua_State * L);
    // XP2 declaration 0x2781ea0
    static int32 lIsUnderSiege(lua_State * L);
};

inline const char * IDistrict::GetTypeName() { return "CacheDistrict"; }
}
