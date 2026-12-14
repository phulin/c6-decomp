#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class CityBuild {
public:
    // XP2 declaration 0x1fd1090
    // DWARF: FAutoArchive & GetAutoArchive();
    xp2::Type<"FAutoArchive"> & GetAutoArchive();
private:
    // XP2 declaration 0x1fd2fb0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x1fd3360
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x1fd5c70
    CityBuild();
    // XP2 declaration 0x1fd6e80
    ~CityBuild();
    // XP2 declaration 0x1fd74c0
    void Initialize(GameCore::City::Instance * pCity, bool bIsPreUnserialize);
private:
    // XP2 declaration 0x1fd7b60
    void InitializeArchive();
    // XP2 declaration 0x1fd7bc0
    void InitializePlotAnalyzers();
    // XP2 declaration 0x1fd7ec0
    void ReconsiderDistrictConstruction(GameCore::DistrictTypes district);
    // XP2 declaration 0x1fd7f60
    void ReconsiderWonderConstruction(GameCore::City::Instance * city, GameCore::BuildingTypes building);
public:
    // XP2 declaration 0x1fd80b0
    void InitializeLists();
    // XP2 declaration 0x1fd81c0
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x1fd8240
    void InitializePostLoad();
    // XP2 declaration 0x1fd82b0
    GameCore::Player::ComponentID GetComponentID() const;
    // XP2 declaration 0x1fd82e0
    void DoFoundCity();
    // XP2 declaration 0x1fd8a70
    GameCore::FixedPoint YieldAdvantage(GameCore::YieldTypes yield, bool fullPotential) const;
private:
    // XP2 declaration 0x1fd8e00
    void AnalyzeTerrain();
    // XP2 declaration 0x1fd9060
    void LogAnalyzedPlots();
public:
    // XP2 declaration 0x1fda8f0
    void PostAutoArchiveCreate();
private:
    // XP2 declaration 0x1fdb870
    void CalculateDefendersNeeded();
    // XP2 declaration 0x1fdd340
    GameCore::AI::Control::ControlPriority CalculateIsUnderThreat();
    // XP2 declaration 0x1fdda00
    void CalculateDistrictValues();
    // XP2 declaration 0x1fddef0
    void AnalyzeCityPlots();
    // XP2 declaration 0x1fde140
    void CalculateFoodCurve();
