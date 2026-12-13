#pragma once

#include "c6/map_instance.hpp"

#include <initializer_list>
#include <variant>

namespace c6::initialization {

// Synchronous, host-converted script calls on the map being generated.
// Scoped plot arguments borrow the current grid until its next initialization.
struct ScriptMap {
    map::Instance& world;
    using Plot = Map::Plot;
    using Argument = std::variant<Id, const Plot*>;
    using Arguments = std::initializer_list<Argument>;

    [[nodiscard]] std::array<Id, 2> GetGridSize() const;
    [[nodiscard]] Id GetPlotCount() const;
    [[nodiscard]] Id GetLandPlotCount() const;
    [[nodiscard]] Id GetResourceCount(Hash key) const;
    [[nodiscard]] Id GetLandResourceCount(Hash key) const;
    [[nodiscard]] Id GetFeatureCount(Hash key) const;
    [[nodiscard]] const Plot* GetPlot(Id x, Id y) const;
    [[nodiscard]] const Plot* GetPlotByIndex(Id index) const;
    [[nodiscard]] const Plot* GetPlotXY(Arguments) const;
    [[nodiscard]] const Plot* GetAdjacentPlot(Id x, Id y, Id direction) const;

    // Positions in the converted argument list are one-based, like Lua.
    [[nodiscard]] bool GetPlotLocation(Arguments, PlotCoord&, Id first, Id trailing, Id* next) const;
    [[nodiscard]] bool EditPlotInstance(Arguments, const Plot*&, Id first, Id trailing, Id* next) const;
    void SetTerrainType(Arguments);
    void CalculateAreas();
    void RecalculateAreas();

    struct FeatureTable {
        std::optional<bool> ignore_existing{}, check_multi_tiled{}, dont_check_multi_tiled{};
        std::optional<Id> direction{}, feature{};
    };
    using FeatureArgument = std::variant<std::monostate, bool, FeatureTable>;
    static bool GetFeatureParameters(const FeatureArgument&, terrain::FeatureParam&,
                                     terrain::FeatureCheckOptions&);
    [[nodiscard]] bool CanHaveFeature(const Plot&, Id feature, const FeatureArgument& = {}) const;
    [[nodiscard]] std::optional<std::vector<Id>> GetFeaturePlacementPlotList(
        const Plot&, Id feature, const FeatureArgument& = {}) const;
    bool SetFeatureType(const Plot&, Id feature);
    // Null represents a non-table. Values are plot indices in Lua traversal order.
    bool SetMultiPlotFeatureType(const std::vector<Id>* plots, Id feature);
    [[nodiscard]] Id GetAdjacentFeatureCount(const Plot*, Id feature) const;

    // No boolean is pushed for an unresolved row. XP2 still reports one result.
    [[nodiscard]] std::optional<bool> CanHaveResource(const Plot&, Hash key) const;
    void SetResourceType(const Plot&, Hash key, std::optional<Id> quantity = {});
    void SetResourceCount(const Plot&, Id quantity);
    void ChangeResourceCount(const Plot&, Id delta);
    [[nodiscard]] Id GetAdjacentResourceCount(Arguments) const;

