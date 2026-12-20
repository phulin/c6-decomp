#include "GameCore/Lua/IMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Map/Instance.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc3290
void IMap::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lFindWater, "FindWater");
    RegisterMethod(L, lFindSecondContinent, "FindSecondContinent");
    RegisterMethod(L, lGetGridSize, "GetGridSize");
    RegisterMethod(L, lGetPlotCount, "GetPlotCount");
    RegisterMethod(L, lGetResourceCount, "GetResourceCount");
    RegisterMethod(L, lGetLandResourceCount, "GetLandResourceCount");
    RegisterMethod(L, lGetFeatureCount, "GetFeatureCount");
    RegisterMethod(L, lGetPlot, "GetPlot");
    RegisterMethod(L, lGetPlotByIndex, "GetPlotByIndex");
    RegisterMethod(L, lGetPlotXY, "GetPlotXY");
    RegisterMethod(L, lGetPlotLocation, "GetPlotLocation");
    RegisterMethod(L, lGetPlotIndex, "GetPlotIndex");
    RegisterMethod(L, lGetLandPlotCount, "GetLandPlotCount");
    RegisterMethod(L, lGetMapSize, "GetMapSize");
    RegisterMethod(L, lIsPlot, "IsPlot");
    RegisterMethod(L, lIsWrapX, "IsWrapX");
    RegisterMethod(L, lIsWrapY, "IsWrapY");
    RegisterMethod(L, lGetMaxPlotDistance, "GetMaxPlotDistance");
    RegisterMethod(L, lGetPlotDistance, "GetPlotDistance");
    RegisterMethod(L, lGetPlotXYWithRangeCheck, "GetPlotXYWithRangeCheck");
    RegisterMethod(L, lGetAdjacentPlot, "GetAdjacentPlot");
    RegisterMethod(L, lGetAdjacentPlots, "GetAdjacentPlots");
    RegisterMethod(L, lGetRingPlots, "GetRingPlots");
    RegisterMethod(L, lGetNeighborPlots, "GetNeighborPlots");
    RegisterMethod(L, lGetContinentsInUse, "GetContinentsInUse");
    RegisterMethod(L, lGetContinentPlots, "GetContinentPlots");
    RegisterMethod(L, lGetContinentCoastalPlots, "GetContinentCoastalPlots");
    RegisterMethod(L, lGetContinentPlotsWaterAvailability, "GetContinentPlotsWaterAvailability");
    RegisterMethod(L, lGetContinentPlotsAppeal, "GetContinentPlotsAppeal");
    RegisterMethod(L, lGetUnitsAt, "GetUnitsAt");
}

// Linux XP2 RVA 0x2ce9060
const char * IMap::GetInstanceName() { return "Map"; }

} // namespace GameCore::Lua
