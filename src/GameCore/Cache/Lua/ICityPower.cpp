#include "GameCore/Cache/Lua/ICityPower.hpp"
#include "GameCore/Cache/City/Power.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Cache/Lua/ICityPower.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277e6b0
void ICityPower::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x277edc0
const char * ICityPower::GetTypeName() { return "CacheCityPower"; }

// Linux XP2 RVA 0x277c9a0
void ICityPower::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetFreePower, 0, "lGetFreePower", 0);
    lua_setfield(L, t, "GetFreePower");
    hks_pushnamedcclosure(L, lGetFreePowerSources, 0, "lGetFreePowerSources", 0);
    lua_setfield(L, t, "GetFreePowerSources");
    hks_pushnamedcclosure(L, lGetTemporaryPower, 0, "lGetTemporaryPower", 0);
    lua_setfield(L, t, "GetTemporaryPower");
    hks_pushnamedcclosure(L, lGetTemporaryPowerSources, 0, "lGetTemporaryPowerSources", 0);
    lua_setfield(L, t, "GetTemporaryPowerSources");
    hks_pushnamedcclosure(L, lGetRequiredPower, 0, "lGetRequiredPower", 0);
    lua_setfield(L, t, "GetRequiredPower");
    hks_pushnamedcclosure(L, lGetRequiredPowerSources, 0, "lGetRequiredPowerSources", 0);
    lua_setfield(L, t, "GetRequiredPowerSources");
    hks_pushnamedcclosure(L, lGetMissingPower, 0, "lGetMissingPower", 0);
    lua_setfield(L, t, "GetMissingPower");
    hks_pushnamedcclosure(L, lGetGeneratedPowerSources, 0, "lGetGeneratedPowerSources", 0);
    lua_setfield(L, t, "GetGeneratedPowerSources");
    hks_pushnamedcclosure(L, lIsFullyPowered, 0, "lIsFullyPowered", 0);
    lua_setfield(L, t, "IsFullyPowered");
    hks_pushnamedcclosure(L, lIsFullyPoweredByActiveProject, 0, "lIsFullyPoweredByActiveProject", 0);
    lua_setfield(L, t, "IsFullyPoweredByActiveProject");
    hks_pushnamedcclosure(L, lGetPlotsProvidingPower, 0, "lGetPlotsProvidingPower", 0);
    lua_setfield(L, t, "GetPlotsProvidingPower");
    hks_pushnamedcclosure(L, lGetPlotsCoveredByRegionalPower, 0, "lGetPlotsCoveredByRegionalPower", 0);
    lua_setfield(L, t, "GetPlotsCoveredByRegionalPower");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277e820
int32 ICityPower::lGetFreePower(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::GetFreePower);
}

// Linux XP2 RVA 0x277e850
int32 ICityPower::lGetMissingPower(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::GetMissingPower);
}

// Linux XP2 RVA 0x277e840
int32 ICityPower::lGetRequiredPower(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::GetRequiredPower);
}

// Linux XP2 RVA 0x277e830
int32 ICityPower::lGetTemporaryPower(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::GetTemporaryPower);
}

// Linux XP2 RVA 0x277e860
int32 ICityPower::lIsFullyPowered(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::IsFullyPowered);
}

// Linux XP2 RVA 0x277e870
int32 ICityPower::lIsFullyPoweredByActiveProject(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::City::Power::IsFullyPoweredByActiveProject);
}

} // namespace GameCore::Cache::Lua
