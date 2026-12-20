#pragma once

#include "FAutoArchive.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "Simulation/Initialization/Types.hpp"
#include "Platform/Job.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/Message/Handle.hpp"
#include "FAutoVariable.hpp"
#include "Types/Vector.hpp"
#include "String/Basic.hpp"
#include "GameCore/AI/CityPlotEvaluation.hpp"
#include "GameCore/AI/UnitEfficiencyInfo.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/DefinitionIndexLists.hpp"
#include "GameCore/YieldIndexList.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Trade/City.hpp"
#include "GameCore/AI/Trade/Player.hpp"
#include "FixedPointT.hpp"
#include "XP2/Types.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/City/Gold.hpp"

#include <algorithm>
#include <array>
#include <iosfwd>
#include <memory>
#include <optional>
#include <vector>

namespace Simulation::CityTransfer { struct Roster; }
namespace Simulation::CityRangeAttack { struct DistrictStrength; }

namespace Simulation::AICities {

struct TurnSignals;

using Int = std::int32_t;
using Id = std::uint32_t;

inline constexpr Id none = 0xffffffff;
inline constexpr Int invalid_value = -9999 * 256; // ValueManager::INVALID_PV

// Host bindings needed before asking the queue for construction requirements.
bool HasBuildingInputs(const GameCore::City::Instance& city, const GameCore::Definition::Building& row);

}

namespace GameCore::AI {

struct CityManager;

struct CityBuild;

// The native evaluation job borrows the city's plot evaluators. A missing
// vector and a bound empty vector have different completion semantics.
struct CityEvaluationJob : Platform::Job {
    using Evaluators = CityPlotEvaluation::Evaluators;
    CityEvaluationJob();
    Evaluators* plots = nullptr;
    bool updated = false;
    void ResetTurn();
    void MarkUpdated();
    [[nodiscard]] bool IsUpdated() const;
    void Execute(Simulation::AICities::Id worker) override;
    void Initialize(Evaluators& evaluations);
    ~CityEvaluationJob() override;
};

} // namespace GameCore::AI

namespace Simulation::AICities {

// Native handles count references, but control shutdown can destroy the
// request first. All aliases observe the same allocation being retired.
struct ContractOwner {
    std::unique_ptr<GameCore::AI::Control::Contract> value;
};

using Status = OffTurnStatus;
using CheckTime = std::function<Status()>;

}

namespace GameCore::AI::Control {

struct Contract {
    enum class ContractProgress : int {
        CP_INVALID, CP_CLAIMED, CP_SUBMITTED, CP_ACCEPTED,
        CP_FAILED, CP_IN_PROGRESS, CP_CANCELLED, CP_COMPLETED
    };

    Contract();
    virtual ~Contract();
protected:
    FAutoArchiveClassContainer<Contract> m_syncArchive;
public:
    ContractType m_contractType{};
private:
    FAutoVariable<ContractProgress, Contract> m_status{"m_status", m_syncArchive, ContractProgress::CP_INVALID};
    FAutoVariable<int, Contract> m_priority{"m_priority", m_syncArchive, 0};
    FAutoVariable<int, Contract> m_timeLimit{"m_timeLimit", m_syncArchive, -1};
    FAutoVariable<int, Contract> m_timeEstimate{"m_timeEstimate", m_syncArchive, -1};
    FAutoVariable<unsigned, Contract> m_id{"m_id", m_syncArchive, UINT32_MAX};
    FAutoVariable<unsigned, Contract> m_owner{"m_owner", m_syncArchive, UINT32_MAX};
    FAutoVariable<PlayerTypes, Contract> m_player{"m_player", m_syncArchive, PlayerTypes{-1}};
    FAutoVariable<FixedPointT<8>, Contract> m_extraPresentValue{"m_extraPresentValue", m_syncArchive, FixedPointT<8>{0}};
public:
    int m_numHandles{};
    unsigned& editId();
    PlayerTypes& editPlayer();

    // The game owns the player and the control manager. Manager teardown
    // can precede the final city or tree handle.
    GameCore::Player::Instance* instance{};
    std::weak_ptr<Manager> registered_control;
    std::weak_ptr<Simulation::AICities::ContractOwner> ownership;
    std::shared_ptr<Simulation::AICities::ContractOwner> shareOwnership();
    void FailContract();
    void CancelContract();

public:
    // DWARF: GameCore::AI::Control::Contract::ContractProgress GetProgress() const;
    ContractProgress GetProgress() const;

