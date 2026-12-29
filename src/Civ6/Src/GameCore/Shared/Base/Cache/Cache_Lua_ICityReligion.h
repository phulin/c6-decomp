#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Religion; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ICityReligion : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion> {
public:
    // XP2 declaration 0x277ef60
    static void Register(lua_State * L);
    // XP2 declaration 0x277efe0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x277efd0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2773e90
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x277f180
    static int32 lGetCity(lua_State * L);
    // XP2 declaration 0x277f4c0
    static int32 lGetMajorityReligion(lua_State * L);
    // XP2 declaration 0x277f4d0
    static int32 lGetActivePantheon(lua_State * L);
    // XP2 declaration 0x277f1b0
    static int32 lGetReligionsInCity(lua_State * L);
    // XP2 declaration 0x277f300
    static int32 lGetReligiousPressureSources(lua_State * L);
    // XP2 declaration 0x277f4e0
    static int32 lGetPressureFromCity(lua_State * L);
    // XP2 declaration 0x277f4f0
    static int32 lGetTotalPressureOnCity(lua_State * L);
    // XP2 declaration 0x277f500
    static int32 lGetNextReligion(lua_State * L);
    // XP2 declaration 0x277f510
    static int32 lGetTurnsToNextReligion(lua_State * L);
};

} // namespace GameCore::Cache::Lua
