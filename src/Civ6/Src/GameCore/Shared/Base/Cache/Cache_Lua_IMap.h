#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IMap : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance> {
public:
    // XP2 declaration 0x2797930
    static void Register(lua_State * L);
    // XP2 declaration 0x27997a0
    static const char * GetInstanceName();
    // XP2 declaration 0x27979a0
    static GameCore::Cache::Map::Instance * GetInstance(lua_State *, int);
    // XP2 declaration 0x27979b0
    virtual void RegisterMembers(lua_State * L);
protected:
    static int32 lFindWater(lua_State *);
    static int32 lFindSecondContinent(lua_State *);
    // XP2 declaration 0x2797c70
    static int32 lGetPlotCount(lua_State * L);
    // XP2 declaration 0x2797ca0
    static int32 lGetResourceCount(lua_State * L);
    // XP2 declaration 0x2797ce0
    static int32 lGetLandResourceCount(lua_State * L);
    // XP2 declaration 0x2797d20
    static int32 lGetFeatureCount(lua_State * L);
    // XP2 declaration 0x2797d60
    static int32 lGetPlot(lua_State * L);
    // XP2 declaration 0x2797df0
    static int32 lGetPlotByIndex(lua_State * L);
    // XP2 declaration 0x2797e40
    static int32 lGetPlotXY(lua_State * L);
    // XP2 declaration 0x2797f10
    static int32 lGetPlotIndex(lua_State * L);
    // XP2 declaration 0x2797f50
    static int32 lGetPlotLocation(lua_State * L);
    // XP2 declaration 0x2797c20
    static int32 lGetGridSize(lua_State * L);
    // XP2 declaration 0x2798dc0
    static int32 lGetLandPlotCount(lua_State * L);
    // XP2 declaration 0x2797fb0
    static int32 lGetMapSize(lua_State * L);
    // XP2 declaration 0x2797fe0
    static int32 lIsPlot(lua_State * L);
    // XP2 declaration 0x2798060
    static int32 lIsWrapX(lua_State * L);
    // XP2 declaration 0x2798090
    static int32 lIsWrapY(lua_State * L);
    // XP2 declaration 0x27980c0
    static int32 lGetMaxPlotDistance(lua_State * L);
    // XP2 declaration 0x27980f0
    static int32 lGetPlotDistance(lua_State * L);
    // XP2 declaration 0x2798170
    static int32 lGetPlotXYWithRangeCheck(lua_State * L);
    // XP2 declaration 0x2798400
    static int32 lGetCityPlots(lua_State * L);
    // XP2 declaration 0x2798230
    static int32 lGetAdjacentPlot(lua_State * L);
    // XP2 declaration 0x27982a0
    static int32 lGetAdjacentPlots(lua_State * L);
    // XP2 declaration 0x2798340
    static int32 lGetNeighborPlots(lua_State * L);
    // XP2 declaration 0x2798430
    static int32 lGetContinentsInUse(lua_State * L);
    // XP2 declaration 0x2798500
    static int32 lGetContinentPlots(lua_State * L);
    // XP2 declaration 0x27985b0
    static int32 lGetContinentPlotsWaterAvailability(lua_State * L);
    // XP2 declaration 0x2798820
    static int32 lGetContinentPlotsAppeal(lua_State * L);
    // XP2 declaration 0x2798a80
    static int32 lGetVisibleContinentPlots(lua_State * L);
    // XP2 declaration 0x2798bc0
    static int32 lGetUnitsAt(lua_State * L);
};

inline const char * IMap::GetInstanceName() { return "Map"; }
}
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2798dc0
inline int32 IMap::lGetLandPlotCount(lua_State * L) {
    return BasicLuaMethod<int>(L, &GameCore::Cache::Map::Instance::GetLandPlotCount);
}

} // namespace GameCore::Cache::Lua