    FixedPointT<8> GetPresentValue() const;
    int GetPriority() const;
    GameCore::PlayerTypes GetPlayer() const;
    virtual void InitializePostLoad();

    void SetPresentValue(FixedPointT<8> value);
    // DWARF: void SetStatus(GameCore::AI::Control::Contract::ContractProgress status);
    void SetStatus(ContractProgress status);

    Simulation::AICities::Id GetOwner() const;
    Simulation::AICities::Id GetId() const;
    void SetEstimate(int estimate);
    int GetTimeLimit() const;
    void CompleteContract();

    virtual bool Execute(CityBuild& controller);
    virtual bool Execute(CultureAi& controller);
    virtual bool Execute(Diplomatic& controller);
    virtual bool Execute(Economic& controller);
    virtual bool Execute(Religious& controller);
    virtual bool Execute(Research& controller);

    virtual bool Update(const CityBuild& controller);
    virtual bool Update(const CultureAi& controller);
    virtual bool Update(const Diplomatic& controller);
    virtual bool Update(const Economic& controller);
    virtual bool Update(const Religious& controller);
    virtual bool Update(const Research& controller);

    virtual bool Validate(const CityBuild& controller) const;
    virtual bool Validate(const CultureAi& controller) const;
    virtual bool Validate(const Diplomatic& controller) const;
    virtual bool Validate(const Economic& controller) const;
    virtual bool Validate(const Religious& controller) const;
    virtual bool Validate(const Research& controller) const;

    virtual void LogContract(Interfaces::ILogFile1* log, const CityBuild& controller) const;
    virtual void LogContract(Interfaces::ILogFile1* log, const Research& controller) const;

    // Linux XP2 RVA 0x200f460 0x200e970 0x200e980 0x200f470 0x200f480 0x200e990
    template<class Controller> bool Execute(Controller&) { return false; }
    // Linux XP2 RVA 0x200f490 0x200e9a0 0x200e9b0 0x200f4a0 0x200f4b0 0x200e9c0
    template<class Controller> bool Update(const Controller&) { return false; }
    // Linux XP2 RVA 0x200f4c0 0x200e9d0 0x200e9e0 0x200f4d0 0x200f4e0 0x200e9f0
    template<class Controller> bool Validate(const Controller&) const { return false; }
    // Linux XP2 RVA 0x200f4f0 0x200ea00 0x20a8da0 0x217a5c0
    template<class Controller> void LogContract(Interfaces::ILogFile1*, const Controller&) const {}

    GameCore::AI::Control::Handle InitializeBase(GameCore::PlayerTypes player, Simulation::AICities::Id systemOwner, int priority);
    void InitArchive();
    // XP2 declaration 0x2018bd0
    // DWARF: const char * GetStatusString(GameCore::AI::Control::Contract::ContractProgress progress) const;
    const char * GetStatusString(ContractProgress progress) const;
    virtual void loadArchiveFields(Serialization::IStream&);
    virtual void Read(Serialization::IStream & stream);
    virtual void Write(Serialization::OStream & stream) const;
    void AddHandle();
    bool RemoveHandle();

    void Claim(Simulation::AICities::Id owner);
    // DWARF: FAutoArchive & GetAutoArchive();
    FAutoArchive & GetAutoArchive();
    void SubmitContract();
    void MarkContractAccepted();
    int TimeEstimate() const;
    void SetTimeLimit(int limit);
};

Serialization::IStream& operator>>(Serialization::IStream&, Contract::ContractProgress&);
Serialization::OStream& operator<<(Serialization::OStream&, const Contract::ContractProgress&);

} // namespace GameCore::AI::Control

namespace Simulation::AICities {
using Progress = GameCore::AI::Control::Contract::ContractProgress;
using Handle = GameCore::AI::Control::Handle;

// Extra definition fields absent from the production catalog, in the
// same collection order. Values in the evaluation arrays are signed Q8.
struct Unit {
    bool founder = false, must_purchase = false, promotion_class = false, recon = false;
    Int charges = 0, bombard = 0;
    bool noncombat_pseudo_yield = false;
};

struct Building {
    Int defense = 0, outer_defense = 0;
    bool must_purchase = false, purchase_with_faith = false;
};

struct Reservation {
    Id controller = none;
    Int value_q8 = invalid_value;
    unsigned tag{};
};

struct PlotEvaluation {
    PlotCoord location;
    bool can_build_district, owned, can_purchase;
    std::vector<Int> districts_q8;
    Reservation reservation{};
    std::vector<Int> buildings_q8{}, improvements_q8{};
    bool can_improve = false, can_place_building = false;
    Int resource = -1, feature = -1;
};

struct Trigger {
    std::optional<ProductionItem> item{};
    Int wonder_value = 0;
    Int technology = -1, civic = -1;
    const GameCore::Map::IInstance::Plot* plot = nullptr;
};

// Supplied callees operate on the same city, score arrays and event trees.
// No callback may remove a city during an active manager traversal.
enum class Step {
    terrain, best_units
};

}

namespace GameCore::AI {

struct CityBuild {
    using YieldList = YieldIndexList<FixedPoint>;
    using PseudoYieldList = IndexList<FixedPoint, Definition::PseudoYieldCollection, &Definitions::GetPseudoYieldDefinitions>;
    template<class T> using List = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;
    using EventList = List<String::Basic>;
    using IntList = List<int>;
    using Values = List<FixedPoint>;

