#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class ICityReligion : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion">> {
public:
    // XP2 declaration 0x2773e90
    static const char * GetTypeName();
    // XP2 declaration 0x277ef60
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277efd0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277efe0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x277f180
    // DWARF: static int32 lGetCity(lua_State * L);
    static int32_t lGetCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277f1b0
    // DWARF: static int32 lGetReligionsInCity(lua_State * L);
    static int32_t lGetReligionsInCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277f300
    // DWARF: static int32 lGetReligiousPressureSources(lua_State * L);
    static int32_t lGetReligiousPressureSources(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x277f4a0
    ICityReligion();
protected:
    // XP2 declaration 0x277f4c0
    // DWARF: static int32 lGetMajorityReligion(lua_State * L);
    static int32_t lGetMajorityReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277f4d0
    // DWARF: static int32 lGetActivePantheon(lua_State * L);
    static int32_t lGetActivePantheon(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277f4e0
    // DWARF: static int32 lGetPressureFromCity(lua_State * L);
    static int32_t lGetPressureFromCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277f4f0
    // DWARF: static int32 lGetTotalPressureOnCity(lua_State * L);
    static int32_t lGetTotalPressureOnCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277f500
    // DWARF: static int32 lGetNextReligion(lua_State * L);
    static int32_t lGetNextReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277f510
    // DWARF: static int32 lGetTurnsToNextReligion(lua_State * L);
    static int32_t lGetTurnsToNextReligion(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
