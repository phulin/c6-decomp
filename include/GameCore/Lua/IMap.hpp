#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMap : public GameCore::Lua::StaticInstance<GameCore::Lua::IMap, GameCore::Map::Instance> {
public:
    // XP2 declaration 0x2cc3280
    static GameCore::Map::Instance * GetInstance(lua_State *, int);
    static void RegisterMembers(lua_State * L);
protected:
    static int32_t lGetPlotCount(lua_State* L);
    static int32_t lGetResourceCount(lua_State* L);
    static int32_t lGetLandResourceCount(lua_State* L);
    static int32_t lGetFeatureCount(lua_State* L);
    static int32_t lGetPlot(lua_State* L);
    static int32_t lGetPlotByIndex(lua_State* L);
    static int32_t lGetPlotXY(lua_State* L);
    static int32_t lGetGridSize(lua_State* L);
    static int32_t lGetLandPlotCount(lua_State* L);
    static int32_t lGetAdjacentPlot(lua_State* L);
    // XP2 declaration 0x2cc3530
    static int32_t lFindWater(lua_State * L);
    // XP2 declaration 0x2cc35a0
    static int32_t lFindSecondContinent(lua_State * L);
    // XP2 declaration 0x2cc38c0
    static int32_t lGetPlotLocation(lua_State * L);
    // XP2 declaration 0x2cc3920
    static int32_t lGetPlotIndex(lua_State * L);
    // XP2 declaration 0x2cc3990
    static int32_t lGetMapSize(lua_State * L);
    // XP2 declaration 0x2cc39c0
    static int32_t lIsPlot(lua_State * L);
    // XP2 declaration 0x2cc3a10
    static int32_t lIsWrapX(lua_State * L);
    // XP2 declaration 0x2cc3a40
    static int32_t lIsWrapY(lua_State * L);
    // XP2 declaration 0x2cc3a70
    static int32_t lGetMaxPlotDistance(lua_State * L);
    // XP2 declaration 0x2cc3aa0
    static int32_t lGetPlotDistance(lua_State * L);
    // XP2 declaration 0x2cc3b80
    static int32_t lGetPlotXYWithRangeCheck(lua_State * L);
    // XP2 declaration 0x2cc3cb0
    static int32_t lGetAdjacentPlots(lua_State * L);
    // XP2 declaration 0x2cc3d50
    static int32_t lGetRingPlots(lua_State * L);
    // XP2 declaration 0x2cc3e10
    static int32_t lGetNeighborPlots(lua_State * L);
    // XP2 declaration 0x2cc3ed0
    static int32_t lGetContinentsInUse(lua_State * L);
    // XP2 declaration 0x2cc3f60
    static int32_t lGetContinentPlots(lua_State * L);
    // XP2 declaration 0x2cc4010
    static int32_t lGetContinentCoastalPlots(lua_State * L);
    // XP2 declaration 0x2cc4200
    static int32_t lGetContinentPlotsWaterAvailability(lua_State * L);
    // XP2 declaration 0x2cc4430
    static int32_t lGetContinentPlotsAppeal(lua_State * L);
    // XP2 declaration 0x2cc4660
    static int32_t lGetUnitsAt(lua_State * L);
    // XP2 declaration 0x2cc4770
    static int32_t lGetVisibleContinentPlots(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce9060
    static const char* GetInstanceName() { return "Map"; }
};

} // namespace GameCore::Lua
