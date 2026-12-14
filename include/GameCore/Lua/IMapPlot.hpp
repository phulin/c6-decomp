#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IMapPlot : public GameCore::Lua::ScopedInstance<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance> {
public:
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cc7bc0
    static int32_t lIsNone(lua_State * L);
    static int32_t lGetComponentID(lua_State * L);
    static int32_t lGetArea(lua_State * L);
    static int32_t lGetAreaID(lua_State * L);
    static int32_t lIsRiverCrossingToPlot(lua_State * L);
    static int32_t lIsRiverCrossingFlowClockwise(lua_State * L);
    static int32_t lGetResourceType(lua_State * L);
    static int32_t lGetResourceTypeHash(lua_State * L);
    static int32_t lGetFeatureType(lua_State * L);
    static int32_t lGetFeature(lua_State * L);
    static int32_t lGetTerrainType(lua_State * L);
    static int32_t lGetTerrainClassType(lua_State * L);
    static int32_t lGetDistrictType(lua_State * L);
    static int32_t lGetDistrictID(lua_State * L);
    static int32_t lIsInternalOnlyDistrict(lua_State * L);
    static int32_t lGetWonderType(lua_State * L);
    static int32_t lIsWonderComplete(lua_State * L);
    // XP2 declaration 0x2cc8110
    static int32_t lGetAirUnits(lua_State * L);
    static int32_t lIsAdjacentToArea(lua_State * L);
    static int32_t lSharesAdjacentArea(lua_State * L);
    static int32_t lGetNearestLandArea(lua_State * L);
    static int32_t lGetNearestLandPlot(lua_State * L);
    static int32_t lGetContinentType(lua_State * L);
    static int32_t lGetYield(lua_State * L);
    // XP2 declaration 0x2cc8540
    static int32_t lIsChokepoint(lua_State * L);
    // XP2 declaration 0x2cc85a0
    static int32_t lIsValidFoundLocation(lua_State * L);
    // XP2 declaration 0x2cc8600
    static int32_t lGetMovementCost(lua_State * L);
    // XP2 declaration 0x2cc8640
    static int32_t lGetDefenseModifier(lua_State * L);
    static int32_t lGetAdjacencyYield(lua_State * L);
    // XP2 declaration 0x2cc8720
    static int32_t lCanHaveDistrict(lua_State * L);
    // XP2 declaration 0x2cc87c0
    static int32_t lCanHaveWonder(lua_State * L);
    // XP2 declaration 0x2cc8860
    static int32_t lGetAdjacencyBonusType(lua_State * L);
    // XP2 declaration 0x2cc8960
    static int32_t lGetAdjacencyBonusTooltip(lua_State * L);
    // XP2 declaration 0x2cc8db0
    static int32_t lIsNationalPark(lua_State * L);
    // XP2 declaration 0x2cc8e60
    static int32_t lGetNationalParkName(lua_State * L);
    static int32_t lGetProperty(lua_State * L);
    static int32_t lSetOwner(lua_State * L);
    static int32_t lSetProperty(lua_State * L);
public:
    // Linux XP2 RVA 0x2cc9090
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // Linux XP2 RVA 0x2cc90a0
    static const char* GetTypeName() { return "Plot"; }
    static bool GetPlotIndex(lua_State * L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
    static bool GetPlotInstance(lua_State * L, const GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
    static bool EditPlotInstance(lua_State * L, GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int * piNextParamIndex);
protected:
    static int32_t lGetX(lua_State * L);
    static int32_t lGetY(lua_State * L);
    static int32_t lIsAt(lua_State * L);
    static int32_t lGetIndex(lua_State * L);
    static int32_t lGetOwner(lua_State * L);
    static int32_t lIsOwned(lua_State * L);
    static int32_t lIsFlatlands(lua_State * L);
    static int32_t lIsHills(lua_State * L);
    static int32_t lIsOpenGround(lua_State * L);
    static int32_t lIsRoughGround(lua_State * L);
    static int32_t lIsMountain(lua_State * L);
    static int32_t lIsCanyon(lua_State * L);
    static int32_t lIsRiver(lua_State * L);
    static int32_t lIsWater(lua_State * L);
    // XP2 declaration 0x2cc9620
    static int32_t lIsShallowWater(lua_State * L);
    static int32_t lIsLake(lua_State * L);
    static int32_t lIsFreshWater(lua_State * L);
    static int32_t lIsImpassable(lua_State * L);
    static int32_t lIsNaturalWonder(lua_State * L);
    static int32_t lIsStartingPlot(lua_State * L);
    static int32_t lGetWorkerCount(lua_State * L);
    static int32_t lIsCity(lua_State * L);
    static int32_t lIsUnit(lua_State * L);
    static int32_t lGetUnitCount(lua_State * L);
    static int32_t lIsRiverAdjacent(lua_State * L);
    static int32_t lIsRiverSide(lua_State * L);
    static int32_t lIsRiverConnection(lua_State * L);
    static int32_t lIsNEOfRiver(lua_State * L);
    static int32_t lIsWOfRiver(lua_State * L);
    static int32_t lIsNWOfRiver(lua_State * L);
    static int32_t lGetRiverEFlowDirection(lua_State * L);
    static int32_t lGetRiverSEFlowDirection(lua_State * L);
    static int32_t lGetRiverSWFlowDirection(lua_State * L);
    static int32_t lGetRiverCrossingCount(lua_State * L);
    static int32_t lIsRiverCrossing(lua_State * L);
    static int32_t lIsNEOfCliff(lua_State * L);
    static int32_t lIsWOfCliff(lua_State * L);
    static int32_t lIsNWOfCliff(lua_State * L);
    static int32_t lIsCoastalLand(lua_State * L);
    static int32_t lGetResourceCount(lua_State * L);
    static int32_t lGetRouteType(lua_State * L);
    static int32_t lIsRoute(lua_State * L);
    static int32_t lIsRoutePillaged(lua_State * L);
    static int32_t lHasFeatureBeenAdded(lua_State * L);
    static int32_t lGetImprovementType(lua_State * L);
    static int32_t lIsImprovementPillaged(lua_State * L);
    static int32_t lGetImprovementOwner(lua_State * L);
    // XP2 declaration 0x2cc9830
    static int32_t lIsAdjacentToLand(lua_State * L);
    // XP2 declaration 0x2cc9840
    static int32_t lIsAdjacentToShallowWater(lua_State * L);
    static int32_t lIsAdjacentOwned(lua_State * L);
    static int32_t lIsAdjacentPlayer(lua_State * L);
    static int32_t lGetAppeal(lua_State * L);
};

} // namespace GameCore::Lua
