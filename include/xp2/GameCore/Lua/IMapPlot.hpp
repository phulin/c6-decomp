#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IMapPlot : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance">> {
public:
    // XP2 declaration 0x2cc6bf0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2cc7bc0
    // DWARF: static int32 lIsNone(lua_State * L);
    static int32_t lIsNone(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc7bf0
    // DWARF: static int32 lGetComponentID(lua_State * L);
    static int32_t lGetComponentID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc7c30
    // DWARF: static int32 lGetArea(lua_State * L);
    static int32_t lGetArea(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc7c60
    // DWARF: static int32 lGetAreaID(lua_State * L);
    static int32_t lGetAreaID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc7cb0
    // DWARF: static int32 lIsRiverCrossingToPlot(lua_State * L);
    static int32_t lIsRiverCrossingToPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc7d60
    // DWARF: static int32 lIsRiverCrossingFlowClockwise(lua_State * L);
    static int32_t lIsRiverCrossingFlowClockwise(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc7db0
    // DWARF: static int32 lGetResourceType(lua_State * L);
    static int32_t lGetResourceType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc7df0
    // DWARF: static int32 lGetResourceTypeHash(lua_State * L);
    static int32_t lGetResourceTypeHash(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc7e50
    // DWARF: static int32 lGetFeatureType(lua_State * L);
    static int32_t lGetFeatureType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc7e90
    // DWARF: static int32 lGetFeature(lua_State * L);
    static int32_t lGetFeature(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc7ed0
    // DWARF: static int32 lGetTerrainType(lua_State * L);
    static int32_t lGetTerrainType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc7f10
    // DWARF: static int32 lGetTerrainClassType(lua_State * L);
    static int32_t lGetTerrainClassType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc7f50
    // DWARF: static int32 lGetDistrictType(lua_State * L);
    static int32_t lGetDistrictType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc7fa0
    // DWARF: static int32 lGetDistrictID(lua_State * L);
    static int32_t lGetDistrictID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8020
    // DWARF: static int32 lIsInternalOnlyDistrict(lua_State * L);
    static int32_t lIsInternalOnlyDistrict(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8080
    // DWARF: static int32 lGetWonderType(lua_State * L);
    static int32_t lGetWonderType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc80d0
    // DWARF: static int32 lIsWonderComplete(lua_State * L);
    static int32_t lIsWonderComplete(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8110
    // DWARF: static int32 lGetAirUnits(lua_State * L);
    static int32_t lGetAirUnits(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8300
    // DWARF: static int32 lIsAdjacentToArea(lua_State * L);
    static int32_t lIsAdjacentToArea(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8360
    // DWARF: static int32 lSharesAdjacentArea(lua_State * L);
    static int32_t lSharesAdjacentArea(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc83b0
    // DWARF: static int32 lGetNearestLandArea(lua_State * L);
    static int32_t lGetNearestLandArea(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc83e0
    // DWARF: static int32 lGetNearestLandPlot(lua_State * L);
    static int32_t lGetNearestLandPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8410
    // DWARF: static int32 lGetContinentType(lua_State * L);
    static int32_t lGetContinentType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8450
    // DWARF: static int32 lGetYield(lua_State * L);
    static int32_t lGetYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8540
    // DWARF: static int32 lIsChokepoint(lua_State * L);
    static int32_t lIsChokepoint(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc85a0
    // DWARF: static int32 lIsValidFoundLocation(lua_State * L);
    static int32_t lIsValidFoundLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8600
    // DWARF: static int32 lGetMovementCost(lua_State * L);
    static int32_t lGetMovementCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8640
    // DWARF: static int32 lGetDefenseModifier(lua_State * L);
    static int32_t lGetDefenseModifier(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8680
    // DWARF: static int32 lGetAdjacencyYield(lua_State * L);
    static int32_t lGetAdjacencyYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8720
    // DWARF: static int32 lCanHaveDistrict(lua_State * L);
    static int32_t lCanHaveDistrict(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc87c0
    // DWARF: static int32 lCanHaveWonder(lua_State * L);
    static int32_t lCanHaveWonder(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8860
    // DWARF: static int32 lGetAdjacencyBonusType(lua_State * L);
    static int32_t lGetAdjacencyBonusType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8960
    // DWARF: static int32 lGetAdjacencyBonusTooltip(lua_State * L);
    static int32_t lGetAdjacencyBonusTooltip(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8db0
    // DWARF: static int32 lIsNationalPark(lua_State * L);
    static int32_t lIsNationalPark(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8e60
    // DWARF: static int32 lGetNationalParkName(lua_State * L);
    static int32_t lGetNationalParkName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8f90
    // DWARF: static int32 lGetProperty(lua_State * L);
    static int32_t lGetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8fc0
    // DWARF: static int32 lSetOwner(lua_State * L);
    static int32_t lSetOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc8fd0
    // DWARF: static int32 lSetProperty(lua_State * L);
    static int32_t lSetProperty(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cc9090
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc90a0
    static const char * GetTypeName();
    // XP2 declaration 0x2cc90b0
    // DWARF: static bool GetPlotIndex(lua_State * L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
    static bool GetPlotIndex(xp2::Type<"lua_State"> * L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
    // XP2 declaration 0x2cc92b0
    // DWARF: static bool GetPlotInstance(lua_State * L, const GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
    static bool GetPlotInstance(xp2::Type<"lua_State"> * L, const GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
    // XP2 declaration 0x2cc9470
    // DWARF: static bool EditPlotInstance(lua_State * L, GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int * piNextParamIndex);
    static bool EditPlotInstance(xp2::Type<"lua_State"> * L, GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int * piNextParamIndex);
protected:
    // XP2 declaration 0x2cc9540
    // DWARF: static int32 lGetX(lua_State * L);
    static int32_t lGetX(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9550
    // DWARF: static int32 lGetY(lua_State * L);
    static int32_t lGetY(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9560
    // DWARF: static int32 lIsAt(lua_State * L);
    static int32_t lIsAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9570
    // DWARF: static int32 lGetIndex(lua_State * L);
    static int32_t lGetIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9580
    // DWARF: static int32 lGetOwner(lua_State * L);
    static int32_t lGetOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9590
    // DWARF: static int32 lIsOwned(lua_State * L);
    static int32_t lIsOwned(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc95a0
    // DWARF: static int32 lIsFlatlands(lua_State * L);
    static int32_t lIsFlatlands(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc95b0
    // DWARF: static int32 lIsHills(lua_State * L);
    static int32_t lIsHills(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc95c0
    // DWARF: static int32 lIsOpenGround(lua_State * L);
    static int32_t lIsOpenGround(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc95d0
    // DWARF: static int32 lIsRoughGround(lua_State * L);
    static int32_t lIsRoughGround(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc95e0
    // DWARF: static int32 lIsMountain(lua_State * L);
    static int32_t lIsMountain(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc95f0
    // DWARF: static int32 lIsCanyon(lua_State * L);
    static int32_t lIsCanyon(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9600
    // DWARF: static int32 lIsRiver(lua_State * L);
    static int32_t lIsRiver(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9610
    // DWARF: static int32 lIsWater(lua_State * L);
    static int32_t lIsWater(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9620
    // DWARF: static int32 lIsShallowWater(lua_State * L);
    static int32_t lIsShallowWater(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9630
    // DWARF: static int32 lIsLake(lua_State * L);
    static int32_t lIsLake(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9640
    // DWARF: static int32 lIsFreshWater(lua_State * L);
    static int32_t lIsFreshWater(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9650
    // DWARF: static int32 lIsImpassable(lua_State * L);
    static int32_t lIsImpassable(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9660
    // DWARF: static int32 lIsNaturalWonder(lua_State * L);
    static int32_t lIsNaturalWonder(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9670
    // DWARF: static int32 lIsStartingPlot(lua_State * L);
    static int32_t lIsStartingPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9680
    // DWARF: static int32 lGetWorkerCount(lua_State * L);
    static int32_t lGetWorkerCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9690
    // DWARF: static int32 lIsCity(lua_State * L);
    static int32_t lIsCity(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc96a0
    // DWARF: static int32 lIsUnit(lua_State * L);
    static int32_t lIsUnit(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc96b0
    // DWARF: static int32 lGetUnitCount(lua_State * L);
    static int32_t lGetUnitCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc96c0
    // DWARF: static int32 lIsRiverAdjacent(lua_State * L);
    static int32_t lIsRiverAdjacent(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc96d0
    // DWARF: static int32 lIsRiverSide(lua_State * L);
    static int32_t lIsRiverSide(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc96e0
    // DWARF: static int32 lIsRiverConnection(lua_State * L);
    static int32_t lIsRiverConnection(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc96f0
    // DWARF: static int32 lIsNEOfRiver(lua_State * L);
    static int32_t lIsNEOfRiver(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9700
    // DWARF: static int32 lIsWOfRiver(lua_State * L);
    static int32_t lIsWOfRiver(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9710
    // DWARF: static int32 lIsNWOfRiver(lua_State * L);
    static int32_t lIsNWOfRiver(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9720
    // DWARF: static int32 lGetRiverEFlowDirection(lua_State * L);
    static int32_t lGetRiverEFlowDirection(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9730
    // DWARF: static int32 lGetRiverSEFlowDirection(lua_State * L);
    static int32_t lGetRiverSEFlowDirection(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9740
    // DWARF: static int32 lGetRiverSWFlowDirection(lua_State * L);
    static int32_t lGetRiverSWFlowDirection(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9750
    // DWARF: static int32 lGetRiverCrossingCount(lua_State * L);
    static int32_t lGetRiverCrossingCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9760
    // DWARF: static int32 lIsRiverCrossing(lua_State * L);
    static int32_t lIsRiverCrossing(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9770
    // DWARF: static int32 lIsNEOfCliff(lua_State * L);
    static int32_t lIsNEOfCliff(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9780
    // DWARF: static int32 lIsWOfCliff(lua_State * L);
    static int32_t lIsWOfCliff(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9790
    // DWARF: static int32 lIsNWOfCliff(lua_State * L);
    static int32_t lIsNWOfCliff(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc97a0
    // DWARF: static int32 lIsCoastalLand(lua_State * L);
    static int32_t lIsCoastalLand(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc97b0
    // DWARF: static int32 lGetResourceCount(lua_State * L);
    static int32_t lGetResourceCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc97c0
    // DWARF: static int32 lGetRouteType(lua_State * L);
    static int32_t lGetRouteType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc97d0
    // DWARF: static int32 lIsRoute(lua_State * L);
    static int32_t lIsRoute(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc97e0
    // DWARF: static int32 lIsRoutePillaged(lua_State * L);
    static int32_t lIsRoutePillaged(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc97f0
    // DWARF: static int32 lHasFeatureBeenAdded(lua_State * L);
    static int32_t lHasFeatureBeenAdded(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9800
    // DWARF: static int32 lGetImprovementType(lua_State * L);
    static int32_t lGetImprovementType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9810
    // DWARF: static int32 lIsImprovementPillaged(lua_State * L);
    static int32_t lIsImprovementPillaged(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9820
    // DWARF: static int32 lGetImprovementOwner(lua_State * L);
    static int32_t lGetImprovementOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9830
    // DWARF: static int32 lIsAdjacentToLand(lua_State * L);
    static int32_t lIsAdjacentToLand(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9840
    // DWARF: static int32 lIsAdjacentToShallowWater(lua_State * L);
    static int32_t lIsAdjacentToShallowWater(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9850
    // DWARF: static int32 lIsAdjacentOwned(lua_State * L);
    static int32_t lIsAdjacentOwned(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9860
    // DWARF: static int32 lIsAdjacentPlayer(lua_State * L);
    static int32_t lIsAdjacentPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cc9870
    // DWARF: static int32 lGetAppeal(lua_State * L);
    static int32_t lGetAppeal(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