    [[nodiscard]] Player* GetPlayerInstance(std::optional<Id> reference) const;
    // An absent result indicates a missing player. A null plot indicates an unset start.
    [[nodiscard]] std::optional<const Plot*> GetStartingPlot(std::optional<Id> player) const;
    void SetStartingPlot(std::optional<Id> player, const Plot&);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Lua::IMap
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
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Lua::IMapAreaBuilder
public:
    // XP2 declaration 0x2ce9360
    static const char * GetInstanceName();
    // XP2 declaration 0x2cc5540
    static GameCore::Map::Area::Builder * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cc5550
    static void RegisterMembers(lua_State * L);
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Lua::IMapPlot
public:
    // XP2 declaration 0x2cc6bf0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cc9090
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cc90a0
    static const char * GetTypeName();
    // XP2 declaration 0x2cc90b0
    static bool GetPlotIndex(lua_State * L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
    // XP2 declaration 0x2cc92b0
    static bool GetPlotInstance(lua_State * L, const GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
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
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Lua::IMapResourceBuilder
public:
    // XP2 declaration 0x2ce91e0
    static const char * GetInstanceName();
    // XP2 declaration 0x2ccabb0
    static GameCore::Map::Resource::Builder * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ccabc0
    static void RegisterMembers(lua_State * L);
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Lua::IMapTerrainBuilder
public:
    // XP2 declaration 0x2ce92e0
    static const char * GetInstanceName();
    // XP2 declaration 0x2ccd720
    static GameCore::Map::Terrain::Builder * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ccd730
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ccde10
    static int32 lGetInlandCorner(lua_State * L);
    // XP2 declaration 0x2cce190
    static int32 lSetNEOfCliff(lua_State * L);
    // XP2 declaration 0x2cce1e0
    static int32 lSetWOfCliff(lua_State * L);
    // XP2 declaration 0x2cce230
    static int32 lSetNWOfCliff(lua_State * L);
    // XP2 declaration 0x2cce280
    static int32 lSetContinentType(lua_State * L);
    // XP2 declaration 0x2cce320
    static int32 lGetFractalFlags(lua_State * L);
    // XP2 declaration 0x2cce3b0
    static int32 lAnalyzeChokepoints(lua_State * L);
    // XP2 declaration 0x2cce3d0
    static int32 lStampContinents(lua_State * L);
    // XP2 declaration 0x2cce3f0
    static int32 lAddCoastalLowland(lua_State * L);
    // XP2 declaration 0x2cce440
    static int32 lAddIce(lua_State * L);
    // XP2 declaration 0x2cce480
    static int32 lGenerateFloodplains(lua_State * L);
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Lua::IPlayer
public:
    // XP2 declaration 0x2cd32b0
    ScriptMap();
    // XP2 declaration 0x2cd1aa0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cd1d00
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
    // XP2 declaration 0x2cd1cf0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cd33b0
    static const char * GetTypeName();
    // XP2 declaration 0x2cd3110
    static void PushPlayer(lua_State * L, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2cd3280
    static GameCore::Lua::PlayerReference & GetPlayerReference(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2cd3190
    static const GameCore::Player::Instance * GetPlayerInstance(lua_State * L, int iIndex);
    // XP2 declaration 0x2cd3220
    static GameCore::PlayerTypes GetPlayerID(lua_State * L, int iIndex);
protected:
    // XP2 declaration 0x2cd1b20
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2cd29d0
    static int32 lIsInitialized(lua_State * L);
    // XP2 declaration 0x2cd2a00
    static int32 lIsHuman(lua_State * L);
    // XP2 declaration 0x2cd2a30
    static int32 lIsBarbarian(lua_State * L);
    // XP2 declaration 0x2cd2a60
    static int32 lIsTurnActive(lua_State * L);
    // XP2 declaration 0x2cd2a90
    static int32 lIsTurnActiveComplete(lua_State * L);
    // XP2 declaration 0x2cd2ac0
    static int32 lIsAlive(lua_State * L);
    // XP2 declaration 0x2cd2af0
    static int32 lWasEverAlive(lua_State * L);
    // XP2 declaration 0x2cd2b20
    static int32 lIsMajor(lua_State * L);
    // XP2 declaration 0x2cd2b50
    static int32 lGetScore(lua_State * L);
    // XP2 declaration 0x2cd2b80
    static int32 lGetEra(lua_State * L);
    // XP2 declaration 0x2cd2530
    static int32 lGetID(lua_State * L);
    // XP2 declaration 0x2cd2560
    static int32 lGetComponentID(lua_State * L);
    // XP2 declaration 0x2cd25a0
    static int32 lGetTeam(lua_State * L);
    // XP2 declaration 0x2cd25d0
    static int32 lGetCities(lua_State * L);
    // XP2 declaration 0x2cd2600
    static int32 lGetDistricts(lua_State * L);
    // XP2 declaration 0x2cd2630
    static int32 lGetUnits(lua_State * L);
    // XP2 declaration 0x2cd2660
    static int32 lGetTechs(lua_State * L);
    // XP2 declaration 0x2cd2690
    static int32 lGetTrade(lua_State * L);
    // XP2 declaration 0x2cd26f0
    static int32 lGetTreasury(lua_State * L);
    // XP2 declaration 0x2cd2750
    static int32 lGetDiplomacy(lua_State * L);
    // XP2 declaration 0x2cd2720
    static int32 lGetCulture(lua_State * L);
    // XP2 declaration 0x2cd2780
    static int32 lGetReligion(lua_State * L);
    // XP2 declaration 0x2cd27b0
    static int32 lGetResources(lua_State * L);
    // XP2 declaration 0x2cd26c0
    static int32 lGetStats(lua_State * L);
    // XP2 declaration 0x2cd27e0
    static int32 lGetGreatPeoplePoints(lua_State * L);
    // XP2 declaration 0x2cd2810
    static int32 lGetInfluence(lua_State * L);
    // XP2 declaration 0x2cd2840
    static int32 lGetEras(lua_State * L);
    // XP2 declaration 0x2cd2bb0
    static int32 lGrantYield(lua_State * L);
    // XP2 declaration 0x2cd2c10
    static int32 lGrantWMDs(lua_State * L);
    // XP2 declaration 0x2cd2c60
    static int32 lGetWMDs(lua_State * L);
    // XP2 declaration 0x2cd2870
    static int32 lGetAi_Diplomacy(lua_State * L);
    // XP2 declaration 0x2cd28a0
    static int32 lGetAi_Military(lua_State * L);
    // XP2 declaration 0x2cd28d0
    static int32 lGetAi_Religion(lua_State * L);
    // XP2 declaration 0x2cd2c90
    static int32 lGetScoringScenario1(lua_State * L);
    // XP2 declaration 0x2cd2cc0
    static int32 lGetScoringScenario2(lua_State * L);
    // XP2 declaration 0x2cd2cf0
    static int32 lGetScoringScenario3(lua_State * L);
    // XP2 declaration 0x2cd2d20
    static int32 lChangeScoringScenario1(lua_State * L);
    // XP2 declaration 0x2cd2d60
    static int32 lChangeScoringScenario2(lua_State * L);
    // XP2 declaration 0x2cd2da0
    static int32 lChangeScoringScenario3(lua_State * L);
    // XP2 declaration 0x2cd2de0
    static int32 lSetScoringScenario1(lua_State * L);
    // XP2 declaration 0x2cd2e30
    static int32 lSetScoringScenario2(lua_State * L);
    // XP2 declaration 0x2cd2e80
    static int32 lSetScoringScenario3(lua_State * L);
    // XP2 declaration 0x2cd2ed0
    static int32 lGetProperty(lua_State * L);
    // XP2 declaration 0x2cd2f00
    static int32 lSetProperty(lua_State * L);
    // XP2 declaration 0x2cd2fd0
    static int32 lAttachModifierByID(lua_State * L);
#endif // XP2 scaffold
};

} // namespace c6::initialization
