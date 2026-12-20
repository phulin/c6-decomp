#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Lua/IMapArea.hpp"
#include "GameCore/Lua/IMapFeature.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "Lua/Details/Functions.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc9090
void IMapPlot::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cc90a0
const char * IMapPlot::GetTypeName() { return "Plot"; }

// Linux XP2 RVA 0x2cc9600
int32 IMapPlot::lIsRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsRiver);
}

// Linux XP2 RVA 0x2cc9640
int32 IMapPlot::lIsFreshWater(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsFreshWater);
}

// Linux XP2 RVA 0x2cc96a0
int32 IMapPlot::lIsUnit(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsUnit);
}

// Linux XP2 RVA 0x2cc96f0
int32 IMapPlot::lIsNEOfRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNEOfRiver);
}

// Linux XP2 RVA 0x2cc9700
int32 IMapPlot::lIsWOfRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsWOfRiver);
}

// Linux XP2 RVA 0x2cc9710
int32 IMapPlot::lIsNWOfRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNWOfRiver);
}

// Linux XP2 RVA 0x2cc9770
int32 IMapPlot::lIsNEOfCliff(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNEOfCliff);
}

// Linux XP2 RVA 0x2cc9780
int32 IMapPlot::lIsWOfCliff(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsWOfCliff);
}

// Linux XP2 RVA 0x2cc9790
int32 IMapPlot::lIsNWOfCliff(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNWOfCliff);
}

// Linux XP2 RVA 0x2cc9850
int32 IMapPlot::lIsAdjacentOwned(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsAdjacentOwned);
}

