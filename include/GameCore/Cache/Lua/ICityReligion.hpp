#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class ICityReligion : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion> {
public:
    // Linux XP2 RVA 0x2773e90
    static const char* GetTypeName() { return "CacheCityReligion"; }
    // XP2 declaration 0x277ef60
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x277efd0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x277efe0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x277f180
    static int32_t lGetCity(lua_State * L);
    // XP2 declaration 0x277f1b0
    static int32_t lGetReligionsInCity(lua_State * L);
    // XP2 declaration 0x277f300
    static int32_t lGetReligiousPressureSources(lua_State * L);
public:
    // XP2 declaration 0x277f4a0
    ICityReligion();
protected:
    // XP2 declaration 0x277f4c0
    static int32_t lGetMajorityReligion(lua_State * L);
    // XP2 declaration 0x277f4d0
    static int32_t lGetActivePantheon(lua_State * L);
    // XP2 declaration 0x277f4e0
    static int32_t lGetPressureFromCity(lua_State * L);
    // XP2 declaration 0x277f4f0
    static int32_t lGetTotalPressureOnCity(lua_State * L);
    // XP2 declaration 0x277f500
    static int32_t lGetNextReligion(lua_State * L);
    // XP2 declaration 0x277f510
    static int32_t lGetTurnsToNextReligion(lua_State * L);
};

} // namespace GameCore::Cache::Lua
