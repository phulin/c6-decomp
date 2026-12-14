#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class ICityPower : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power">> {
public:
    // XP2 declaration 0x277c9a0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x277cbc0
    // DWARF: static int32 lGetFreePowerSources(lua_State * L);
    static int32_t lGetFreePowerSources(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277d650
    // DWARF: static int32 lGetTemporaryPowerSources(lua_State * L);
    static int32_t lGetTemporaryPowerSources(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277d930
    // DWARF: static int32 lGetRequiredPowerSources(lua_State * L);
    static int32_t lGetRequiredPowerSources(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277dc60
    // DWARF: static int32 lGetGeneratedPowerSources(lua_State * L);
    static int32_t lGetGeneratedPowerSources(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277df40
    // DWARF: static int32 lGetPlotsProvidingPower(lua_State * L);
    static int32_t lGetPlotsProvidingPower(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277e480
    // DWARF: static int32 lGetPlotsCoveredByRegionalPower(lua_State * L);
    static int32_t lGetPlotsCoveredByRegionalPower(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x277e6b0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x277e820
    // DWARF: static int32 lGetFreePower(lua_State * L);
    static int32_t lGetFreePower(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277e830
    // DWARF: static int32 lGetTemporaryPower(lua_State * L);
    static int32_t lGetTemporaryPower(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277e840
    // DWARF: static int32 lGetRequiredPower(lua_State * L);
    static int32_t lGetRequiredPower(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277e850
    // DWARF: static int32 lGetMissingPower(lua_State * L);
    static int32_t lGetMissingPower(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277e860
    // DWARF: static int32 lIsFullyPowered(lua_State * L);
    static int32_t lIsFullyPowered(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277e870
    // DWARF: static int32 lIsFullyPoweredByActiveProject(lua_State * L);
    static int32_t lIsFullyPoweredByActiveProject(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x277edc0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
