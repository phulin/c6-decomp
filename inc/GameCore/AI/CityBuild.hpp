#pragma once

#include "Libraries.hpp"

class FAutoArchive;
namespace GameCore::AI { class CityManager; }
namespace GameCore::AI { class CityPlanner; }
namespace GameCore::AI { class CityPlotEvaluation; }
namespace GameCore::AI { struct CityPlotReservationInfo; }
namespace GameCore::City { class Instance; }
namespace GameCore::Definition { class PseudoYield; }
namespace GameCore::Definition { class Yield; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/CityEvaluationJob.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/EfficiencyInfoList.hpp"
#include "GameCore/AI/OffTurnProcessingStatus.hpp"
#include "GameCore/AI/ShouldContinueFunction.hpp"
#include "GameCore/AI/Trade/City.hpp"
#include "GameCore/AgendaTypes.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetPseudoYieldDefinitions.hpp"
#include "GameCore/Definitions/GetYieldDefinitions.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "GameCore/PseudoYieldTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI { class CityBuild; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::CityBuild &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::CityBuild &);
}

namespace GameCore::AI {

class CityBuild {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::CityBuild &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::CityBuild &);
    friend class GameCore::City::Instance;
    friend class CityManager;
public:
    static const uint AI_CITY_BUILD_LOGGING = 3422061996;
    static const bool LOG_UNIT_EFFICIENCIES = 0;
private:
    FAutoArchiveClassContainer<GameCore::AI::CityBuild> m_syncArchive;
    GameCore::City::Instance * m_pCity;
    FAutoVariable<unsigned int, GameCore::AI::CityBuild> m_cityId;
    FAutoVariable<GameCore::PlayerTypes, GameCore::AI::CityBuild> m_playerOwner;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild> m_cityThreat;
    FAutoVariable<bool, GameCore::AI::CityBuild> m_underAttack;
    FAutoVariable<int, GameCore::AI::CityBuild> m_desiredDefenders;
    FAutoVariable<int, GameCore::AI::CityBuild> m_defendersNeeded;
    FAutoVariable<unsigned int, GameCore::AI::CityBuild> m_cityAiID;
    FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::CityBuild> m_managedWorkingContract;
    FAutoVariable<::Types::Vector<GameCore::AI::Control::Handle, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild> m_managedContracts;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CityBuild> m_priority;
    FAutoVariable<bool, GameCore::AI::CityBuild> m_doneOffTurn;
    GameCore::Message::Handle m_receivedContractSignal;
    GameCore::Message::Handle m_buildingStartedSignal;
    GameCore::Message::Handle m_districtStartedSignal;
    GameCore::Message::Handle m_tradeRouteStartedCallback;
    GameCore::Message::Handle m_tradeRouteEndedCallback;
    const GameCore::AI::CityPlanner * m_cityPlanner;
    FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild> m_bestPlotToClear;
    FAutoVariable<GameCore::PlotCoord, GameCore::AI::CityBuild> m_bestPlotToBuy;
    FAutoVariable<GameCore::ImprovementTypes, GameCore::AI::CityBuild> m_bestImprovementToMake;
    GameCore::AI::EfficiencyInfoList m_cityUnitEfficiencies;
    FAutoVariable<int, GameCore::AI::CityBuild> m_foodProjectionHorizon;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild> m_foodLossTurns;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild> m_foodLossAmounts;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild> m_foodLossPopulations;
    FAutoVariable<GameCore::AI::Trade::City, GameCore::AI::CityBuild> m_cityTrade;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild> m_yieldPreferences;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild> m_unimprovedResources;
    FAutoVariable<FixedPointT<8>, GameCore::AI::CityBuild> m_powerSurplus;
    FAutoVariable<FixedPointT<8>, GameCore::AI::CityBuild> m_defaultBuildPresentValue;
    FAutoVariable<::Types::Vector<GameCore::AI::CityPlotReservationInfo, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild> m_reservations;
    FAutoVariable<::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild> m_eventHandles;
    FAutoVariable<::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild> m_eventTrees;
    FAutoVariable<unsigned int, GameCore::AI::CityBuild> m_numBuildings;
    FAutoVariable<unsigned int, GameCore::AI::CityBuild> m_numDistricts;
    FAutoVariable<unsigned int, GameCore::AI::CityBuild> m_numImprovements;
    GameCore::AI::CityEvaluationJob m_threadedEvaluator;
    ::Types::Vector<GameCore::AI::CityPlotEvaluation, ::Types::LinearAlloc::Default<1, 0> > m_plotEvaluations;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild> m_buildingEvaluations;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild> m_districtEvaluations;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild> m_improvementEvaluations;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild> m_unitEvaluations;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild> m_projectEvaluations;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CityBuild> m_cachedUnitEvaluations;
    FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild> m_currentYields;
    FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::AI::CityBuild> m_currentBaseYields;
    FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>, GameCore::AI::CityBuild> m_currentGpps;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_yields[2];
public:
    // XP2 declaration 0x1fd5c70
    CityBuild();
    // XP2 declaration 0x1fd6e80
    ~CityBuild();
    // XP2 declaration 0x1fd74c0
    void Initialize(GameCore::City::Instance * pCity, bool bIsPreUnserialize);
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
    // XP2 declaration 0x1fd9590
    void QueueNextBuild();
    // XP2 declaration 0x1fd8a70
    GameCore::FixedPoint YieldAdvantage(GameCore::YieldTypes yield, bool fullPotential) const;
    // XP2 declaration 0x1fde5f0
    const GameCore::Map::Plot::Instance * GetBestLocationFor(GameCore::BuildingTypes building, GameCore::PlotCoord * districtLocation, GameCore::FixedPoint * currentValue) const;
    // XP2 declaration 0x1fde8c0
    const GameCore::Map::Plot::Instance * GetBestLocationFor(GameCore::DistrictTypes district, bool mustBeClear) const;
    // XP2 declaration 0x1fdc860
    const GameCore::Map::Plot::Instance * GetBestLocationFor(GameCore::ImprovementTypes improvement, GameCore::ResourceTypes resource, bool anyResourceForImprovement) const;
    // XP2 declaration 0x1fdead0
    GameCore::FixedPoint OddsOfBuilding(GameCore::BuildingTypes building, int numTurns) const;
    // XP2 declaration 0x1fdebb0
    GameCore::FixedPoint OddsOfBuilding(GameCore::UnitTypes unit, int numTurns) const;
    // XP2 declaration 0x1fdb360
    GameCore::FixedPoint PresentValueOf(GameCore::BuildingTypes building, const GameCore::Map::Plot::Instance * plot) const;
    // XP2 declaration 0x1fdb460
    GameCore::FixedPoint PresentValueOf(GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot) const;
    // XP2 declaration 0x1fdca40
    GameCore::FixedPoint PresentValueOf(GameCore::ImprovementTypes improvement, const GameCore::Map::Plot::Instance * plot) const;
    // XP2 declaration 0x1fdb5c0
    GameCore::FixedPoint PresentValueOf(GameCore::ProjectTypes project) const;
    // XP2 declaration 0x1fdb2e0
    GameCore::FixedPoint PresentValueOf(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x1fded00
    GameCore::FixedPoint CachedPresentValueOf(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x1fded80
    int NumUnimprovedResources(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x1fda0f0
    GameCore::ProjectTypes GetBestProject(GameCore::FixedPoint & presentValue) const;
    // XP2 declaration 0x1fdeda0
    bool HasFeature(GameCore::FeatureTypes feature, bool mayHaveDistrict, bool mayHaveImprovement) const;
    GameCore::FixedPoint GetPowerSurplus() const;
    // XP2 declaration 0x1fdee30
    bool CanBuildUnit(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x1fda530
    bool BuildUnit(GameCore::UnitTypes unit, GameCore::FixedPoint presentValue);
    // XP2 declaration 0x1fda3c0
    bool BuildBuilding(GameCore::BuildingTypes building, GameCore::FixedPoint presentValue, GameCore::PlotCoord loc);
    // XP2 declaration 0x1fdee50
    bool BuildDistrict(GameCore::DistrictTypes district, GameCore::FixedPoint presentValue, GameCore::PlotCoord loc);
    // XP2 declaration 0x1fda630
    bool BuildProject(GameCore::ProjectTypes project, GameCore::FixedPoint presentValue);
    // XP2 declaration 0x1fdf060
    int EstimateTurnsToBuild(GameCore::UnitTypes unit, bool includeCurrentBuild) const;
    // XP2 declaration 0x1fdf0f0
    int EstimateTurnsToBuild(GameCore::BuildingTypes building, bool includeCurrentBuild) const;
    // XP2 declaration 0x1fdf190
    bool GetNextFoodBoundary(int startTurn, int & nextBoundary, int & population, GameCore::FixedPoint & foodLoss) const;
    // XP2 declaration 0x1fe4a90
    bool IsUnderThreat() const;
    // XP2 declaration 0x21d52e0
    int GetCityThreat() const;
    // XP2 declaration 0x1fdf250
    bool DefensiveBuildsOnly() const;
    // XP2 declaration 0x1fe4ff0
    GameCore::ImprovementTypes GetBestImprovementToMake() const;
    // XP2 declaration 0x1fdf2d0
    GameCore::ImprovementTypes GetBestImprovementFor(const GameCore::PlotCoord & plot, const GameCore::Unit::Instance * builder, bool canBuildNow) const;
    const GameCore::PlotCoord & GetBestPlotToClear() const;
    // XP2 declaration 0x20a8e40
    const GameCore::PlotCoord & GetBestPlotToBuy() const;
    // XP2 declaration 0x1fda700
    GameCore::UnitTypes GetBestUnitToBuild(GameCore::DomainTypes domain) const;
    // XP2 declaration 0x20039b0
    const GameCore::AI::Trade::City & GetTrade() const;
    // XP2 declaration 0x1fdf520
    bool IsReserved(const GameCore::PlotCoord & location) const;
    // XP2 declaration 0x1fdf600
    int TryReservePlot(const GameCore::PlotCoord & location, GameCore::IDType controller, GameCore::FixedPoint value, uint tag);
    // XP2 declaration 0x1fdf810
    GameCore::PlotCoord GetReservedPlot(GameCore::IDType controller, uint tag) const;
    // XP2 declaration 0x1fdf8b0
    void ReleaseReservation(int curHold, GameCore::IDType controller);
    // XP2 declaration 0x1fdf910
    void GetBestImprovements(int numBestImprovements, GameCore::FixedPoint minScore, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & buildUnitHash, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & unitStartingIndex, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & locations, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & improvementHashes, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & scores) const;
    // XP2 declaration 0x1fdfed0
    void GetBestQueueItems(uint numItems, GameCore::FixedPoint minScore, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & itemHashes, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & scores) const;
    // XP2 declaration 0x1fd0a10
    bool HasAnalyzedSurroundings() const;
    bool IsAnalyzingSurroundings() const;
    // XP2 declaration 0x1fe0830
    bool DesiresGarrison(const GameCore::Unit::Instance * unit) const;
    // XP2 declaration 0x214f1e0
    int DefendersNeeded() const;
    // XP2 declaration 0x1fe08f0
    void AssignDefender(GameCore::Unit::Instance * defender);
    // XP2 declaration 0x20ddce0
    GameCore::FixedPoint GetCityPseudoYield(GameCore::PseudoYieldTypes yield) const;
    // XP2 declaration 0x2b146c0
    void CacheCityPseudoYield(GameCore::FixedPoint amount, GameCore::PseudoYieldTypes yield);
    // XP2 declaration 0x20ddd60
    GameCore::FixedPoint GetCityYield(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x21d68c0
    GameCore::FixedPoint GetCityBaseYield(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x1fe0940
    GameCore::FixedPoint BestExpectedYieldFor(GameCore::BuildingTypes building) const;
    // XP2 declaration 0x1fe09a0
    GameCore::FixedPoint BestExpectedYieldFor(GameCore::DistrictTypes district, GameCore::PlotCoord & location) const;
    // XP2 declaration 0x200dce0
    const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x200dc70
    GameCore::City::Instance * GetCity();
    GameCore::City::Instance * EditCity();
    // XP2 declaration 0x1fe23b0
    const GameCore::AI::CityPlanner * GetCityPlanner() const;
    // XP2 declaration 0x1fd1090
    FAutoArchive & GetAutoArchive();
    // XP2 declaration 0x1fda8f0
    void PostAutoArchiveCreate();
private:
    // XP2 declaration 0x1fd7b60
    void InitializeArchive();
    // XP2 declaration 0x1fd7bc0
    void InitializePlotAnalyzers();
    // XP2 declaration 0x1fe0a80
    void Init(int numFlavors);
    // XP2 declaration 0x1fdd100
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x1fde4e0
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x1fde5b0
    void DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x1fd8cb0
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x1fd9e00
    GameCore::BuildingTypes GetBestBuilding(GameCore::FixedPoint & presentValue, bool mustHavePrereqs, bool mustBeMilitary) const;
    // XP2 declaration 0x1fdc450
    GameCore::DistrictTypes GetBestDistrict(GameCore::PlotCoord & location) const;
    // XP2 declaration 0x1fda1f0
    GameCore::UnitTypes GetBestUnit(GameCore::FixedPoint & presentValue, bool mustHavePrereqs, bool mustBeMilitary) const;
    // XP2 declaration 0x1fda930
    void UpdateWorkingContract();
    // XP2 declaration 0x1fdab40
    void UpdateBuildQueueForThreat();
    // XP2 declaration 0x1fdaa10
    void CheckGrowth();
    // XP2 declaration 0x1fdb640
    void CheckForThreat();
    // XP2 declaration 0x1fdbe10
    void CheckForUnitOrBuilding();
    // XP2 declaration 0x1fdc1b0
    void CheckForDistrict();
    // XP2 declaration 0x1fdc610
    void CheckForImprovement();
    // XP2 declaration 0x1fdcbe0
    void CheckForWonder();
    // XP2 declaration 0x1fdb870
    void CalculateDefendersNeeded();
    // XP2 declaration 0x1fd8e00
    void AnalyzeTerrain();
    // XP2 declaration 0x1fdda00
    void CalculateDistrictValues();
    // XP2 declaration 0x1fd87c0
    void CalculateYields();
    // XP2 declaration 0x1fddef0
    void AnalyzeCityPlots();
    // XP2 declaration 0x1fde140
    void CalculateFoodCurve();
    // XP2 declaration 0x1fdd0c0
    bool IsValidReservation(const GameCore::AI::CityPlotReservationInfo & controller) const;
    // XP2 declaration 0x1fd7dd0
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x1fd7ec0
    void ReconsiderDistrictConstruction(GameCore::DistrictTypes district);
    // XP2 declaration 0x1fd7f60
    void ReconsiderWonderConstruction(GameCore::City::Instance * city, GameCore::BuildingTypes building);
    // XP2 declaration 0x1fdd340
    GameCore::AI::Control::ControlPriority CalculateIsUnderThreat();
    // XP2 declaration 0x1fd3360
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x1fd2fb0
    void Write(::Serialization::OStream & stream) const;
    // XP2 declaration 0x1fd9060
    void LogAnalyzedPlots();
};

} // namespace GameCore::AI