    CityBuild();
    ~CityBuild();
    FAutoArchiveClassContainer<CityBuild> m_syncArchive{*this, "AI::CityBuild"};
    City::Instance* m_pCity{};
    FAutoVariable<unsigned int, CityBuild> m_cityId{"m_cityId", m_syncArchive, UINT32_MAX};
    FAutoVariable<PlayerTypes, CityBuild> m_playerOwner{"m_playerOwner", m_syncArchive, PlayerTypes{-1}};
    FAutoVariable<Control::ControlPriority, CityBuild> m_cityThreat{"m_cityThreat", m_syncArchive, Control::ControlPriority{-1}};
    FAutoVariable<bool, CityBuild> m_underAttack{"m_underAttack", m_syncArchive, false};
    FAutoVariable<int, CityBuild> m_desiredDefenders{"m_desiredDefenders", m_syncArchive, 0};
    FAutoVariable<int, CityBuild> m_defendersNeeded{"m_defendersNeeded", m_syncArchive, 0};
    FAutoVariable<unsigned int, CityBuild> m_cityAiID{"m_cityAiID", m_syncArchive, UINT32_MAX};
    FAutoVariable<Control::Handle, CityBuild> m_managedWorkingContract{"m_managedWorkingContract", m_syncArchive};
    FAutoVariable<List<Control::Handle>, CityBuild> m_managedContracts{"m_managedContracts", m_syncArchive};
    FAutoVariable<Control::ControlPriority, CityBuild> m_priority{"m_priority", m_syncArchive, Control::ControlPriority{2}};
    FAutoVariable<bool, CityBuild> m_doneOffTurn{"m_doneOffTurn", m_syncArchive, false};
    Message::Handle m_receivedContractSignal;
    Message::Handle m_buildingStartedSignal;
    Message::Handle m_districtStartedSignal;
    Message::Handle m_tradeRouteStartedCallback;
    Message::Handle m_tradeRouteEndedCallback;
    const CityPlanner* m_cityPlanner{};
    FAutoVariable<PlotCoord, CityBuild> m_bestPlotToClear{"m_bestPlotToClear", m_syncArchive, PlotCoord::Default()};
    FAutoVariable<PlotCoord, CityBuild> m_bestPlotToBuy{"m_bestPlotToBuy", m_syncArchive, PlotCoord::Default()};
    FAutoVariable<ImprovementTypes, CityBuild> m_bestImprovementToMake{"m_bestImprovementToMake", m_syncArchive, ImprovementTypes{-1}};
    EfficiencyInfoList m_cityUnitEfficiencies;
    FAutoVariable<int, CityBuild> m_foodProjectionHorizon{"m_foodProjectionHorizon", m_syncArchive, 100};
    FAutoVariable<IntList, CityBuild> m_foodLossTurns{"m_foodLossTurns", m_syncArchive};
    FAutoVariable<Values, CityBuild> m_foodLossAmounts{"m_foodLossAmounts", m_syncArchive};
    FAutoVariable<IntList, CityBuild> m_foodLossPopulations{"m_foodLossPopulations", m_syncArchive};
    FAutoVariable<Trade::City, CityBuild> m_cityTrade{"m_cityTrade", m_syncArchive};
    FAutoVariable<Values, CityBuild> m_yieldPreferences{"m_yieldPreferences", m_syncArchive};
    FAutoVariable<IntList, CityBuild> m_unimprovedResources{"m_unimprovedResources", m_syncArchive};
    FAutoVariable<FixedPoint, CityBuild> m_powerSurplus{"m_powerSurplus", m_syncArchive, FixedPoint{0}};
    FAutoVariable<FixedPoint, CityBuild> m_defaultBuildPresentValue{"m_defaultBuildPresentValue", m_syncArchive, FixedPoint{0}};
    FAutoVariable<List<CityPlotReservationInfo>, CityBuild> m_reservations{"m_reservations", m_syncArchive};
    FAutoVariable<EventList, CityBuild> m_eventHandles{"m_eventHandles", m_syncArchive};
    FAutoVariable<List<unsigned int>, CityBuild> m_eventTrees{"m_eventTrees", m_syncArchive};
    FAutoVariable<unsigned int, CityBuild> m_numBuildings{"m_numBuildings", m_syncArchive};
    FAutoVariable<unsigned int, CityBuild> m_numDistricts{"m_numDistricts", m_syncArchive};
    FAutoVariable<unsigned int, CityBuild> m_numImprovements{"m_numImprovements", m_syncArchive};
    CityEvaluationJob evaluation;
    CityEvaluationJob::Evaluators evaluators;
    FAutoVariable<Values, CityBuild> m_buildingEvaluations{"m_buildingEvaluations", m_syncArchive};
    FAutoVariable<Values, CityBuild> m_districtEvaluations{"m_districtEvaluations", m_syncArchive};
    FAutoVariable<Values, CityBuild> m_improvementEvaluations{"m_improvementEvaluations", m_syncArchive};
    FAutoVariable<Values, CityBuild> m_unitEvaluations{"m_unitEvaluations", m_syncArchive};
    FAutoVariable<Values, CityBuild> m_projectEvaluations{"m_projectEvaluations", m_syncArchive};
    FAutoVariable<Values, CityBuild> m_cachedUnitEvaluations{"m_cachedUnitEvaluations", m_syncArchive};
    FAutoVariable<YieldList, CityBuild> m_currentYields{"m_currentYields", m_syncArchive};
    FAutoVariable<YieldList, CityBuild> m_currentBaseYields{"m_currentBaseYields", m_syncArchive};
    FAutoVariable<PseudoYieldList, CityBuild> m_currentGpps{"m_currentGpps", m_syncArchive};
    IntList m_yields[2];

private:
    friend struct CityManager;
    void loadArchiveFields(Serialization::IStream& stream);
    void readContracts(Serialization::IStream& stream);
    void readYields(std::istream& in);
    void resetEvaluationStorage();
    void bindCityListeners();
    void disconnectCityListeners();
    // Borrow the pool owner even before an archive has supplied a city.
    CityManager* pool{};
    void attach(CityManager& owner, IDType id);
public:
    CityManager& manager() const;
    std::vector<Simulation::AICities::PlotEvaluation> plots{};
    const Simulation::CityYields* yields = nullptr;
    const Simulation::CityPurchase* purchase = nullptr;
    std::span<Simulation::WorkerYield> focus{};
    Simulation::AICities::Int food = 0;

