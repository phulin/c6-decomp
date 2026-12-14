#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Cache::Lua {

class ICityPower : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power> {
public:
    // XP2 declaration 0x277c9a0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x277cbc0
    static int32_t lGetFreePowerSources(lua_State * L);
    // XP2 declaration 0x277d650
    static int32_t lGetTemporaryPowerSources(lua_State * L);
    // XP2 declaration 0x277d930
    static int32_t lGetRequiredPowerSources(lua_State * L);
    // XP2 declaration 0x277dc60
    static int32_t lGetGeneratedPowerSources(lua_State * L);
    // XP2 declaration 0x277df40
    static int32_t lGetPlotsProvidingPower(lua_State * L);
    // XP2 declaration 0x277e480
    static int32_t lGetPlotsCoveredByRegionalPower(lua_State * L);
public:
    // Linux XP2 RVA 0x277e6b0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x277e820
    static int32_t lGetFreePower(lua_State * L);
    // XP2 declaration 0x277e830
    static int32_t lGetTemporaryPower(lua_State * L);
    // XP2 declaration 0x277e840
    static int32_t lGetRequiredPower(lua_State * L);
    // XP2 declaration 0x277e850
    static int32_t lGetMissingPower(lua_State * L);
    // XP2 declaration 0x277e860
    static int32_t lIsFullyPowered(lua_State * L);
    // XP2 declaration 0x277e870
    static int32_t lIsFullyPoweredByActiveProject(lua_State * L);
public:
    // Linux XP2 RVA 0x277edc0
    static const char* GetTypeName() { return "CacheCityPower"; }
};

} // namespace GameCore::Cache::Lua
