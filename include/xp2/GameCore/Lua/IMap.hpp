#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IMap : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IMap, GameCore::Map::Instance">> {
public:
    // XP2 declaration 0x2cc3280
    // DWARF: static GameCore::Map::Instance * GetInstance(lua_State *, int);
    static GameCore::Map::Instance * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2cc3290
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cc3530
    // DWARF: static int32 lFindWater(lua_State * L);
    static int32_t lFindWater(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc35a0
    // DWARF: static int32 lFindSecondContinent(lua_State * L);
    static int32_t lFindSecondContinent(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc38c0
    // DWARF: static int32 lGetPlotLocation(lua_State * L);
    static int32_t lGetPlotLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc3920
    // DWARF: static int32 lGetPlotIndex(lua_State * L);
    static int32_t lGetPlotIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc3990
    // DWARF: static int32 lGetMapSize(lua_State * L);
    static int32_t lGetMapSize(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc39c0
    // DWARF: static int32 lIsPlot(lua_State * L);
    static int32_t lIsPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc3a10
    // DWARF: static int32 lIsWrapX(lua_State * L);
    static int32_t lIsWrapX(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc3a40
    // DWARF: static int32 lIsWrapY(lua_State * L);
    static int32_t lIsWrapY(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc3a70
    // DWARF: static int32 lGetMaxPlotDistance(lua_State * L);
    static int32_t lGetMaxPlotDistance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc3aa0
    // DWARF: static int32 lGetPlotDistance(lua_State * L);
    static int32_t lGetPlotDistance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc3b80
    // DWARF: static int32 lGetPlotXYWithRangeCheck(lua_State * L);
    static int32_t lGetPlotXYWithRangeCheck(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc3cb0
    // DWARF: static int32 lGetAdjacentPlots(lua_State * L);
    static int32_t lGetAdjacentPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc3d50
    // DWARF: static int32 lGetRingPlots(lua_State * L);
    static int32_t lGetRingPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc3e10
    // DWARF: static int32 lGetNeighborPlots(lua_State * L);
    static int32_t lGetNeighborPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc3ed0
    // DWARF: static int32 lGetContinentsInUse(lua_State * L);
    static int32_t lGetContinentsInUse(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc3f60
    // DWARF: static int32 lGetContinentPlots(lua_State * L);
    static int32_t lGetContinentPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc4010
    // DWARF: static int32 lGetContinentCoastalPlots(lua_State * L);
    static int32_t lGetContinentCoastalPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc4200
    // DWARF: static int32 lGetContinentPlotsWaterAvailability(lua_State * L);
    static int32_t lGetContinentPlotsWaterAvailability(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc4430
    // DWARF: static int32 lGetContinentPlotsAppeal(lua_State * L);
    static int32_t lGetContinentPlotsAppeal(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc4660
    // DWARF: static int32 lGetUnitsAt(lua_State * L);
    static int32_t lGetUnitsAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc4770
    // DWARF: static int32 lGetVisibleContinentPlots(lua_State * L);
    static int32_t lGetVisibleContinentPlots(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce9060
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