    void BindCity(GameCore::City::Instance&, bool restoring = true);
    // Allocation precedes placement. Only a mapped center borrows score rows.
    [[nodiscard]] bool hasPlotAnalyzers() const;
    // The archive field reader at 0x1ff1370 loads the value without marking an edit.
    void loadTradeArchive(Serialization::IStream& stream);
    void setThreatState(Control::ControlPriority level, bool attack);
    bool underAttack() const;
    int priority() const;
    bool doneOffTurn() const;
    void setDoneOffTurn(bool done);
    EventList& eventHandles();
    List<unsigned int>& eventTrees();
    List<Control::Handle>& contracts();
    Control::Handle& workingContract();
    FixedPoint& defaultBuildValue();
    Values& unitValues();
    Values& buildingValues();
    Values& projectValues();
    const Values& yieldPreferences() const;
    const Values& cachedUnits() const;
    const Values& districtValues() const;
    const List<CityPlotReservationInfo>& reservations() const;
    const PlotCoord& bestPlotToClear() const;
    FixedPoint powerSurplus() const;
    void setBestImprovement(ImprovementTypes value);
    void setFoodProjectionHorizon(int turns);
    GameCore::City::Instance& city() const;
    [[nodiscard]] bool HasAnalyzedSurroundings() const;
    void CalculateYields();
    Simulation::AICities::Status DoOffTurn(Simulation::AICities::CheckTime);
    void DoTurnActivate(Simulation::AICities::Int at_priority, bool first, GameCore::Random&);
    bool DoTurn(Simulation::AICities::Int at_priority);
    void DoTurnDeactivate(Simulation::AICities::Int at_priority);
    bool ReceiveContract(Simulation::AICities::Handle&);
    void UpdateWorkingContract();
    [[nodiscard]] bool IsUnderThreat() const;
    [[nodiscard]] bool DefensiveBuildsOnly() const;
    void CheckGrowth();
    [[nodiscard]] Simulation::AICities::Int UnitValue(Simulation::AICities::Int unit) const;
    [[nodiscard]] Simulation::AICities::Int BuildingValue(Simulation::AICities::Int building, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] Simulation::AICities::Int DistrictValue(Simulation::AICities::Int district, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] Simulation::AICities::Int ProjectValue(Simulation::AICities::Int project) const;
    void UpdateBuildQueueForThreat();
    void CheckForThreat();
    void CheckForUnitOrBuilding();
    void CheckForDistrict(GameCore::Random&);
    [[nodiscard]] Simulation::AICities::Int GetBestImprovementToMake() const;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* GetBestLocationFor(Simulation::AICities::Int improvement, Simulation::AICities::Int resource, bool check_resource) const;
    [[nodiscard]] Simulation::AICities::Int ImprovementValue(Simulation::AICities::Int improvement, const GameCore::Map::IInstance::Plot*) const;
    void CheckForImprovement();
    void CheckForWonder();
    [[nodiscard]] bool IsValidReservation(const Simulation::AICities::Reservation&) const;
    [[nodiscard]] Simulation::AICities::Int GetBestDistrict(Simulation::PlotCoord&, GameCore::Random&) const;
    [[nodiscard]] Simulation::AICities::Int GetBestBuilding(Simulation::AICities::Int& value, bool production, bool defense) const;
    [[nodiscard]] Simulation::AICities::Int GetBestUnit(Simulation::AICities::Int& value, bool production, bool defense) const;
    [[nodiscard]] Simulation::AICities::Int GetBestProject(Simulation::AICities::Int& value) const;
    [[nodiscard]] Simulation::AICities::Int GetBestUnitToBuild(Simulation::AICities::Int domain) const;
    bool BuildBuilding(Simulation::AICities::Int building, Simulation::AICities::Int value, Simulation::PlotCoord location = Simulation::Initialization::invalid);
    bool BuildUnit(Simulation::AICities::Int unit, Simulation::AICities::Int value);
    bool BuildProject(Simulation::AICities::Int project, Simulation::AICities::Int value);
    void QueueNextBuild();

public:
    // DWARF: FAutoArchive & GetAutoArchive();
    FAutoArchive & GetAutoArchive();
    void Write(Serialization::OStream & stream) const;
    void Read(Serialization::IStream & stream);
    void Initialize(GameCore::City::Instance * pCity, bool bIsPreUnserialize);
    void InitializeArchive();
    void InitializePlotAnalyzers();
    void ReconsiderDistrictConstruction(GameCore::DistrictTypes district);
    void ReconsiderWonderConstruction(GameCore::City::Instance * city, GameCore::BuildingTypes building);
    void InitializeLists();
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    void InitializePostLoad();
    GameCore::Player::ComponentID GetComponentID() const;
    void DoFoundCity();
    GameCore::FixedPoint YieldAdvantage(GameCore::YieldTypes yield, bool fullPotential) const;
    void AnalyzeTerrain();
    // XP2 declaration 0x1fd9060
    void LogAnalyzedPlots();
    void PostAutoArchiveCreate();
    void CalculateDefendersNeeded();
    GameCore::AI::Control::ControlPriority CalculateIsUnderThreat();
    void CalculateDistrictValues();
    void AnalyzeCityPlots();
    void CalculateFoodCurve();
    const GameCore::Map::Plot::Instance * GetBestLocationFor(GameCore::BuildingTypes building, GameCore::PlotCoord * districtLocation, FixedPointT<8> * currentValue) const;
    const GameCore::Map::IInstance::Plot* GetBestLocationFor(GameCore::DistrictTypes district, bool mustBeClear) const;
    GameCore::FixedPoint OddsOfBuilding(GameCore::BuildingTypes building, int numTurns) const;
    GameCore::FixedPoint OddsOfBuilding(GameCore::UnitTypes unit, int numTurns) const;
    GameCore::FixedPoint CachedPresentValueOf(GameCore::UnitTypes unit) const;
    bool HasResourceCounts(unsigned index) const;
    int NumUnimprovedResources(GameCore::ResourceTypes resource) const;
    // XP2 declaration 0x1fdeda0
    bool HasFeature(GameCore::FeatureTypes feature, bool mayHaveDistrict, bool mayHaveImprovement) const;
    // XP2 declaration 0x1fdee30
    bool CanBuildUnit(GameCore::UnitTypes unit) const;
    bool BuildDistrict(GameCore::DistrictTypes district, Simulation::AICities::Int presentValue, Simulation::PlotCoord loc);
    // XP2 declaration 0x1fdf060
    int EstimateTurnsToBuild(GameCore::UnitTypes unit, bool includeCurrentBuild) const;
    // XP2 declaration 0x1fdf0f0
    int EstimateTurnsToBuild(GameCore::BuildingTypes building, bool includeCurrentBuild) const;
    bool GetNextFoodBoundary(int startTurn, int & nextBoundary, int & population, FixedPointT<8> & foodLoss) const;
    GameCore::ImprovementTypes GetBestImprovementFor(const GameCore::PlotCoord & plot, const GameCore::Unit::Instance * builder, bool canBuildNow) const;
    bool IsReserved(const GameCore::PlotCoord & location) const;
    int TryReservePlot(const GameCore::PlotCoord & location, GameCore::IDType controller, GameCore::FixedPoint value, unsigned int tag);

    Simulation::PlotCoord GetReservedPlot(Simulation::AICities::Id controller, unsigned int tag) const;
    void ReleaseReservation(int curHold, GameCore::IDType controller);
    using HashList = ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>;
    void GetBestImprovements(int numBestImprovements, FixedPoint minScore, HashList& buildUnitHash,
        IntList& unitStartingIndex, IntList& locations, HashList& improvementHashes, IntList& scores) const;
    void GetBestQueueItems(unsigned int numItems, FixedPoint minScore, HashList& itemHashes, IntList& scores) const;
    // XP2 declaration 0x1fe0830
    bool DesiresGarrison(const GameCore::Unit::Instance * unit) const;
    void AssignDefender(GameCore::Unit::Instance * defender);
    FixedPointT<8> BestExpectedYieldFor(GameCore::BuildingTypes building) const;
    // XP2 declaration 0x1fe09a0
    GameCore::FixedPoint BestExpectedYieldFor(GameCore::DistrictTypes district, GameCore::PlotCoord & location) const;
    // XP2 declaration 0x1fe0a80
    void Init(int numFlavors);
    const GameCore::AI::CityPlanner * GetCityPlanner() const;
    const GameCore::AI::Trade::City & GetTrade() const;
    GameCore::City::Instance * GetCity();
    const GameCore::City::Instance * GetCity() const;
    const GameCore::PlotCoord & GetBestPlotToBuy() const;
    GameCore::FixedPoint GetCityPseudoYield(GameCore::PseudoYieldTypes yield) const;
    GameCore::FixedPoint GetCityYield(GameCore::YieldTypes yield) const;
    int DefendersNeeded() const;
    int GetCityThreat() const;
    GameCore::FixedPoint GetCityBaseYield(GameCore::YieldTypes yield) const;
    void CacheCityPseudoYield(GameCore::FixedPoint amount, GameCore::PseudoYieldTypes yield);
};

} // namespace GameCore::AI

namespace Simulation::AICities {

[[nodiscard]] Int GetBestFormationFor(const GameCore::City::BuildQueue&, Int unit);

}

