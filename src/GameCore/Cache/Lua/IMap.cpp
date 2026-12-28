#include "auto/GameCore/City/Placement.inl"
#include "GameCore/Map/Plot/ContinentAccess.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "auto/GameCore/Cache/Map/Player/Visibility/Instance.inl"
#include "auto/GameCore/Map/Plot/Instance.inl"
#include "auto/GameCore/Cache/Map/Plot/Instance.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Placement.hpp"
#include "GameCore/City/Functions.hpp"
#include "auto/GameCore/Cache/Lua/IMap.inl"
#include "GameCore/Map/UnitContainer.inl"
#include "GameCore/Cache/Lua/IMapPlotUnitList.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/IMapCityPlots.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "auto/GameCore/Map/IInstance.inl"
#include "GameCore/Map/PlotDistance.inl"
#include "GameCore/Cache/Lua/Utility/Functions.hpp"
#include "auto/GameCore/Cache/Map/Instance.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Map/IInstanceIsPlot.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Cache/Lua/IMap.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IMap.cpp.h"

namespace GameCore::Cache::Lua {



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

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2797c20
int32 IMap::lGetGridSize(lua_State * L) {
    auto& map = GameCore::Cache::Context::GetMap();
    const auto gridWidth = map.GetGridWidth();
    const auto gridHeight = map.GetGridHeight();
    lua_pushinteger(L, gridWidth);
    lua_pushinteger(L, gridHeight);
    return 2;
}

// Linux XP2 RVA 0x27980c0
int32 IMap::lGetMaxPlotDistance(lua_State * L) {
    lua_pushinteger(L, GameCore::Cache::Context::GetMap().GetMaxPlotDistance());
    return 1;
}

// Linux XP2 RVA 0x2797c70
int32 IMap::lGetPlotCount(lua_State * L) {
    lua_pushinteger(L, GameCore::Cache::Context::GetMap().GetPlotCount());
    return 1;
}

// Linux XP2 RVA 0x2798060
int32 IMap::lIsWrapX(lua_State * L) {
    lua_pushboolean(L, GameCore::Cache::Context::GetMap().IsWrapX());
    return 1;
}

// Linux XP2 RVA 0x2798090
int32 IMap::lIsWrapY(lua_State * L) {
    lua_pushboolean(L, GameCore::Cache::Context::GetMap().IsWrapY());
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2797d20
int32 IMap::lGetFeatureCount(lua_State * L) {
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 1);
    auto& map = GameCore::Cache::Context::GetMap();
    lua_pushinteger(L, map.GetFeatureCount(static_cast<GameCore::FeatureTypes>(numberOrHash)));
    return 1;
}

// Linux XP2 RVA 0x2797ce0
int32 IMap::lGetLandResourceCount(lua_State * L) {
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 1);
    auto& map = GameCore::Cache::Context::GetMap();
    lua_pushinteger(L, map.GetLandResourceCount(static_cast<GameCore::ResourceTypes>(numberOrHash)));
    return 1;
}

// Linux XP2 RVA 0x2797fb0
int32 IMap::lGetMapSize(lua_State * L) {
    lua_pushinteger(L, static_cast<int>(GameCore::Cache::Context::GetMap().GetMapSize()));
    return 1;
}

// Linux XP2 RVA 0x2797f10
int32 IMap::lGetPlotIndex(lua_State * L) {
    int intValue;
    if (GameCore::Cache::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        lua_pushinteger(L, intValue);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2797ca0
int32 IMap::lGetResourceCount(lua_State * L) {
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 1);
    auto& map = GameCore::Cache::Context::GetMap();
    lua_pushinteger(L, map.GetResourceCount(static_cast<GameCore::ResourceTypes>(numberOrHash)));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27980f0
int32 IMap::lGetPlotDistance(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    const auto value2 = lua_tointeger(L, 2);
    const auto value3 = lua_tointeger(L, 3);
    const auto value4 = lua_tointeger(L, 4);
    auto& map = GameCore::Cache::Context::GetMap();
    lua_pushinteger(L, map.GetPlotDistance(value, value2, value3, value4));
    return 1;
}

// Linux XP2 RVA 0x2797f50
int32 IMap::lGetPlotLocation(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr)) {
        lua_pushinteger(L, plotCoord.x);
        lua_pushinteger(L, plotCoord.y);
        return 2;
    }
    return 0;
}

// Linux XP2 RVA 0x2797fe0
int32 IMap::lIsPlot(lua_State * L) {
    lua_pushboolean(L, (lua_gettop(L) == 1 ? GameCore::Cache::Context::GetMap().IsPlot(lua_tointeger(L, 1)) : GameCore::Cache::Context::GetMap().IsPlot(lua_tointeger(L, 1), lua_tointeger(L, 2))));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2798400
int32 IMap::lGetCityPlots(lua_State * L) {
    GameCore::Cache::Lua::IMapCityPlots::Push(L, const_cast<GameCore::Cache::Map::CityPlots *>(&GameCore::Cache::Context::GetMap().GetCityPlots()));
    return 1;
}

// Linux XP2 RVA 0x2798bc0
int32 IMap::lGetUnitsAt(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr)) {
        auto* instance = GetInstance(L, 1);
        if (instance->IsPlot(plotCoord)) {
            auto& units = instance->GetUnits();
            GameCore::Cache::Lua::IMapPlotUnitList::Push(L, const_cast<GameCore::Map::ComponentIDFixedVector *>(&units.GetUnits(plotCoord)));
            return 1;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua
