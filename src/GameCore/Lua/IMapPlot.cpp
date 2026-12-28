#include "auto/GameCore/Map/Functions.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "auto/GameCore/Cache/Unit/Instance.inl"
#include "GameCore/Map/Plot/ImprovementOwner.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/Cache/Lua/IUnit.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "auto/GameCore/Cache/Game/Instance.inl"
#include "auto/GameCore/Cache/Map/Plot/Instance.inl"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/Functions.hpp"
#include "auto/GameCore/Map/Plot/Instance.inl"
#include "Localization/String.hpp"
#include "GameCore/Cache/Game/Functions.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Map/Plot/RiverAccess.inl"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Lua/IMapArea.hpp"
#include "GameCore/Lua/IMapFeature.hpp"
#include "GameCore/Map/Plot/Instance.inl"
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
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "au/GameCore/Lua/IMapPlot.cpp.h"

namespace GameCore::Lua {

// XP2 emits these specializations in a caller without the local type-name definition.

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
    if (view) {
        IMapFeature::Push(L, view);
        return 1;
    }
    return 0;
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

// Linux XP2 RVA 0x2cc8fc0
int32 IMapPlot::lSetOwner(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::SetOwner);
}

// Linux XP2 RVA 0x2cc9560
int32 IMapPlot::lIsAt(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsAt);
}

// Linux XP2 RVA 0x2cc9580
int32 IMapPlot::lGetOwner(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetOwner);
}

// Linux XP2 RVA 0x2cc9590
int32 IMapPlot::lIsOwned(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsOwned);
}

// Linux XP2 RVA 0x2cc95a0
int32 IMapPlot::lIsFlatlands(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsFlatlands);
}

// Linux XP2 RVA 0x2cc95b0
int32 IMapPlot::lIsHills(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsHills);
}

// Linux XP2 RVA 0x2cc95c0
int32 IMapPlot::lIsOpenGround(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsOpenGround);
}

// Linux XP2 RVA 0x2cc95d0
int32 IMapPlot::lIsRoughGround(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsRoughGround);
}

// Linux XP2 RVA 0x2cc95e0
int32 IMapPlot::lIsMountain(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsMountain);
}

// Linux XP2 RVA 0x2cc95f0
int32 IMapPlot::lIsCanyon(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsCanyon);
}

// Linux XP2 RVA 0x2cc9610
int32 IMapPlot::lIsWater(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsWater);
}

// Linux XP2 RVA 0x2cc9630
int32 IMapPlot::lIsLake(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsLake);
}

// Linux XP2 RVA 0x2cc9650
int32 IMapPlot::lIsImpassable(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsImpassable);
}

// Linux XP2 RVA 0x2cc9660
int32 IMapPlot::lIsNaturalWonder(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsNaturalWonder);
}

// Linux XP2 RVA 0x2cc9670
int32 IMapPlot::lIsStartingPlot(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsStartingPlot);
}

// Linux XP2 RVA 0x2cc9680
int32 IMapPlot::lGetWorkerCount(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetWorkerCount);
}

// Linux XP2 RVA 0x2cc9690
int32 IMapPlot::lIsCity(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsCity);
}

// Linux XP2 RVA 0x2cc96b0
int32 IMapPlot::lGetUnitCount(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetUnitCount);
}

// Linux XP2 RVA 0x2cc96e0
int32 IMapPlot::lIsRiverConnection(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsRiverConnection);
}

// Linux XP2 RVA 0x2cc9720
int32 IMapPlot::lGetRiverEFlowDirection(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetRiverEFlowDirection);
}

// Linux XP2 RVA 0x2cc9730
int32 IMapPlot::lGetRiverSEFlowDirection(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetRiverSEFlowDirection);
}

// Linux XP2 RVA 0x2cc9740
int32 IMapPlot::lGetRiverSWFlowDirection(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetRiverSWFlowDirection);
}

// Linux XP2 RVA 0x2cc9750
int32 IMapPlot::lGetRiverCrossingCount(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetRiverCrossingCount);
}

// Linux XP2 RVA 0x2cc9760
int32 IMapPlot::lIsRiverCrossing(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsRiverCrossing);
}

// Linux XP2 RVA 0x2cc97a0
int32 IMapPlot::lIsCoastalLand(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsCoastalLand);
}

// Linux XP2 RVA 0x2cc97b0
int32 IMapPlot::lGetResourceCount(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetResourceCount);
}

// Linux XP2 RVA 0x2cc97c0
int32 IMapPlot::lGetRouteType(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetRouteType);
}

// Linux XP2 RVA 0x2cc97d0
int32 IMapPlot::lIsRoute(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsRoute);
}

// Linux XP2 RVA 0x2cc97e0
int32 IMapPlot::lIsRoutePillaged(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsRoutePillaged);
}

// Linux XP2 RVA 0x2cc97f0
int32 IMapPlot::lHasFeatureBeenAdded(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::HasFeatureBeenAdded);
}

// Linux XP2 RVA 0x2cc9860
int32 IMapPlot::lIsAdjacentPlayer(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsAdjacentPlayer);
}

// Linux XP2 RVA 0x2cc9870
int32 IMapPlot::lGetAppeal(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetAppeal);
}

// Linux XP2 RVA 0x2cc7db0
int32 IMapPlot::lGetResourceType(lua_State* L) {
    int value = -1;
    auto* plot = GetInstance(L, 1, true);
    if (plot) value = int(plot->GetResourceType());
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cc7e50
int32 IMapPlot::lGetFeatureType(lua_State* L) {
    int value = -1;
    auto* plot = GetInstance(L, 1, true);
    if (plot) value = int(plot->GetFeatureType());
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cc7ed0
int32 IMapPlot::lGetTerrainType(lua_State* L) {
    int value = -1;
    auto* plot = GetInstance(L, 1, true);
    if (plot) value = int(plot->GetTerrainType());
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cc7f10
int32 IMapPlot::lGetTerrainClassType(lua_State* L) {
    int value = -1;
    auto* plot = GetInstance(L, 1, true);
    if (plot) value = int(plot->GetTerrainClassType());
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cc7f50
int32 IMapPlot::lGetDistrictType(lua_State* L) {
    int value = -1;
    auto* plot = GetInstance(L, 1, true);
    if (plot) value = int(plot->GetCityAttributes().GetDistrictType());
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cc8080
int32 IMapPlot::lGetWonderType(lua_State* L) {
    int value = -1;
    auto* plot = GetInstance(L, 1, true);
    if (plot) value = int(plot->GetCityAttributes().GetWonderType());
    lua_pushinteger(L, value);
    return 1;
}

// Linux XP2 RVA 0x2cc80d0
int32 IMapPlot::lIsWonderComplete(lua_State* L) {
    auto* plot = GetInstance(L, 1, true);
    lua_pushboolean(L, plot && plot->GetCityAttributes().IsWonderComplete());
    return 1;
}

// Linux XP2 RVA 0x2cc8410
int32 IMapPlot::lGetContinentType(lua_State* L) {
    auto* plot = GetInstance(L, 1, true);
    if (plot) {
        lua_pushinteger(L, int(plot->GetContinentType()));
    } else {
        lua_pushinteger(L, 0);
    }
    return 1;
}

// Linux XP2 RVA 0x2cc8450
int32 IMapPlot::lGetYield(lua_State* L) {
    auto* plot = GetInstance(L, 1, true);
    const GameCore::YieldTypes yield = static_cast<GameCore::YieldTypes>(lua_tointeger(L, 2));
    const bool isCache = plot->IsKindOf(0x49ec56a8);
    bool natureOnly;
    GameCore::PlayerTypes player;
    if (isCache) {
        natureOnly = false;
        player = GameCore::Cache::Context::GetLocalObserver();
    } else {
        natureOnly = true;
        player = static_cast<GameCore::PlayerTypes>(-1);
    }
    if (lua_gettop(L) >= 3) natureOnly = lua_toboolean(L, 3);
    if (lua_gettop(L) >= 4) {
        const GameCore::PlayerTypes requestedPlayer =
            static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 4));
        if (requestedPlayer == static_cast<GameCore::PlayerTypes>(-1) ||
            GameCore::Player::Manager::GetInstance().IsValid(requestedPlayer)) {
            player = requestedPlayer;
        }
    }
    if (plot) lua_pushinteger(L, plot->GetYield(yield, player, natureOnly));
    else lua_pushinteger(L, 0);
    return 1;
}

// Linux XP2 RVA 0x2cc8f90
int32 IMapPlot::lGetProperty(lua_State* L) {
    return Utility::GetProperty(L, 2, GetInstance(L, 1, true)->GetDynamicProperties());
}

// Linux XP2 RVA 0x2cc8fd0
int32 IMapPlot::lSetProperty(lua_State* L) {
    auto* plot = GetInstance(L, 1, true);
    unsigned key;
    const auto result = Utility::SetProperty(L, 2, plot->EditDynamicProperties(), &key);
    if (result == Utility::PropertyResult::Updated ||
        result == Utility::PropertyResult::Removed) {
        const auto location = plot->GetLocation();
        const int eventKey = int(key);
        Reporting::Event::Send(0x6195d70f, location, eventKey);
        GameCore::Game::GetInstance().GetSignals().OnPlotPropertyChanged.Dispatch(
            plot->GetLocation(), key, int(result));
    }
    return 0;
}

// Linux XP2 RVA 0x2cc7c30
int32 IMapPlot::lGetArea(lua_State* L) {
    const auto* plot = GetInstance(L, 1, true);
    IMapArea::Push(L, const_cast<Map::Area::Instance*>(plot->GetArea()));
    return 1;
}

// Linux XP2 RVA 0x2cc7c60
int32 IMapPlot::lGetAreaID(lua_State* L) {
    const auto* plot = GetInstance(L, 1, true);
    const auto* area = plot->GetArea();
    if (area) {
        lua_pushinteger(L, int(area->GetID()));
    } else {
        lua_pushinteger(L, -1);
    }
    return 1;
}

// Linux XP2 RVA 0x2cc83b0
int32 IMapPlot::lGetNearestLandArea(lua_State* L) {
    const auto* area = GetInstance(L, 1, true)->GetNearestLandArea();
    IMapArea::Push(L, const_cast<Map::Area::Instance*>(area));
    return 1;
}

// Linux XP2 RVA 0x2cc8300
int32 IMapPlot::lIsAdjacentToArea(lua_State* L) {
    auto* plot = GetInstance(L, 1, true);
    const auto* area = IMapArea::GetInstance(L, 2, true);
    lua_pushboolean(L, plot->IsAdjacentToArea(area->GetID()));
    return 1;
}

// Linux XP2 RVA 0x2cc8680
int32 IMapPlot::lGetAdjacencyYield(lua_State* L) {
    int result = 0;
    auto* plot = GetInstance(L, 1, true);
    if (plot && lua_gettop(L) >= 5) {
        const auto player = PlayerTypes(lua_tointeger(L, 2));
        const uint city = lua_tointeger(L, 3);
        const auto district = DistrictTypes(lua_tointeger(L, 4));
        const auto yield = YieldTypes(lua_tointeger(L, 5));
        result = plot->GetAdjacencyYield(player, city, district, yield);
    }
    lua_pushinteger(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc8020
int32 IMapPlot::lIsInternalOnlyDistrict(lua_State* L) {
    auto* plot = GetInstance(L, 1, true);
    lua_pushboolean(L, plot && int(plot->GetDistrictType()) != -1 &&
                       plot->GetCityAttributes().IsInternalOnlyDistrict());
    return 1;
}

// Linux XP2 RVA 0x2cc7fa0
int32 IMapPlot::lGetDistrictID(lua_State* L) {
    Player::ComponentID id;
    if (auto* plot = GetInstance(L, 1, true)) id = plot->GetCityAttributes().GetDistrict();
    lua_pushinteger(L, id.GetID());
    return 1;
}

// Linux XP2 RVA 0x2cc7cb0
int32 IMapPlot::lIsRiverCrossingToPlot(lua_State* L) {
    const auto* from = GetInstance(L, 1, true);
    const auto* to = GetInstance(L, 2, true);
    bool crossing = false;
    if (from && to) {
        const auto origin = from->GetLocation();
        const auto destination = to->GetLocation();
        crossing = from->IsRiverCrossing(Context::Globals::GetMap()->GetDirectionToPlot(origin, destination));
    }
    lua_pushboolean(L, crossing);
    return 1;
}

// Linux XP2 RVA 0x2cc7df0
int32 IMapPlot::lGetResourceTypeHash(lua_State* L) {
    const auto* plot = GetInstance(L, 1, true);
    int hash = -1;
    if (plot) {
        const auto type = plot->GetResourceType();
        if (int(type) != -1)
            hash = int(Definitions::GetResourceDefinitions().Find(uint(type))->GetTypeHash());
    }
    lua_pushinteger(L, hash);
    return 1;
}

// Linux XP2 RVA 0x2cc90b0
bool IMapPlot::GetPlotIndex(lua_State* L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    const int count = lua_gettop(L) + 1 - iParamIndex - iExtraParameters;
    if (count < 1) {
        if (piNextParamIndex) *piNextParamIndex = iParamIndex;
        return false;
    }
    if (CheckScopedInstanceType(L, iParamIndex, GetTypeName())) {
        auto* view = GetInstance(L, iParamIndex, true);
        if (view) *piPlotIndex = view->GetIndex();
        else *piPlotIndex = -1;
        if (piNextParamIndex) *piNextParamIndex = iParamIndex;
        return true;
    }
    if (count != 1) {
        if (count != 2) {
            if (piNextParamIndex) *piNextParamIndex = iParamIndex;
            return false;
        }
        const int x = int(lua_tointeger(L, iParamIndex));
        const int y = int(lua_tointeger(L, iParamIndex + 1));
        *piPlotIndex = Context::Globals::GetMap()->GetPlotIndex(x, y);
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 2;
        return true;
    }
    *piPlotIndex = int(lua_tointeger(L, iParamIndex));
    if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
    return true;
}

// Linux XP2 RVA 0x2cc91b0
bool IMapPlot::GetPlotLocation(lua_State* L, GameCore::PlotCoord * pPlotLocation,
                               int iParamIndex, int iExtraParameters,
                               int * piNextParamIndex) {
    const int count = lua_gettop(L) + 1 - iParamIndex - iExtraParameters;
    if (count < 1) {
        if (piNextParamIndex) *piNextParamIndex = iParamIndex;
        return false;
    }
    if (CheckScopedInstanceType(L, iParamIndex, GetTypeName())) {
        auto* plot = GetInstance(L, iParamIndex, true);
        if (plot) *pPlotLocation = plot->GetLocation();
        else {
            pPlotLocation->x = -1;
            pPlotLocation->y = -1;
        }
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
        return true;
    }
    if (count == 2) {
        pPlotLocation->x = int(lua_tointeger(L, iParamIndex));
        pPlotLocation->y = int(lua_tointeger(L, iParamIndex + 1));
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 2;
        return true;
    }
    if (count == 1) {
        const int index = int(lua_tointeger(L, iParamIndex));
        *pPlotLocation = Context::Globals::GetMap()->GetPlotXY(index);
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
        return true;
    }
    if (piNextParamIndex) *piNextParamIndex = iParamIndex;
    return false;
}

// Linux XP2 RVA 0x2cc92b0
bool IMapPlot::GetPlotInstance(lua_State* L, const GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex) {
    const int count = lua_gettop(L) + 1 - iParamIndex - iExtraParameters;
    if (count != 1) {
        if (count != 2) {
            if (piNextParamIndex) *piNextParamIndex = iParamIndex;
            return false;
        }
        const int first = int(lua_tointeger(L, iParamIndex));
        const int y = int(lua_tointeger(L, iParamIndex + 1));
        *ppkPlot = Context::Globals::GetMap()->GetPlot(first, y);
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 2;
        return true;
    }
    if (CheckScopedInstanceType(L, iParamIndex, GetTypeName())) {
        *ppkPlot = GetInstance(L, iParamIndex, true);
    } else {
        const int first = int(lua_tointeger(L, iParamIndex));
        *ppkPlot = Context::Globals::GetMap()->GetPlot(first);
    }
    if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
    return true;
}

// Linux XP2 RVA 0x2cc9390
bool IMapPlot::EditPlotInstance(lua_State* L, GameCore::Map::Plot::Instance ** ppkPlot,
                                int iParamIndex, int iExtraParameters,
                                int * piNextParamIndex) {
    const int count = lua_gettop(L) + 1 - iParamIndex - iExtraParameters;
    if (count == 2) {
        const int x = int(lua_tointeger(L, iParamIndex));
        const int y = int(lua_tointeger(L, iParamIndex + 1));
        *ppkPlot = Context::Globals::EditMap()->EditPlot(x, y);
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 2;
        return true;
    }
    if (count == 1) {
        if (CheckScopedInstanceType(L, iParamIndex, GetTypeName())) {
            *ppkPlot = GetInstance(L, iParamIndex, true);
        } else {
            const int index = int(lua_tointeger(L, iParamIndex));
            *ppkPlot = Context::Globals::EditMap()->EditPlot(index);
        }
        if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
        return true;
    }
    if (piNextParamIndex) *piNextParamIndex = iParamIndex;
    return false;
}

// Linux XP2 RVA 0x2cc9470
bool IMapPlot::EditPlotInstance(lua_State* L, GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int * piNextParamIndex) {
    const int top = lua_gettop(L);
    if (top >= iParamIndex) {
        if (CheckScopedInstanceType(L, iParamIndex, GetTypeName())) {
            *ppkPlot = GetInstance(L, iParamIndex, true);
            if (piNextParamIndex) *piNextParamIndex = iParamIndex + 1;
        } else {
            if (top <= iParamIndex) return false;
            const int next = iParamIndex + 1;
            const int x = int(lua_tointeger(L, iParamIndex));
            const int y = int(lua_tointeger(L, next));
            *ppkPlot = Context::Globals::EditMap()->EditPlot(x, y);
            if (piNextParamIndex) *piNextParamIndex = iParamIndex + 2;
        }
        return true;
    }
    return false;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc9830
int32 IMapPlot::lIsAdjacentToLand(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsAdjacentToLand);
}

// Linux XP2 RVA 0x2cc9840
int32 IMapPlot::lIsAdjacentToShallowWater(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsAdjacentToShallowWater);
}

// Linux XP2 RVA 0x2cc9620
int32 IMapPlot::lIsShallowWater(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsShallowWater);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc8860
int32 IMapPlot::lGetAdjacencyBonusType(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    auto& instance2 = GameCore::Map::GetInstance();
    const auto finalKindOf = instance->IsFinalKindOf(0);
    const auto value2 = lua_tointeger(L, 2);
    const auto value3 = lua_tointeger(L, 3);
    const auto value4 = lua_tointeger(L, 4);
    const auto value5 = lua_tointeger(L, 5);
    auto& improvementYields = instance2.GetImprovementYields();
    int value6 = -1;
    lua_pushinteger(L, static_cast<int>(improvementYields.GetAdjacencyBonusType(static_cast<GameCore::PlayerTypes>(value2), value3, static_cast<GameCore::DistrictTypes>(value4), (!finalKindOf ? instance2.GetPlot(instance->GetIndex()) : instance), static_cast<GameCore::DirectionTypes>(value5), value6)));
    lua_pushinteger(L, value6);
    return 2;
}

// Linux XP2 RVA 0x2cc8640
int32 IMapPlot::lGetDefenseModifier(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, (instance ? instance->GetDefenseModifier() : 0));
    return 1;
}

// Linux XP2 RVA 0x2cc8600
int32 IMapPlot::lGetMovementCost(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, (instance ? instance->GetMovementCost() : 0));
    return 1;
}

// Linux XP2 RVA 0x2cc8e60
int32 IMapPlot::lGetNationalParkName(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    Localization::String string;
    if (instance) {
        if (instance->IsFinalKindOf(0x49ec56a8)) {
            auto& nationalParks = GameCore::Cache::Game::GetInstance().GetNationalParks();
            string = nationalParks.GetNationalParkName(instance->GetLocation());
        } else {
            auto& value = GameCore::Game::NationalParks::Get();
            string = value.GetNationalParkName(instance->GetLocation());
        }
    }
    lua_pushstring(L, string.toUTF8());
    return 1;
}

// Linux XP2 RVA 0x2cc8540
int32 IMapPlot::lIsChokepoint(lua_State * L) {
    int result;
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        result = instance->IsFinalKindOf(0x49ec56a8) && static_cast<const GameCore::Cache::Map::Plot::Instance *>(instance)->IsChokepoint();
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc8db0
int32 IMapPlot::lIsNationalPark(lua_State * L) {
    int result;
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        result = (instance->IsFinalKindOf(0x49ec56a8) ? GameCore::Cache::Game::GetInstance().GetNationalParks().IsNationalPark(instance->GetLocation()) : GameCore::Game::NationalParks::Get().IsNationalPark(instance->GetLocation()));
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc7bc0
int32 IMapPlot::lIsNone(lua_State * L) {
    lua_pushboolean(L, !GetInstance(L, 0, true));
    return 1;
}

// Linux XP2 RVA 0x2cc85a0
int32 IMapPlot::lIsValidFoundLocation(lua_State * L) {
    int result;
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        result = instance->IsFinalKindOf(0x49ec56a8) && static_cast<const GameCore::Cache::Map::Plot::Instance *>(instance)->IsValidFoundLocation();
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
    return 1;
}

} // namespace GameCore::Lua