namespace Types::LinearAlloc {
template<>
struct DefaultInlineStatic<FixedPointT<8>, 4, Platform::StaticHeapAllocator<1, 0>> {
    static constexpr unsigned inline_capacity = 4;
    FixedPointT<8>* inline_data() {
        void* storage = m_aInlineBuffer;
        std::size_t room = sizeof(m_aInlineBuffer);
        return static_cast<FixedPointT<8>*>(std::align(16, sizeof(FixedPointT<8>) * inline_capacity, storage, room));
    }
private:
    unsigned char m_aInlineBuffer[32];
};
}

namespace GameCore::AI {

struct Economic {
    FAutoArchiveClassContainer<Economic> m_syncArchive{*this, "AI::Economic"};
    enum class SAVINGS_TYPE : std::int32_t {
        SLUSH_FUND, PURCHASE_SAVING, EXPANSION_SAVING, GREAT_PERSON_SAVING, NUM_SAVINGS_ACCOUNTS
    };

    bool m_Initialized = false;
    GameCore::Player::Instance* m_player = nullptr;
    FAutoVariable<Control::ControlPriority, Economic> m_priority{};
    Message::Handle m_turnActivatedSignal{}, m_startTurnSignal{}, m_offTurnSignal{}, m_receivedContractSignal{}, m_newUnitCallback{};
    bool m_doneOffTurn = false;
    FAutoVariable<FixedPoint, Economic> m_currentBalance{};
    FAutoVariable<FixedPoint, Economic> m_cityIncome{}, m_religiousIncome{}, m_diplomaticIncome{};
    FAutoVariable<FixedPoint, Economic> m_percentageBonusesIncome{}, m_cityExpenses{};
    FAutoVariable<int, Economic> m_turnsWithNegativeIncome{};
    FAutoVariable<int, Economic> m_totalSavingWeight{};
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>, Economic> m_savingWeights{};
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>, Economic> m_yieldPriorityBoost{};  // 0x200
    FAutoVariable<::Types::InlineVector<FixedPoint, 4>, Economic> m_savings{};
    FAutoVariable<::Types::Vector<Control::Handle, ::Types::LinearAlloc::Default<1, 0>>, Economic> m_managedContracts{};
    FAutoVariable<Trade::Player, Economic> m_tradeManager{};

    // Standalone bindings for the resolved leader list and game definitions.
    const GameCore::Game::GreatPeople* people = nullptr;
    YieldTypes goldYield{-1};
    const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& savingWeights() const;
    int totalSavingWeight() const;
    void bindSavings(std::array<int, 4> weights, YieldTypes gold, const GameCore::Game::GreatPeople& timeline);
    const ::Types::Vector<Control::Handle, ::Types::LinearAlloc::Default<1, 0>>& contracts() const;
    ::Types::InlineVector<FixedPoint, 4>& savings();
    void setSavings(std::array<FixedPoint, 4> values);
    FixedPoint& balance();
    std::array<FixedPoint, 5> incomeBreakdown() const;
    int deficitTurns() const;
    Trade::Player& tradeManager();
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>& yieldPriorityBoosts();
    bool TryPurchaseUnit(GameCore::City::Instance* city, UnitTypes unit, MilitaryFormationTypes formation);

public:
    void Write(Serialization::OStream & stream) const;
    void Read(Serialization::IStream & stream);
    Economic();
    ~Economic();
    bool Initialize(GameCore::Player::Instance * player);
    void InitArchive();
    void InitializeSignals();
    void InitializePostLoad();
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    bool IsInitialized() const;
    void Uninitialize();
    void AnalyzeIncome();
    bool TryPurchasePlot(const GameCore::PlotCoord & location);
    bool TryPurchaseBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building);
    bool TryUpgradeUnit(GameCore::Unit::Instance * unit);
    bool CanPurchasePlot(const GameCore::PlotCoord & location) const;
    // DWARF: bool CanAfford(GameCore::FixedPoint cost, GameCore::AI::Economic::SAVINGS_TYPE savings, GameCore::FixedPoint maxSlushFundPercentage) const;
    bool CanAfford(GameCore::FixedPoint cost, SAVINGS_TYPE savings, GameCore::FixedPoint maxSlushFundPercentage) const;
    // DWARF: void Spend(GameCore::FixedPoint cost, GameCore::AI::Economic::SAVINGS_TYPE savings);
    void Spend(GameCore::FixedPoint cost, SAVINGS_TYPE savings);
    GameCore::PlayerTypes GetOwner() const;
    void UnlockNewTradeRoute(GameCore::RouteTypes route);
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    void PurchaseGreatPeople();
    void PurchasePlots();
    void PayOffTribes();
    void DestroyUnitsForMaintenance(GameCore::FixedPoint maintenanceNeeded);
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    FixedPointT<8> YieldBonus(GameCore::YieldTypes yield) const;
};

struct CityManager {
    [[nodiscard]] Simulation::CityTransfer::Roster& roster() const;
    std::optional<GameCore::City::Operations::Manager> operations;
    std::vector<Simulation::AICities::Unit> units{};
    std::vector<Simulation::AICities::Building> buildings{};
    Economic economy{};
    Simulation::AICities::Int task_bias = 80;
    std::vector<std::optional<Simulation::AICities::Int>> district_hp{};
    bool war_footing = false;
    bool tech_ready = false, policy_ready = false, diplomacy_ready = false;
    // Bind inputs whenever a new city appears in the live player store.
    std::function<void(CityBuild&)> configure{};
    std::function<void(Simulation::AICities::Step, CityBuild&)> run{};
    const Simulation::CityRangeAttack::DistrictStrength* district_strength = nullptr;
    const GameCore::Game::DiplomaticRelations* district_relations = nullptr;
    std::function<bool(Simulation::AICities::Id)> tree_exists{};
    std::function<bool(Simulation::AICities::Int building, bool)> anyone_building{};
    std::function<Simulation::AICities::Id(CityBuild&, const std::string&, Simulation::AICities::Int priority)> create_tree{};
    std::function<void(Simulation::AICities::Id, const Simulation::AICities::Trigger&)> assign_trigger{};
    std::function<void(Simulation::AICities::Id event, Simulation::WorkerCityID)> report{};
    std::function<void(CityEvaluationJob&)> submit{};
    Simulation::AICities::CheckTime check_time = [] { return Simulation::AICities::Status::more; };

    // Host listeners can outlive the manager or their control. Keep their
    // weak disconnectors alive until all five native handles are released.
    std::shared_ptr<void> receiver_lifetime = std::make_shared<int>();
    std::unique_ptr<Simulation::AICities::TurnSignals> signals;

    GameCore::Player::Instance* m_pkPlayer;
    InitializationState m_eState;
    Message::Handle m_startTurnSignal;
    Message::Handle m_offTurnSignal;
    Message::Handle m_turnActivatedSignal;
    Message::Handle m_turnSignal;
    Message::Handle m_turnDeactivatedSignal;
    RecycledIDContainer<CityBuild, 8, 16> m_cityAis;
    bool m_cityYieldsCalculated = false;

    explicit CityManager(GameCore::Player::Instance* player);
    explicit CityManager(Simulation::CityTransfer::Roster&);
    void Initialize(GameCore::Player::Instance* player);
    ~CityManager();
    void Initialize(GameCore::AI::Control::Manager&);
    CityBuild& allocateBuild();
    CityBuild& state(Simulation::AICities::Id);
    std::vector<CityBuild*> ordered();
    bool StartTurn(Simulation::AICities::Int priority);
    [[nodiscard]] bool IsDoneOffTurn() const;
    Simulation::AICities::Status DoOffTurn(Simulation::AICities::CheckTime);
    void DoTurnActivate(Simulation::AICities::Int priority, bool first, GameCore::Random&);
    bool DoTurn(Simulation::AICities::Int priority);
    void DoTurnDeactivate(Simulation::AICities::Int priority);

public:
    void Write(Serialization::OStream & stream) const;
    void Read(Serialization::IStream & stream);
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    void Uninitialize();
    GameCore::AI::CityBuild * Create();
    GameCore::AI::CityBuild * Find(GameCore::IDType id);
    void Destroy(GameCore::AI::CityBuild * ai);
    // DWARF: static FAutoArchive * CreateCityBuildAi(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static FAutoArchive * CreateCityBuildAi(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // DWARF: static bool DestroyCityBuildAi(FAutoArchiveHeader & destroyArchive);
    static bool DestroyCityBuildAi(FAutoArchiveHeader & destroyArchive);
    bool IsInitialized() const;
private:
    void initialize(Player::Instance& player, Control::Manager& next);
};

} // namespace GameCore::AI
