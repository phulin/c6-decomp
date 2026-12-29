#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::District { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2781d70
inline int32 IDistrict::lGetX(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetX); }

// Linux XP2 RVA 0x2781d80
inline int32 IDistrict::lGetY(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetY); }

// Linux XP2 RVA 0x2781d90
inline int32 IDistrict::lGetID(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetID); }

// Linux XP2 RVA 0x2781da0
inline int32 IDistrict::lIsComplete(lua_State* L) { return BasicLuaMethod(L, &District::Instance::IsComplete); }

// Linux XP2 RVA 0x2781db0
inline int32 IDistrict::lIsPillaged(lua_State* L) { return BasicLuaMethod(L, &District::Instance::IsPillaged); }

// Linux XP2 RVA 0x2781dc0
inline int32 IDistrict::lGetOwner(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetOwner); }

// Linux XP2 RVA 0x2781dd0
inline int32 IDistrict::lGetType(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetType); }

// Linux XP2 RVA 0x2781de0
inline int32 IDistrict::lGetDamage(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetDamage); }

// Linux XP2 RVA 0x2781df0
inline int32 IDistrict::lGetMaxDamage(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetMaxDamage); }

// Linux XP2 RVA 0x2781e00
inline int32 IDistrict::lGetBaseDefenseStrength(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetBaseDefenseStrength); }

// Linux XP2 RVA 0x2781e10
inline int32 IDistrict::lGetDefenseStrength(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetDefenseStrength); }

// Linux XP2 RVA 0x2781e20
inline int32 IDistrict::lGetAttackStrength(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetAttackStrength); }

// Linux XP2 RVA 0x2781e30
inline int32 IDistrict::lCanAttack(lua_State* L) { return BasicLuaMethod(L, &District::Instance::CanAttack); }

// Linux XP2 RVA 0x2781e40
inline int32 IDistrict::lGetYield(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetYield); }

// Linux XP2 RVA 0x2781e50
inline int32 IDistrict::lGetAdjacencyYield(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetAdjacencyYield); }

// Linux XP2 RVA 0x2781e60
inline int32 IDistrict::lGetAirUnitCount(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetAirUnitCount); }

// Linux XP2 RVA 0x2781e70
inline int32 IDistrict::lGetAirSlots(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetAirSlots); }

// Linux XP2 RVA 0x2781e80
inline int32 IDistrict::lGetExtraRegionalRange(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetExtraRegionalRange); }

// Linux XP2 RVA 0x2781e90
inline int32 IDistrict::lGetExtraRegionalEntertainment(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetExtraRegionalEntertainment); }

// Linux XP2 RVA 0x2781ea0
inline int32 IDistrict::lIsUnderSiege(lua_State* L) { return BasicLuaMethod(L, &District::Instance::IsUnderSiege); }

} // namespace GameCore::Cache::Lua
