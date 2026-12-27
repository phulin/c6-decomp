#include "GameCore/Cache/Lua/IMap.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IMap.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27979a0
Map::Instance* IMap::GetInstance(lua_State*, int) {
    return const_cast<Map::Instance*>(&Context::GetMap());
}

// Linux XP2 RVA 0x27979b0
void IMap::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetGridSize, "GetGridSize");
    RegisterMethod(L, lGetPlotCount, "GetPlotCount");
    RegisterMethod(L, lGetResourceCount, "GetResourceCount");
    RegisterMethod(L, lGetLandResourceCount, "GetLandResourceCount");
    RegisterMethod(L, lGetFeatureCount, "GetFeatureCount");
    RegisterMethod(L, lGetPlot, "GetPlot");
    RegisterMethod(L, lGetPlotByIndex, "GetPlotByIndex");
    RegisterMethod(L, lGetPlotXY, "GetPlotXY");
    RegisterMethod(L, lGetPlotIndex, "GetPlotIndex");
    RegisterMethod(L, lGetPlotLocation, "GetPlotLocation");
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
    RegisterMethod(L, lGetNeighborPlots, "GetNeighborPlots");
    RegisterMethod(L, lGetCityPlots, "GetCityPlots");
    RegisterMethod(L, lGetContinentsInUse, "GetContinentsInUse");
    RegisterMethod(L, lGetContinentPlots, "GetContinentPlots");
    RegisterMethod(L, lGetContinentPlotsWaterAvailability, "GetContinentPlotsWaterAvailability");
    RegisterMethod(L, lGetContinentPlotsAppeal, "GetContinentPlotsAppeal");
    RegisterMethod(L, lGetVisibleContinentPlots, "GetVisibleContinentPlots");
    RegisterMethod(L, lGetUnitsAt, "GetUnitsAt");
}

// Linux XP2 RVA 0x2797930
void IMap::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMap.cpp",
            35, 51, 0) IMap());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua
