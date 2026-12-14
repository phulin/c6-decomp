#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IMap : public GameCore::Lua::StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance">> {
public:
    // XP2 declaration 0x2797930
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27979a0
    // DWARF: static GameCore::Cache::Map::Instance * GetInstance(lua_State *, int);
    static GameCore::Cache::Map::Instance * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x27979b0
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2797c20
    // DWARF: static int32 lGetGridSize(lua_State * L);
    static int32_t lGetGridSize(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797c70
    // DWARF: static int32 lGetPlotCount(lua_State * L);
    static int32_t lGetPlotCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797ca0
    // DWARF: static int32 lGetResourceCount(lua_State * L);
    static int32_t lGetResourceCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797ce0
    // DWARF: static int32 lGetLandResourceCount(lua_State * L);
    static int32_t lGetLandResourceCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797d20
    // DWARF: static int32 lGetFeatureCount(lua_State * L);
    static int32_t lGetFeatureCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797d60
    // DWARF: static int32 lGetPlot(lua_State * L);
    static int32_t lGetPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797df0
    // DWARF: static int32 lGetPlotByIndex(lua_State * L);
    static int32_t lGetPlotByIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797e40
    // DWARF: static int32 lGetPlotXY(lua_State * L);
    static int32_t lGetPlotXY(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797f10
    // DWARF: static int32 lGetPlotIndex(lua_State * L);
    static int32_t lGetPlotIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797f50
    // DWARF: static int32 lGetPlotLocation(lua_State * L);
    static int32_t lGetPlotLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797fb0
    // DWARF: static int32 lGetMapSize(lua_State * L);
    static int32_t lGetMapSize(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797fe0
    // DWARF: static int32 lIsPlot(lua_State * L);
    static int32_t lIsPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2798060
    // DWARF: static int32 lIsWrapX(lua_State * L);
    static int32_t lIsWrapX(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2798090
    // DWARF: static int32 lIsWrapY(lua_State * L);
    static int32_t lIsWrapY(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27980c0
    // DWARF: static int32 lGetMaxPlotDistance(lua_State * L);
    static int32_t lGetMaxPlotDistance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27980f0
    // DWARF: static int32 lGetPlotDistance(lua_State * L);
    static int32_t lGetPlotDistance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2798170
    // DWARF: static int32 lGetPlotXYWithRangeCheck(lua_State * L);
    static int32_t lGetPlotXYWithRangeCheck(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2798230
    // DWARF: static int32 lGetAdjacentPlot(lua_State * L);
    static int32_t lGetAdjacentPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27982a0
    // DWARF: static int32 lGetAdjacentPlots(lua_State * L);
    static int32_t lGetAdjacentPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2798340
    // DWARF: static int32 lGetNeighborPlots(lua_State * L);
    static int32_t lGetNeighborPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2798400
    // DWARF: static int32 lGetCityPlots(lua_State * L);
    static int32_t lGetCityPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2798430
    // DWARF: static int32 lGetContinentsInUse(lua_State * L);
    static int32_t lGetContinentsInUse(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2798500
    // DWARF: static int32 lGetContinentPlots(lua_State * L);
    static int32_t lGetContinentPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27985b0
    // DWARF: static int32 lGetContinentPlotsWaterAvailability(lua_State * L);
    static int32_t lGetContinentPlotsWaterAvailability(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2798820
    // DWARF: static int32 lGetContinentPlotsAppeal(lua_State * L);
    static int32_t lGetContinentPlotsAppeal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2798a80
    // DWARF: static int32 lGetVisibleContinentPlots(lua_State * L);
    static int32_t lGetVisibleContinentPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2798bc0
    // DWARF: static int32 lGetUnitsAt(lua_State * L);
    static int32_t lGetUnitsAt(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2798d60
    IMap();
protected:
    // XP2 declaration 0x2798dc0
    // DWARF: static int32 lGetLandPlotCount(lua_State * L);
    static int32_t lGetLandPlotCount(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27997a0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Cache::Lua
