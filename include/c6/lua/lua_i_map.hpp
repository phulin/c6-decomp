#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::IMap
namespace GameCore::Lua {
class IMap : public GameCore::Lua::StaticInstance<GameCore::Lua::IMap, GameCore::Map::Instance> {
public:
    // XP2 declaration 0x2ce9060
    static const char * GetInstanceName();
    // XP2 declaration 0x2cc3280
    static GameCore::Map::Instance * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cc3290
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cc3530
    static int32 lFindWater(lua_State * L);
    // XP2 declaration 0x2cc35a0
    static int32 lFindSecondContinent(lua_State * L);
    // XP2 declaration 0x2cc38c0
    static int32 lGetPlotLocation(lua_State * L);
    // XP2 declaration 0x2cc3920
    static int32 lGetPlotIndex(lua_State * L);
    // XP2 declaration 0x2cc3990
    static int32 lGetMapSize(lua_State * L);
    // XP2 declaration 0x2cc39c0
    static int32 lIsPlot(lua_State * L);
    // XP2 declaration 0x2cc3a10
    static int32 lIsWrapX(lua_State * L);
    // XP2 declaration 0x2cc3a40
    static int32 lIsWrapY(lua_State * L);
    // XP2 declaration 0x2cc3a70
    static int32 lGetMaxPlotDistance(lua_State * L);
    // XP2 declaration 0x2cc3aa0
    static int32 lGetPlotDistance(lua_State * L);
    // XP2 declaration 0x2cc3b80
    static int32 lGetPlotXYWithRangeCheck(lua_State * L);
    // XP2 declaration 0x2cc3cb0
    static int32 lGetAdjacentPlots(lua_State * L);
    // XP2 declaration 0x2cc3d50
    static int32 lGetRingPlots(lua_State * L);
    // XP2 declaration 0x2cc3e10
    static int32 lGetNeighborPlots(lua_State * L);
    // XP2 declaration 0x2cc3ed0
    static int32 lGetContinentsInUse(lua_State * L);
    // XP2 declaration 0x2cc3f60
    static int32 lGetContinentPlots(lua_State * L);
    // XP2 declaration 0x2cc4010
    static int32 lGetContinentCoastalPlots(lua_State * L);
    // XP2 declaration 0x2cc4200
    static int32 lGetContinentPlotsWaterAvailability(lua_State * L);
    // XP2 declaration 0x2cc4430
    static int32 lGetContinentPlotsAppeal(lua_State * L);
    // XP2 declaration 0x2cc4770
    static int32 lGetVisibleContinentPlots(lua_State * L);
    // XP2 declaration 0x2cc4660
    static int32 lGetUnitsAt(lua_State * L);
};
}
#endif // XP2 scaffold