public:
    // XP2 declaration 0x1fde5f0
    const GameCore::Map::Plot::Instance * GetBestLocationFor(GameCore::BuildingTypes building, GameCore::PlotCoord * districtLocation, GameCore::FixedPoint * currentValue) const;
    // XP2 declaration 0x1fde8c0
    const GameCore::Map::Plot::Instance * GetBestLocationFor(GameCore::DistrictTypes district, bool mustBeClear) const;
    // XP2 declaration 0x1fdead0
    GameCore::FixedPoint OddsOfBuilding(GameCore::BuildingTypes building, int numTurns) const;
    // XP2 declaration 0x1fdebb0
    GameCore::FixedPoint OddsOfBuilding(GameCore::UnitTypes unit, int numTurns) const;
    // XP2 declaration 0x1fded00
    GameCore::FixedPoint CachedPresentValueOf(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x1fded80
    int NumUnimprovedResources(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x1fdeda0
    bool HasFeature(GameCore::FeatureTypes feature, bool mayHaveDistrict, bool mayHaveImprovement) const;
    // XP2 declaration 0x1fdee30
    bool CanBuildUnit(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x1fdee50
    bool BuildDistrict(GameCore::DistrictTypes district, GameCore::FixedPoint presentValue, GameCore::PlotCoord loc);
    // XP2 declaration 0x1fdf060
    int EstimateTurnsToBuild(GameCore::UnitTypes unit, bool includeCurrentBuild) const;
    // XP2 declaration 0x1fdf0f0
    int EstimateTurnsToBuild(GameCore::BuildingTypes building, bool includeCurrentBuild) const;
    // XP2 declaration 0x1fdf190
    bool GetNextFoodBoundary(int startTurn, int & nextBoundary, int & population, GameCore::FixedPoint & foodLoss) const;
    // XP2 declaration 0x1fdf2d0
    GameCore::ImprovementTypes GetBestImprovementFor(const GameCore::PlotCoord & plot, const GameCore::Unit::Instance * builder, bool canBuildNow) const;
    // XP2 declaration 0x1fdf520
    bool IsReserved(const GameCore::PlotCoord & location) const;
    // XP2 declaration 0x1fdf600
    int TryReservePlot(const GameCore::PlotCoord & location, GameCore::IDType controller, GameCore::FixedPoint value, unsigned int tag);
    // XP2 declaration 0x1fdf810
    GameCore::PlotCoord GetReservedPlot(GameCore::IDType controller, unsigned int tag) const;
    // XP2 declaration 0x1fdf8b0
    void ReleaseReservation(int curHold, GameCore::IDType controller);
    // XP2 declaration 0x1fdf910
    // DWARF: void GetBestImprovements(int numBestImprovements, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & buildUnitHash, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & unitStartingIndex, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & locations, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & improvementHashes, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const;
    void GetBestImprovements(int numBestImprovements, GameCore::FixedPoint minScore, xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & buildUnitHash, xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & unitStartingIndex, xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & locations, xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & improvementHashes, xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & scores) const;
    // XP2 declaration 0x1fdfed0
    // DWARF: void GetBestQueueItems(uint numItems, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & itemHashes, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const;
    void GetBestQueueItems(unsigned int numItems, GameCore::FixedPoint minScore, xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> & itemHashes, xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & scores) const;
    // XP2 declaration 0x1fe0830
    bool DesiresGarrison(const GameCore::Unit::Instance * unit) const;
    // XP2 declaration 0x1fe08f0
    void AssignDefender(GameCore::Unit::Instance * defender);
    // XP2 declaration 0x1fe0940
    GameCore::FixedPoint BestExpectedYieldFor(GameCore::BuildingTypes building) const;
    // XP2 declaration 0x1fe09a0
    GameCore::FixedPoint BestExpectedYieldFor(GameCore::DistrictTypes district, GameCore::PlotCoord & location) const;
private:
    // XP2 declaration 0x1fe0a80
    void Init(int numFlavors);
public:
    // XP2 declaration 0x1fe23b0
    const GameCore::AI::CityPlanner * GetCityPlanner() const;
    // XP2 declaration 0x20039b0
    const GameCore::AI::Trade::City & GetTrade() const;
    // XP2 declaration 0x200dc70
    GameCore::City::Instance * GetCity();
    // XP2 declaration 0x200dce0
    const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x20a8e40
    const GameCore::PlotCoord & GetBestPlotToBuy() const;
    // XP2 declaration 0x20ddce0
    GameCore::FixedPoint GetCityPseudoYield(GameCore::PseudoYieldTypes yield) const;
    // XP2 declaration 0x20ddd60
    GameCore::FixedPoint GetCityYield(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x214f1e0
    int DefendersNeeded() const;
    // XP2 declaration 0x21d52e0
    int GetCityThreat() const;
    // XP2 declaration 0x21d68c0
    GameCore::FixedPoint GetCityBaseYield(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2b146c0
    void CacheCityPseudoYield(GameCore::FixedPoint amount, GameCore::PseudoYieldTypes yield);
private:
    xp2::Type<"const uint"> AI_CITY_BUILD_LOGGING;
    xp2::Type<"const bool"> LOG_UNIT_EFFICIENCIES;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::AI::CityBuild>"> m_syncArchive;  // 0x0
    GameCore::City::Instance * m_pCity;  // 0x98
    xp2::Type<"FAutoVariable<unsigned int, GameCore::AI::CityBuild>"> m_cityId;  // 0xa0
    xp2::Type<"FAutoVariable<GameCore::PlayerTypes, GameCore::AI::CityBuild>"> m_playerOwner;  // 0xb8
    xp2::Type<"FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild>"> m_cityThreat;  // 0xd0
    xp2::Type<"FAutoVariable<bool, GameCore::AI::CityBuild>"> m_underAttack;  // 0xe8
    xp2::Type<"FAutoVariable<int, GameCore::AI::CityBuild>"> m_desiredDefenders;  // 0x100
    xp2::Type<"FAutoVariable<int, GameCore::AI::CityBuild>"> m_defendersNeeded;  // 0x118
    xp2::Type<"FAutoVariable<unsigned int, GameCore::AI::CityBuild>"> m_cityAiID;  // 0x130
    xp2::Type<"FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::CityBuild>"> m_managedWorkingContract;  // 0x148
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild>"> m_managedContracts;  // 0x168
    xp2::Type<"FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild>"> m_priority;  // 0x190
    xp2::Type<"FAutoVariable<bool, GameCore::AI::CityBuild>"> m_doneOffTurn;  // 0x1a8
    xp2::Type<"GameCore::Message::Handle"> m_receivedContractSignal;  // 0x1c0
    xp2::Type<"GameCore::Message::Handle"> m_buildingStartedSignal;  // 0x1d0
    xp2::Type<"GameCore::Message::Handle"> m_districtStartedSignal;  // 0x1e0
    xp2::Type<"GameCore::Message::Handle"> m_tradeRouteStartedCallback;  // 0x1f0
    xp2::Type<"GameCore::Message::Handle"> m_tradeRouteEndedCallback;  // 0x200
    const GameCore::AI::CityPlanner * m_cityPlanner;  // 0x210
    xp2::Type<"FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>"> m_bestPlotToClear;  // 0x218
    xp2::Type<"FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild>"> m_bestPlotToBuy;  // 0x230
    xp2::Type<"FAutoVariable<GameCore::ImprovementTypes, GameCore::AI::CityBuild>"> m_bestImprovementToMake;  // 0x248
    GameCore::AI::EfficiencyInfoList m_cityUnitEfficiencies;  // 0x260
    xp2::Type<"FAutoVariable<int, GameCore::AI::CityBuild>"> m_foodProjectionHorizon;  // 0x278
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild>"> m_foodLossTurns;  // 0x290
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild>"> m_foodLossAmounts;  // 0x2b8
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild>"> m_foodLossPopulations;  // 0x2e0
    xp2::Type<"FAutoVariable<GameCore::AI::Trade::City, GameCore::AI::CityBuild>"> m_cityTrade;  // 0x308
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild>"> m_yieldPreferences;  // 0x358
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild>"> m_unimprovedResources;  // 0x380
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::AI::CityBuild>"> m_powerSurplus;  // 0x3a8
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::AI::CityBuild>"> m_defaultBuildPresentValue;  // 0x3c0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::CityPlotReservationInfo, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild>"> m_reservations;  // 0x3d8
    xp2::Type<"FAutoVariable<Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild>"> m_eventHandles;  // 0x400
    xp2::Type<"FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild>"> m_eventTrees;  // 0x428
    xp2::Type<"FAutoVariable<unsigned int, GameCore::AI::CityBuild>"> m_numBuildings;  // 0x450
    xp2::Type<"FAutoVariable<unsigned int, GameCore::AI::CityBuild>"> m_numDistricts;  // 0x468
    xp2::Type<"FAutoVariable<unsigned int, GameCore::AI::CityBuild>"> m_numImprovements;  // 0x480
    xp2::Type<"GameCore::AI::CityEvaluationJob"> m_threadedEvaluator;  // 0x498
    xp2::Type<"Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1, 0> >"> m_plotEvaluations;  // 0x4d0
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild>"> m_buildingEvaluations;  // 0x4e8
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild>"> m_districtEvaluations;  // 0x510
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild>"> m_improvementEvaluations;  // 0x538
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild>"> m_unitEvaluations;  // 0x560
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild>"> m_projectEvaluations;  // 0x588
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild>"> m_cachedUnitEvaluations;  // 0x5b0
    xp2::Type<"FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>"> m_currentYields;  // 0x5d8
    xp2::Type<"FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild>"> m_currentBaseYields;  // 0x608
    xp2::Type<"FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::AI::CityBuild>"> m_currentGpps;  // 0x638
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >[2]"> m_yields;  // 0x668
};

} // namespace xp2::GameCore::AI
