#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IMap : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance> {
public:
    // XP2 declaration 0x2797930
    static void Register(lua_State * L);
    // XP2 declaration 0x27979a0
    static GameCore::Cache::Map::Instance * GetInstance(lua_State *, int);
    // XP2 declaration 0x27979b0
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2797c20
    static int32_t lGetGridSize(lua_State * L);
    // XP2 declaration 0x2797c70
    static int32_t lGetPlotCount(lua_State * L);
    // XP2 declaration 0x2797ca0
    static int32_t lGetResourceCount(lua_State * L);
    // XP2 declaration 0x2797ce0
    static int32_t lGetLandResourceCount(lua_State * L);
    // XP2 declaration 0x2797d20
    static int32_t lGetFeatureCount(lua_State * L);
    // XP2 declaration 0x2797d60
    static int32_t lGetPlot(lua_State * L);
    // XP2 declaration 0x2797df0
    static int32_t lGetPlotByIndex(lua_State * L);
    // XP2 declaration 0x2797e40
    static int32_t lGetPlotXY(lua_State * L);
    // XP2 declaration 0x2797f10
    static int32_t lGetPlotIndex(lua_State * L);
    // XP2 declaration 0x2797f50
    static int32_t lGetPlotLocation(lua_State * L);
    // XP2 declaration 0x2797fb0
    static int32_t lGetMapSize(lua_State * L);
    // XP2 declaration 0x2797fe0
    static int32_t lIsPlot(lua_State * L);
    // XP2 declaration 0x2798060
    static int32_t lIsWrapX(lua_State * L);
    // XP2 declaration 0x2798090
    static int32_t lIsWrapY(lua_State * L);
    // XP2 declaration 0x27980c0
    static int32_t lGetMaxPlotDistance(lua_State * L);
    // XP2 declaration 0x27980f0
    static int32_t lGetPlotDistance(lua_State * L);
    // XP2 declaration 0x2798170
    static int32_t lGetPlotXYWithRangeCheck(lua_State * L);
    // XP2 declaration 0x2798230
    static int32_t lGetAdjacentPlot(lua_State * L);
    // XP2 declaration 0x27982a0
    static int32_t lGetAdjacentPlots(lua_State * L);
    // XP2 declaration 0x2798340
    static int32_t lGetNeighborPlots(lua_State * L);
    // XP2 declaration 0x2798400
    static int32_t lGetCityPlots(lua_State * L);
    // XP2 declaration 0x2798430
    static int32_t lGetContinentsInUse(lua_State * L);
    // XP2 declaration 0x2798500
    static int32_t lGetContinentPlots(lua_State * L);
    // XP2 declaration 0x27985b0
    static int32_t lGetContinentPlotsWaterAvailability(lua_State * L);
    // XP2 declaration 0x2798820
    static int32_t lGetContinentPlotsAppeal(lua_State * L);
    // XP2 declaration 0x2798a80
    static int32_t lGetVisibleContinentPlots(lua_State * L);
    // XP2 declaration 0x2798bc0
    static int32_t lGetUnitsAt(lua_State * L);
public:
    // XP2 declaration 0x2798d60
    IMap();
protected:
    // XP2 declaration 0x2798dc0
    static int32_t lGetLandPlotCount(lua_State * L);
public:
    // Linux XP2 RVA 0x27997a0
    static const char* GetInstanceName() { return "Map"; }
};

} // namespace GameCore::Cache::Lua