// Linux XP2 RVA 0x2cc6bf0
void IMapPlot::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsNone, 0, "lIsNone", 0);
    lua_setfield(L, t, "IsNone");
    hks_pushnamedcclosure(L, lGetX, 0, "lGetX", 0);
    lua_setfield(L, t, "GetX");
    hks_pushnamedcclosure(L, lGetY, 0, "lGetY", 0);
    lua_setfield(L, t, "GetY");
    hks_pushnamedcclosure(L, lIsAt, 0, "lIsAt", 0);
    lua_setfield(L, t, "IsAt");
    hks_pushnamedcclosure(L, lGetIndex, 0, "lGetIndex", 0);
    lua_setfield(L, t, "GetIndex");
    hks_pushnamedcclosure(L, lGetComponentID, 0, "lGetComponentID", 0);
    lua_setfield(L, t, "GetComponentID");
    hks_pushnamedcclosure(L, lGetArea, 0, "lGetArea", 0);
    lua_setfield(L, t, "GetArea");
    hks_pushnamedcclosure(L, lGetAreaID, 0, "lGetAreaID", 0);
    lua_setfield(L, t, "GetAreaID");
    hks_pushnamedcclosure(L, lGetOwner, 0, "lGetOwner", 0);
    lua_setfield(L, t, "GetOwner");
    hks_pushnamedcclosure(L, lIsOwned, 0, "lIsOwned", 0);
    lua_setfield(L, t, "IsOwned");
    hks_pushnamedcclosure(L, lIsFlatlands, 0, "lIsFlatlands", 0);
    lua_setfield(L, t, "IsFlatlands");
    hks_pushnamedcclosure(L, lIsHills, 0, "lIsHills", 0);
    lua_setfield(L, t, "IsHills");
    hks_pushnamedcclosure(L, lIsOpenGround, 0, "lIsOpenGround", 0);
    lua_setfield(L, t, "IsOpenGround");
    hks_pushnamedcclosure(L, lIsRoughGround, 0, "lIsRoughGround", 0);
    lua_setfield(L, t, "IsRoughGround");
    hks_pushnamedcclosure(L, lIsMountain, 0, "lIsMountain", 0);
    lua_setfield(L, t, "IsMountain");
    hks_pushnamedcclosure(L, lIsCanyon, 0, "lIsCanyon", 0);
    lua_setfield(L, t, "IsCanyon");
    hks_pushnamedcclosure(L, lIsRiver, 0, "lIsRiver", 0);
    lua_setfield(L, t, "IsRiver");
    hks_pushnamedcclosure(L, lIsWater, 0, "lIsWater", 0);
    lua_setfield(L, t, "IsWater");
    hks_pushnamedcclosure(L, lIsShallowWater, 0, "lIsShallowWater", 0);
    lua_setfield(L, t, "IsShallowWater");
    hks_pushnamedcclosure(L, lIsLake, 0, "lIsLake", 0);
    lua_setfield(L, t, "IsLake");
    hks_pushnamedcclosure(L, lIsFreshWater, 0, "lIsFreshWater", 0);
    lua_setfield(L, t, "IsFreshWater");
    hks_pushnamedcclosure(L, lIsImpassable, 0, "lIsImpassable", 0);
    lua_setfield(L, t, "IsImpassable");
    hks_pushnamedcclosure(L, lIsNaturalWonder, 0, "lIsNaturalWonder", 0);
    lua_setfield(L, t, "IsNaturalWonder");
    hks_pushnamedcclosure(L, lIsStartingPlot, 0, "lIsStartingPlot", 0);
    lua_setfield(L, t, "IsStartingPlot");
    hks_pushnamedcclosure(L, lGetWorkerCount, 0, "lGetWorkerCount", 0);
    lua_setfield(L, t, "GetWorkerCount");
    hks_pushnamedcclosure(L, lIsCity, 0, "lIsCity", 0);
    lua_setfield(L, t, "IsCity");
    hks_pushnamedcclosure(L, lIsUnit, 0, "lIsUnit", 0);
    lua_setfield(L, t, "IsUnit");
    hks_pushnamedcclosure(L, lGetUnitCount, 0, "lGetUnitCount", 0);
    lua_setfield(L, t, "GetUnitCount");
    hks_pushnamedcclosure(L, lIsRiverAdjacent, 0, "lIsRiverAdjacent", 0);
    lua_setfield(L, t, "IsRiverAdjacent");
    hks_pushnamedcclosure(L, lIsRiverSide, 0, "lIsRiverSide", 0);
    lua_setfield(L, t, "IsRiverSide");
    hks_pushnamedcclosure(L, lIsRiverConnection, 0, "lIsRiverConnection", 0);
    lua_setfield(L, t, "IsRiverConnection");
    hks_pushnamedcclosure(L, lIsNEOfRiver, 0, "lIsNEOfRiver", 0);
    lua_setfield(L, t, "IsNEOfRiver");
    hks_pushnamedcclosure(L, lIsWOfRiver, 0, "lIsWOfRiver", 0);
    lua_setfield(L, t, "IsWOfRiver");
    hks_pushnamedcclosure(L, lIsNWOfRiver, 0, "lIsNWOfRiver", 0);
    lua_setfield(L, t, "IsNWOfRiver");
    hks_pushnamedcclosure(L, lGetRiverEFlowDirection, 0, "lGetRiverEFlowDirection", 0);
    lua_setfield(L, t, "GetRiverEFlowDirection");
    hks_pushnamedcclosure(L, lGetRiverSEFlowDirection, 0, "lGetRiverSEFlowDirection", 0);
    lua_setfield(L, t, "GetRiverSEFlowDirection");
    hks_pushnamedcclosure(L, lGetRiverSWFlowDirection, 0, "lGetRiverSWFlowDirection", 0);
    lua_setfield(L, t, "GetRiverSWFlowDirection");
    hks_pushnamedcclosure(L, lGetRiverCrossingCount, 0, "lGetRiverCrossingCount", 0);
    lua_setfield(L, t, "GetRiverCrossingCount");
    hks_pushnamedcclosure(L, lIsRiverCrossing, 0, "lIsRiverCrossing", 0);
    lua_setfield(L, t, "IsRiverCrossing");
    hks_pushnamedcclosure(L, lIsRiverCrossingToPlot, 0, "lIsRiverCrossingToPlot", 0);
    lua_setfield(L, t, "IsRiverCrossingToPlot");
    hks_pushnamedcclosure(L, lIsRiverCrossingFlowClockwise, 0, "lIsRiverCrossingFlowClockwise", 0);
    lua_setfield(L, t, "IsRiverCrossingFlowClockwise");
    hks_pushnamedcclosure(L, lIsNEOfCliff, 0, "lIsNEOfCliff", 0);
    lua_setfield(L, t, "IsNEOfCliff");
    hks_pushnamedcclosure(L, lIsWOfCliff, 0, "lIsWOfCliff", 0);
    lua_setfield(L, t, "IsWOfCliff");
    hks_pushnamedcclosure(L, lIsNWOfCliff, 0, "lIsNWOfCliff", 0);
    lua_setfield(L, t, "IsNWOfCliff");
    hks_pushnamedcclosure(L, lIsCoastalLand, 0, "lIsCoastalLand", 0);
    lua_setfield(L, t, "IsCoastalLand");
    hks_pushnamedcclosure(L, lGetResourceType, 0, "lGetResourceType", 0);
    lua_setfield(L, t, "GetResourceType");
    hks_pushnamedcclosure(L, lGetResourceTypeHash, 0, "lGetResourceTypeHash", 0);
    lua_setfield(L, t, "GetResourceTypeHash");
    hks_pushnamedcclosure(L, lGetResourceCount, 0, "lGetResourceCount", 0);
    lua_setfield(L, t, "GetResourceCount");
    hks_pushnamedcclosure(L, lGetRouteType, 0, "lGetRouteType", 0);
    lua_setfield(L, t, "GetRouteType");
    hks_pushnamedcclosure(L, lIsRoute, 0, "lIsRoute", 0);
    lua_setfield(L, t, "IsRoute");
    hks_pushnamedcclosure(L, lIsRoutePillaged, 0, "lIsRoutePillaged", 0);
    lua_setfield(L, t, "IsRoutePillaged");
    hks_pushnamedcclosure(L, lGetFeatureType, 0, "lGetFeatureType", 0);
    lua_setfield(L, t, "GetFeatureType");
    hks_pushnamedcclosure(L, lHasFeatureBeenAdded, 0, "lHasFeatureBeenAdded", 0);
    lua_setfield(L, t, "HasFeatureBeenAdded");
    hks_pushnamedcclosure(L, lGetFeature, 0, "lGetFeature", 0);
    lua_setfield(L, t, "GetFeature");
    hks_pushnamedcclosure(L, lGetTerrainType, 0, "lGetTerrainType", 0);
    lua_setfield(L, t, "GetTerrainType");
    hks_pushnamedcclosure(L, lGetTerrainClassType, 0, "lGetTerrainClassType", 0);
    lua_setfield(L, t, "GetTerrainClassType");
    hks_pushnamedcclosure(L, lGetImprovementType, 0, "lGetImprovementType", 0);
    lua_setfield(L, t, "GetImprovementType");
    hks_pushnamedcclosure(L, lIsImprovementPillaged, 0, "lIsImprovementPillaged", 0);
    lua_setfield(L, t, "IsImprovementPillaged");
    hks_pushnamedcclosure(L, lGetImprovementOwner, 0, "lGetImprovementOwner", 0);
    lua_setfield(L, t, "GetImprovementOwner");
    hks_pushnamedcclosure(L, lGetDistrictType, 0, "lGetDistrictType", 0);
    lua_setfield(L, t, "GetDistrictType");
    hks_pushnamedcclosure(L, lGetDistrictID, 0, "lGetDistrictID", 0);
    lua_setfield(L, t, "GetDistrictID");
    hks_pushnamedcclosure(L, lIsInternalOnlyDistrict, 0, "lIsInternalOnlyDistrict", 0);
    lua_setfield(L, t, "IsInternalOnlyDistrict");
    hks_pushnamedcclosure(L, lGetWonderType, 0, "lGetWonderType", 0);
    lua_setfield(L, t, "GetWonderType");
    hks_pushnamedcclosure(L, lIsWonderComplete, 0, "lIsWonderComplete", 0);
    lua_setfield(L, t, "IsWonderComplete");
    hks_pushnamedcclosure(L, lGetAirUnits, 0, "lGetAirUnits", 0);
    lua_setfield(L, t, "GetAirUnits");
    hks_pushnamedcclosure(L, lIsAdjacentToArea, 0, "lIsAdjacentToArea", 0);
    lua_setfield(L, t, "IsAdjacentToArea");
    hks_pushnamedcclosure(L, lSharesAdjacentArea, 0, "lSharesAdjacentArea", 0);
    lua_setfield(L, t, "SharesAdjacentArea");
    hks_pushnamedcclosure(L, lIsAdjacentToLand, 0, "lIsAdjacentToLand", 0);
    lua_setfield(L, t, "IsAdjacentToLand");
    hks_pushnamedcclosure(L, lIsAdjacentToShallowWater, 0, "lIsAdjacentToShallowWater", 0);
    lua_setfield(L, t, "IsAdjacentToShallowWater");
    hks_pushnamedcclosure(L, lIsCoastalLand, 0, "lIsCoastalLand", 0);
    lua_setfield(L, t, "IsCoastalLand");
    hks_pushnamedcclosure(L, lGetNearestLandArea, 0, "lGetNearestLandArea", 0);
    lua_setfield(L, t, "GetNearestLandArea");
    hks_pushnamedcclosure(L, lGetNearestLandPlot, 0, "lGetNearestLandPlot", 0);
    lua_setfield(L, t, "GetNearestLandPlot");
    hks_pushnamedcclosure(L, lIsAdjacentOwned, 0, "lIsAdjacentOwned", 0);
    lua_setfield(L, t, "IsAdjacentOwned");
    hks_pushnamedcclosure(L, lIsAdjacentPlayer, 0, "lIsAdjacentPlayer", 0);
    lua_setfield(L, t, "IsAdjacentPlayer");
    hks_pushnamedcclosure(L, lGetContinentType, 0, "lGetContinentType", 0);
    lua_setfield(L, t, "GetContinentType");
    hks_pushnamedcclosure(L, lGetYield, 0, "lGetYield", 0);
    lua_setfield(L, t, "GetYield");
    hks_pushnamedcclosure(L, lIsChokepoint, 0, "lIsChokepoint", 0);
    lua_setfield(L, t, "IsChokepoint");
    hks_pushnamedcclosure(L, lIsValidFoundLocation, 0, "lIsValidFoundLocation", 0);
    lua_setfield(L, t, "IsValidFoundLocation");
    hks_pushnamedcclosure(L, lGetMovementCost, 0, "lGetMovementCost", 0);
    lua_setfield(L, t, "GetMovementCost");
    hks_pushnamedcclosure(L, lGetDefenseModifier, 0, "lGetDefenseModifier", 0);
    lua_setfield(L, t, "GetDefenseModifier");
    hks_pushnamedcclosure(L, lGetAppeal, 0, "lGetAppeal", 0);
    lua_setfield(L, t, "GetAppeal");
    hks_pushnamedcclosure(L, lGetAdjacencyYield, 0, "lGetAdjacencyYield", 0);
    lua_setfield(L, t, "GetAdjacencyYield");
    hks_pushnamedcclosure(L, lCanHaveDistrict, 0, "lCanHaveDistrict", 0);
    lua_setfield(L, t, "CanHaveDistrict");
    hks_pushnamedcclosure(L, lCanHaveWonder, 0, "lCanHaveWonder", 0);
    lua_setfield(L, t, "CanHaveWonder");
    hks_pushnamedcclosure(L, lGetAdjacencyBonusType, 0, "lGetAdjacencyBonusType", 0);
    lua_setfield(L, t, "GetAdjacencyBonusType");
    hks_pushnamedcclosure(L, lGetAdjacencyBonusTooltip, 0, "lGetAdjacencyBonusTooltip", 0);
    lua_setfield(L, t, "GetAdjacencyBonusTooltip");
    hks_pushnamedcclosure(L, lIsNationalPark, 0, "lIsNationalPark", 0);
    lua_setfield(L, t, "IsNationalPark");
    hks_pushnamedcclosure(L, lGetNationalParkName, 0, "lGetNationalParkName", 0);
    lua_setfield(L, t, "GetNationalParkName");
    hks_pushnamedcclosure(L, lGetProperty, 0, "lGetProperty", 0);
    lua_setfield(L, t, "GetProperty");
    if (GameCore::Scripting::Manager::GetInstance().IsGameCoreState(L)) {
        hks_pushnamedcclosure(L, lSetOwner, 0, "lSetOwner", 0);
        lua_setfield(L, t, "SetOwner");
        hks_pushnamedcclosure(L, lSetProperty, 0, "lSetProperty", 0);
        lua_setfield(L, t, "SetProperty");
    }
}

// Linux XP2 RVA 0x2cc9540
int32 IMapPlot::lGetX(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetX);
}

// Linux XP2 RVA 0x2cc9550
int32 IMapPlot::lGetY(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetY);
}

// Linux XP2 RVA 0x2cc9570
int32 IMapPlot::lGetIndex(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetIndex);
}

// Linux XP2 RVA 0x2cc7bf0
int32 IMapPlot::lGetComponentID(lua_State* L) {
    auto* view = GetInstance(L, 1, true);
    ::Lua::Details::Push(L, view->GetComponentID());
    return 1;
}

// Linux XP2 RVA 0x2cc96c0
int32 IMapPlot::lIsRiverAdjacent(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsRiverAdjacent);
}

// Linux XP2 RVA 0x2cc96d0
int32 IMapPlot::lIsRiverSide(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsRiverSide);
}

// Linux XP2 RVA 0x2cc7d60
int32 IMapPlot::lIsRiverCrossingFlowClockwise(lua_State* L) {
    auto* view = GetInstance(L, 1, true);
    const auto direction = DirectionTypes(lua_tointeger(L, 2));
    lua_pushboolean(L, view->IsRiverCrossingFlowClockwise(direction));
    return 1;
}

// Linux XP2 RVA 0x2cc7e90
int32 IMapPlot::lGetFeature(lua_State* L) {
    auto* view = GetInstance(L, 1, true);
    if (!view) return 0;
    IMapFeature::Push(L, view);
    return 1;
}

// Linux XP2 RVA 0x2cc9800
int32 IMapPlot::lGetImprovementType(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetImprovementType);
}

// Linux XP2 RVA 0x2cc9820
int32 IMapPlot::lGetImprovementOwner(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetImprovementOwner);
}

// Linux XP2 RVA 0x2cc9810
int32 IMapPlot::lIsImprovementPillaged(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsImprovementPillaged);
}

// Linux XP2 RVA 0x2cc8360
int32 IMapPlot::lSharesAdjacentArea(lua_State* L) {
    auto* view = GetInstance(L, 1, true);
    const auto* other = GetInstance(L, 2, true);
    lua_pushboolean(L, view->SharesAdjacentArea(other));
    return 1;
}

// Linux XP2 RVA 0x2cc83e0
int32 IMapPlot::lGetNearestLandPlot(lua_State* L) {
    auto* view = GetInstance(L, 1, true);
    Push(L, const_cast<Map::Plot::Instance*>(view->GetNearestLandPlot()));
    return 1;
}

} // namespace GameCore::Lua
