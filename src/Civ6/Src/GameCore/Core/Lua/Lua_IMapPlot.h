#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IMapPlot : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance> {
public:
    // XP2 declaration 0x2cc6bf0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cc9090
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cc90a0
    static const char * GetTypeName();
    // XP2 declaration 0x2cc90b0
    static bool GetPlotIndex(lua_State * L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
    // XP2 declaration 0x2cc91b0
    static bool GetPlotLocation(lua_State * L, GameCore::PlotCoord * pPlotLocation, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
    // XP2 declaration 0x2cc92b0
    static bool GetPlotInstance(lua_State * L, const GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
    // XP2 declaration 0x2cc9390
    static bool EditPlotInstance(lua_State * L, GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
    // XP2 declaration 0x2cc9470
    static bool EditPlotInstance(lua_State * L, GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int * piNextParamIndex);
protected:
    // XP2 declaration 0x2cc7bc0
    static int32 lIsNone(lua_State * L);
    // XP2 declaration 0x2cc9540
    static int32 lGetX(lua_State * L);
    // XP2 declaration 0x2cc9550
    static int32 lGetY(lua_State * L);
    // XP2 declaration 0x2cc9560
    static int32 lIsAt(lua_State * L);
    // XP2 declaration 0x2cc9570
    static int32 lGetIndex(lua_State * L);
    // XP2 declaration 0x2cc7bf0
    static int32 lGetComponentID(lua_State * L);
    // XP2 declaration 0x2cc7c30
    static int32 lGetArea(lua_State * L);
    // XP2 declaration 0x2cc7c60
    static int32 lGetAreaID(lua_State * L);
    // XP2 declaration 0x2cc9580
    static int32 lGetOwner(lua_State * L);
    // XP2 declaration 0x2cc8fc0
    static int32 lSetOwner(lua_State * L);
    // XP2 declaration 0x2cc9590
    static int32 lIsOwned(lua_State * L);
    // XP2 declaration 0x2cc95a0
    static int32 lIsFlatlands(lua_State * L);
    // XP2 declaration 0x2cc95b0
    static int32 lIsHills(lua_State * L);
    // XP2 declaration 0x2cc95c0
    static int32 lIsOpenGround(lua_State * L);
    // XP2 declaration 0x2cc95d0
    static int32 lIsRoughGround(lua_State * L);
    // XP2 declaration 0x2cc95e0
    static int32 lIsMountain(lua_State * L);
    // XP2 declaration 0x2cc95f0
    static int32 lIsCanyon(lua_State * L);
    // XP2 declaration 0x2cc9600
    static int32 lIsRiver(lua_State * L);
    // XP2 declaration 0x2cc9610
    static int32 lIsWater(lua_State * L);
    // XP2 declaration 0x2cc9620
    static int32 lIsShallowWater(lua_State * L);
    // XP2 declaration 0x2cc9630
    static int32 lIsLake(lua_State * L);
    // XP2 declaration 0x2cc9640
    static int32 lIsFreshWater(lua_State * L);
    // XP2 declaration 0x2cc97a0
    static int32 lIsCoastalLand(lua_State * L);
    // XP2 declaration 0x2cc9690
    static int32 lIsCity(lua_State * L);
    // XP2 declaration 0x2cc96a0
    static int32 lIsUnit(lua_State * L);
    // XP2 declaration 0x2cc96b0
    static int32 lGetUnitCount(lua_State * L);
    // XP2 declaration 0x2cc96c0
    static int32 lIsRiverAdjacent(lua_State * L);
    // XP2 declaration 0x2cc96d0
    static int32 lIsRiverSide(lua_State * L);
    // XP2 declaration 0x2cc96e0
    static int32 lIsRiverConnection(lua_State * L);
    // XP2 declaration 0x2cc96f0
    static int32 lIsNEOfRiver(lua_State * L);
    // XP2 declaration 0x2cc9700
    static int32 lIsWOfRiver(lua_State * L);
    // XP2 declaration 0x2cc9710
    static int32 lIsNWOfRiver(lua_State * L);
    // XP2 declaration 0x2cc9770
    static int32 lIsNEOfCliff(lua_State * L);
    // XP2 declaration 0x2cc9780
    static int32 lIsWOfCliff(lua_State * L);
    // XP2 declaration 0x2cc9790
    static int32 lIsNWOfCliff(lua_State * L);
    // XP2 declaration 0x2cc9720
    static int32 lGetRiverEFlowDirection(lua_State * L);
    // XP2 declaration 0x2cc9730
    static int32 lGetRiverSEFlowDirection(lua_State * L);
    // XP2 declaration 0x2cc9740
    static int32 lGetRiverSWFlowDirection(lua_State * L);
    // XP2 declaration 0x2cc9750
    static int32 lGetRiverCrossingCount(lua_State * L);
    // XP2 declaration 0x2cc9760
    static int32 lIsRiverCrossing(lua_State * L);
    // XP2 declaration 0x2cc7cb0
    static int32 lIsRiverCrossingToPlot(lua_State * L);
    // XP2 declaration 0x2cc7d60
    static int32 lIsRiverCrossingFlowClockwise(lua_State * L);
    // XP2 declaration 0x2cc7db0
    static int32 lGetResourceType(lua_State * L);
    // XP2 declaration 0x2cc7df0
    static int32 lGetResourceTypeHash(lua_State * L);
    // XP2 declaration 0x2cc97b0
    static int32 lGetResourceCount(lua_State * L);
    // XP2 declaration 0x2cc97c0
    static int32 lGetRouteType(lua_State * L);
    // XP2 declaration 0x2cc97e0
    static int32 lIsRoutePillaged(lua_State * L);
    // XP2 declaration 0x2cc7e50
    static int32 lGetFeatureType(lua_State * L);
    // XP2 declaration 0x2cc97f0
    static int32 lHasFeatureBeenAdded(lua_State * L);
    // XP2 declaration 0x2cc7e90
    static int32 lGetFeature(lua_State * L);
    // XP2 declaration 0x2cc7ed0
    static int32 lGetTerrainType(lua_State * L);
    // XP2 declaration 0x2cc7f10
    static int32 lGetTerrainClassType(lua_State * L);
    // XP2 declaration 0x2cc9800
    static int32 lGetImprovementType(lua_State * L);
    // XP2 declaration 0x2cc9820
    static int32 lGetImprovementOwner(lua_State * L);
    // XP2 declaration 0x2cc9810
    static int32 lIsImprovementPillaged(lua_State * L);
    // XP2 declaration 0x2cc8110
    static int32 lGetAirUnits(lua_State * L);
    // XP2 declaration 0x2cc7f50
    static int32 lGetDistrictType(lua_State * L);
    // XP2 declaration 0x2cc7fa0
    static int32 lGetDistrictID(lua_State * L);
    // XP2 declaration 0x2cc8020
    static int32 lIsInternalOnlyDistrict(lua_State * L);
    // XP2 declaration 0x2cc8080
    static int32 lGetWonderType(lua_State * L);
    // XP2 declaration 0x2cc80d0
    static int32 lIsWonderComplete(lua_State * L);
    // XP2 declaration 0x2cc8300
    static int32 lIsAdjacentToArea(lua_State * L);
    // XP2 declaration 0x2cc8360
    static int32 lSharesAdjacentArea(lua_State * L);
    // XP2 declaration 0x2cc9830
    static int32 lIsAdjacentToLand(lua_State * L);
    // XP2 declaration 0x2cc9840
    static int32 lIsAdjacentToShallowWater(lua_State * L);
    // XP2 declaration 0x2cc83b0
    static int32 lGetNearestLandArea(lua_State * L);
    // XP2 declaration 0x2cc83e0
    static int32 lGetNearestLandPlot(lua_State * L);
    // XP2 declaration 0x2cc9850
    static int32 lIsAdjacentOwned(lua_State * L);
    // XP2 declaration 0x2cc9860
    static int32 lIsAdjacentPlayer(lua_State * L);
    // XP2 declaration 0x2cc97d0
    static int32 lIsRoute(lua_State * L);
    // XP2 declaration 0x2cc9650
    static int32 lIsImpassable(lua_State * L);
    // XP2 declaration 0x2cc9660
    static int32 lIsNaturalWonder(lua_State * L);
    // XP2 declaration 0x2cc9670
    static int32 lIsStartingPlot(lua_State * L);
    // XP2 declaration 0x2cc9680
    static int32 lGetWorkerCount(lua_State * L);
    // XP2 declaration 0x2cc8410
    static int32 lGetContinentType(lua_State * L);
    // XP2 declaration 0x2cc8450
    static int32 lGetYield(lua_State * L);
    // XP2 declaration 0x2cc9870
    static int32 lGetAppeal(lua_State * L);
    // XP2 declaration 0x2cc8540
    static int32 lIsChokepoint(lua_State * L);
    // XP2 declaration 0x2cc85a0
    static int32 lIsValidFoundLocation(lua_State * L);
    // XP2 declaration 0x2cc8600
    static int32 lGetMovementCost(lua_State * L);
    // XP2 declaration 0x2cc8640
    static int32 lGetDefenseModifier(lua_State * L);
    // XP2 declaration 0x2cc8860
    static int32 lGetAdjacencyBonusType(lua_State * L);
    // XP2 declaration 0x2cc8960
    static int32 lGetAdjacencyBonusTooltip(lua_State * L);
    // XP2 declaration 0x2cc8680
    static int32 lGetAdjacencyYield(lua_State * L);
    // XP2 declaration 0x2cc8db0
    static int32 lIsNationalPark(lua_State * L);
    // XP2 declaration 0x2cc8e60
    static int32 lGetNationalParkName(lua_State * L);
    // XP2 declaration 0x2cc8720
    static int32 lCanHaveDistrict(lua_State * L);
    // XP2 declaration 0x2cc87c0
    static int32 lCanHaveWonder(lua_State * L);
    // XP2 declaration 0x2cc8f90
    static int32 lGetProperty(lua_State * L);
    // XP2 declaration 0x2cc8fd0
    static int32 lSetProperty(lua_State * L);
};

} // namespace GameCore::Lua

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsRiver);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsFreshWater(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsFreshWater);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsUnit(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsUnit);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsNEOfRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNEOfRiver);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsWOfRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsWOfRiver);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsNWOfRiver(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNWOfRiver);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsNEOfCliff(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNEOfCliff);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsWOfCliff(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsWOfCliff);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsNWOfCliff(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsNWOfCliff);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsAdjacentOwned(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsAdjacentOwned);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetX(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetX);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetY(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetY);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetIndex(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetIndex);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRiverAdjacent(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsRiverAdjacent);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRiverSide(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsRiverSide);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetImprovementType(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetImprovementType);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetImprovementOwner(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::GetImprovementOwner);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsImprovementPillaged(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsImprovementPillaged);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsAt(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsAt);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetOwner(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetOwner);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsOwned(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsOwned);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsFlatlands(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsFlatlands);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsHills(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsHills);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsOpenGround(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsOpenGround);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRoughGround(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsRoughGround);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsMountain(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsMountain);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsCanyon(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsCanyon);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsWater(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsWater);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsLake(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsLake);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsImpassable(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsImpassable);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsNaturalWonder(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsNaturalWonder);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsStartingPlot(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsStartingPlot);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetWorkerCount(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetWorkerCount);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsCity(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsCity);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetUnitCount(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetUnitCount);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRiverConnection(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsRiverConnection);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetRiverEFlowDirection(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetRiverEFlowDirection);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetRiverSEFlowDirection(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetRiverSEFlowDirection);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetRiverSWFlowDirection(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetRiverSWFlowDirection);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetRiverCrossingCount(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetRiverCrossingCount);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRiverCrossing(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsRiverCrossing);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsCoastalLand(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsCoastalLand);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetResourceCount(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetResourceCount);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetRouteType(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetRouteType);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRoute(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsRoute);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsRoutePillaged(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsRoutePillaged);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lHasFeatureBeenAdded(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::HasFeatureBeenAdded);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsAdjacentPlayer(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::IsAdjacentPlayer);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lGetAppeal(lua_State* L) {
    return BasicLuaMethod(L, &Map::Plot::Instance::GetAppeal);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsAdjacentToLand(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsAdjacentToLand);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsAdjacentToShallowWater(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsAdjacentToShallowWater);
}
}
namespace GameCore::Lua {
inline int32 IMapPlot::lIsShallowWater(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Map::Plot::Instance::IsShallowWater);
}
}
