#pragma once

#include "FAutoArchive.hpp"
#include "RecycledIDContainer.hpp"
#include "FAutoVariable.hpp"
#include "Types/Vector.hpp"
#include "GameCore/AI/CityPlotEvaluation.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Trade/City.hpp"
#include "FixedPointT.hpp"
#include "XP2/Types.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/City/Gold.hpp"

#include <memory>
#include <vector>

namespace Simulation::CityRangeAttack { struct DistrictStrength; }

namespace Simulation::AICities {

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
struct CityEvaluationJob {
    using Evaluators = std::vector<CityPlotEvaluation>;
    Evaluators* plots = nullptr;
    bool updated = false;
    void ResetTurn();
    void MarkUpdated();
    [[nodiscard]] bool IsUpdated() const;
    void Execute(Simulation::AICities::Id worker);

public:
    // XP2 declaration 0x1fd3bb0
    static void Construct();
    // DWARF: void Initialize(Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1, 0> > & evaluations);
    void Initialize(std::vector<GameCore::AI::CityPlotEvaluation> & evaluations);
    // XP2 declaration 0x1fe6ae0
    void Destruct();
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

enum class Progress : Int { invalid, claimed, submitted, accepted, failed, active, cancelled, completed };
}

namespace GameCore::AI::Control {

struct Contract {
    enum class ContractProgress : int {
        CP_INVALID, CP_CLAIMED, CP_SUBMITTED, CP_ACCEPTED,
        CP_FAILED, CP_IN_PROGRESS, CP_CANCELLED, CP_COMPLETED
    };

    Contract();
    virtual ~Contract();
    Simulation::AICities::Progress progress = Simulation::AICities::Progress::invalid;
    Simulation::AICities::Int value_q8 = 0;
    FAutoArchiveClassContainer<Contract> archive{*this, "Control::Contract"};
    GameCore::AI::Control::ContractType type{};
    Simulation::AICities::Id id = Simulation::AICities::none, owner = Simulation::AICities::none, handles = 0;
    GameCore::PlayerTypes player{-1};
    Simulation::AICities::Int priority = 0, time_limit = -1, estimate = -1;
    // The game owns the player and the control manager. Manager teardown
    // can precede the final city or tree handle.
    GameCore::Player::Instance* instance{};
    std::weak_ptr<Manager> registered_control;
    std::weak_ptr<Simulation::AICities::ContractOwner> ownership;
    std::shared_ptr<Simulation::AICities::ContractOwner> shareOwnership();
    std::optional<Simulation::ProductionItem> request{};
    void FailContract();
    void CancelContract();

public:
    // DWARF: GameCore::AI::Control::Contract::ContractProgress GetProgress() const;
    Simulation::AICities::Progress GetProgress() const;

    FixedPointT<8> GetPresentValue() const;
    int GetPriority() const;
    GameCore::PlayerTypes GetPlayer() const;
    // XP2 declaration 0x200dbd0
    void InitializePostLoad();

    void SetPresentValue(FixedPointT<8> value);
    // DWARF: void SetStatus(GameCore::AI::Control::Contract::ContractProgress status);
    void SetStatus(Simulation::AICities::Progress status);

    Simulation::AICities::Id GetOwner() const;
    Simulation::AICities::Id GetId() const;
    void SetEstimate(int estimate);
    int GetTimeLimit() const;
    void CompleteContract();
    // XP2 declaration 0x200e5c0
    bool Execute(GameCore::AI::CultureAi & controller);
    // XP2 declaration 0x200e5d0
    bool Execute(GameCore::AI::Diplomatic & controller);
    // XP2 declaration 0x200e5e0
    bool Execute(GameCore::AI::Research & controller);
    // XP2 declaration 0x200e5f0
    bool Update(const GameCore::AI::CultureAi & controller);
    // XP2 declaration 0x200e600
    bool Update(const GameCore::AI::Diplomatic & controller);
    // XP2 declaration 0x200e610
    bool Update(const GameCore::AI::Research & controller);
    // XP2 declaration 0x200e620
    bool Validate(const GameCore::AI::CultureAi & controller) const;
    // XP2 declaration 0x200e630
    bool Validate(const GameCore::AI::Diplomatic & controller) const;
    // XP2 declaration 0x200e640
    bool Validate(const GameCore::AI::Research & controller) const;
    // XP2 declaration 0x200e650
    void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const;
    // XP2 declaration 0x200e6c0
    virtual bool Execute(GameCore::AI::CityBuild & controller);
    // XP2 declaration 0x200e6d0
    bool Execute(GameCore::AI::Economic & controller);
    // XP2 declaration 0x200e6e0
    bool Execute(GameCore::AI::Religious & controller);
    // XP2 declaration 0x200e6f0
    virtual bool Update(const GameCore::AI::CityBuild & controller);
    // XP2 declaration 0x200e700
    bool Update(const GameCore::AI::Economic & controller);
    // XP2 declaration 0x200e710
    bool Update(const GameCore::AI::Religious & controller);
    // XP2 declaration 0x200e720
    virtual bool Validate(const GameCore::AI::CityBuild & controller) const;
    // XP2 declaration 0x200e730
    bool Validate(const GameCore::AI::Economic & controller) const;
    // XP2 declaration 0x200e740
    bool Validate(const GameCore::AI::Religious & controller) const;
    // XP2 declaration 0x200e750
    void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const;

    template<class Controller> bool Execute(Controller& controller);
    template<class Controller> bool Update(const Controller& controller);
    template<class Controller> bool Validate(const Controller& controller) const;
    template<class Controller> void LogContract(GameCore::Interfaces::ILogFile1* log, const Controller& controller) const;

    GameCore::AI::Control::Handle InitializeBase(GameCore::PlayerTypes player, Simulation::AICities::Id systemOwner, int priority);
    void InitArchive();
    // XP2 declaration 0x2018bd0
    // DWARF: const char * GetStatusString(GameCore::AI::Control::Contract::ContractProgress progress) const;
    const char * GetStatusString(ContractProgress progress) const;
    // XP2 declaration 0x2018be0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2018cc0
    void Write(Serialization::OStream & stream) const;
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

// XP2 declaration 0x200e970
template<> bool Contract::Execute<CultureAi>(CultureAi& controller);
// XP2 declaration 0x200e980
template<> bool Contract::Execute<Diplomatic>(Diplomatic& controller);
// XP2 declaration 0x200e990
template<> bool Contract::Execute<Research>(Research& controller);
// XP2 declaration 0x200e9a0
template<> bool Contract::Update<CultureAi>(const CultureAi& controller);
// XP2 declaration 0x200e9b0
template<> bool Contract::Update<Diplomatic>(const Diplomatic& controller);
// XP2 declaration 0x200e9c0
template<> bool Contract::Update<Research>(const Research& controller);
// XP2 declaration 0x200e9d0
template<> bool Contract::Validate<CultureAi>(const CultureAi& controller) const;
// XP2 declaration 0x200e9e0
template<> bool Contract::Validate<Diplomatic>(const Diplomatic& controller) const;
// XP2 declaration 0x200e9f0
template<> bool Contract::Validate<Research>(const Research& controller) const;
// XP2 declaration 0x200ea00
template<> void Contract::LogContract<Research>(GameCore::Interfaces::ILogFile1* log, const Research& controller) const;
// XP2 declaration 0x200f460
template<> bool Contract::Execute<CityBuild>(CityBuild& controller);
// XP2 declaration 0x200f470
template<> bool Contract::Execute<Economic>(Economic& controller);
// XP2 declaration 0x200f480
template<> bool Contract::Execute<Religious>(Religious& controller);
// XP2 declaration 0x200f490
template<> bool Contract::Update<CityBuild>(const CityBuild& controller);
// XP2 declaration 0x200f4a0
template<> bool Contract::Update<Economic>(const Economic& controller);
// XP2 declaration 0x200f4b0
template<> bool Contract::Update<Religious>(const Religious& controller);
// XP2 declaration 0x200f4c0
template<> bool Contract::Validate<CityBuild>(const CityBuild& controller) const;
// XP2 declaration 0x200f4d0
template<> bool Contract::Validate<Economic>(const Economic& controller) const;
// XP2 declaration 0x200f4e0
template<> bool Contract::Validate<Religious>(const Religious& controller) const;
// XP2 declaration 0x200f4f0
template<> void Contract::LogContract<CityBuild>(GameCore::Interfaces::ILogFile1* log, const CityBuild& controller) const;
// XP2 declaration 0x20a8da0
template<> void Contract::LogContract<Economic>(GameCore::Interfaces::ILogFile1* log, const Economic& controller) const;
// XP2 declaration 0x217a5c0
template<> void Contract::LogContract<Religious>(GameCore::Interfaces::ILogFile1* log, const Religious& controller) const;

} // namespace GameCore::AI::Control

namespace Simulation::AICities {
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

struct Efficiency {
    Int unit;
    bool can_build;
    Int everyone_q8, enemies_q8;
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
    Int improvement = -1, wonder_value = 0;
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
    CityManager& manager;
    GameCore::City::Instance* m_pCity{};  // 0x98
    FAutoVariable<unsigned int, CityBuild> m_cityId{};
    FAutoVariable<GameCore::PlayerTypes, CityBuild> m_playerOwner{};
    FAutoVariable<unsigned int, CityBuild> m_cityAiID{};  // 0x130
    void BindCity(GameCore::City::Instance&);
    Simulation::AICities::Int priority = 2;
    bool done_off_turn = false;
    FAutoVariable<Control::ControlPriority, CityBuild> m_cityThreat{};
    FAutoVariable<bool, CityBuild> m_underAttack{};
    FAutoVariable<int, CityBuild> m_desiredDefenders{}, m_defendersNeeded{};
    CityBuild(CityManager& owner, GameCore::IDType aiId) : manager(owner) {
        m_cityAiID.m_value = aiId;
        m_cityId.m_value = Simulation::AICities::none;
        m_playerOwner.m_value = GameCore::PlayerTypes{-1};
        m_cityThreat.m_value = Control::ControlPriority{-1};
    }
    void setThreatState(Control::ControlPriority level, bool attack) {
        m_cityThreat.m_value = level;
        m_underAttack.m_value = attack;
    }
    bool underAttack() const { return m_underAttack.m_value; }
    Simulation::AICities::Int power_surplus_q8 = 0, default_value_q8 = 0;
    std::vector<Simulation::AICities::Handle> contracts{};
    Simulation::AICities::Handle working{};
    GameCore::Message::Handle received_contract;
    std::vector<Simulation::AICities::Id> trees = std::vector<Simulation::AICities::Id>(6, Simulation::AICities::none);
    std::string production_event{}, district_event{}, threat_event{};
    std::string improvement_event{}, wonder_event{};
    PlotCoord m_bestPlotToClear = PlotCoord::Default();
    PlotCoord m_bestPlotToBuy = PlotCoord::Default();
    Simulation::AICities::Int best_improvement = -1;
    int m_foodProjectionHorizon = 100;  // 0x1fd60df
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>, CityBuild> m_foodLossTurns{};  // 0x290
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>, CityBuild> m_foodLossAmounts{};  // 0x2b8
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>, CityBuild> m_foodLossPopulations{};  // 0x2e0
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>, CityBuild> m_unimprovedResources{};  // 0x380
    FAutoVariable<unsigned int, CityBuild> m_numImprovements{};  // 0x480
    std::vector<Simulation::AICities::PlotEvaluation> plots{};
    // Evaluators borrow contiguous rows for the lifetime of a city job.
    const CityPlanner* m_cityPlanner{};  // 0x210
    std::vector<CityPlotEvaluation> evaluators{};
    std::vector<CityPlotReservationInfo> reservations{};
    std::vector<FixedPointT<8>> district_values{}, building_values{}, improvement_values{}, unit_values{}, project_values{};
    CityEvaluationJob evaluation{};
    using YieldList = IndexList<FixedPoint, Definition::YieldCollection, &Definitions::GetYieldDefinitions>;
    FAutoVariable<YieldList, CityBuild> m_currentYields{}, m_currentBaseYields{};
    std::vector<Simulation::AICities::Int> working_yields{}, all_yields{}, cached_units_q8{};
    // The first plot evaluation supplies these arrays. Empty means unavailable.
    std::vector<Simulation::AICities::Int> units_q8{}, buildings_q8{}, projects_q8{};
    std::vector<Simulation::AICities::Efficiency> efficiencies{};
    const Simulation::CityYields* yields = nullptr;
    const Simulation::CityPurchase* purchase = nullptr;
    // Shared with the host's worker input provider. In collection order.
    std::span<Simulation::WorkerYield> focus{};
    Simulation::AICities::Int food = 0;

    FAutoVariable<Trade::City, CityBuild> m_cityTrade{};  // 0x308
    void BindTradeCity() { m_cityTrade.m_value.Initialize(&city()); }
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
    // XP2 declaration 0x1fd1090
    // DWARF: FAutoArchive & GetAutoArchive();
    FAutoArchive & GetAutoArchive();
    // XP2 declaration 0x1fd2fb0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x1fd3360
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x1fd5c70
    static void Construct();
    // XP2 declaration 0x1fd6e80
    void Destruct();
    void Initialize(GameCore::City::Instance * pCity, bool bIsPreUnserialize);
    // XP2 declaration 0x1fd7b60
    void InitializeArchive();
    void InitializePlotAnalyzers();
    // XP2 declaration 0x1fd7ec0
    void ReconsiderDistrictConstruction(GameCore::DistrictTypes district);
    // XP2 declaration 0x1fd7f60
    void ReconsiderWonderConstruction(GameCore::City::Instance * city, GameCore::BuildingTypes building);
    // XP2 declaration 0x1fd80b0
    void InitializeLists();
    // XP2 declaration 0x1fd81c0
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x1fd8240
    void InitializePostLoad();
    GameCore::Player::ComponentID GetComponentID() const;
    // XP2 declaration 0x1fd82e0
    void DoFoundCity();
    // XP2 declaration 0x1fd8a70
    GameCore::FixedPoint YieldAdvantage(GameCore::YieldTypes yield, bool fullPotential) const;
    void AnalyzeTerrain();
    // XP2 declaration 0x1fd9060
    void LogAnalyzedPlots();
    // XP2 declaration 0x1fda8f0
    void PostAutoArchiveCreate();
    void CalculateDefendersNeeded();
    GameCore::AI::Control::ControlPriority CalculateIsUnderThreat();
    void CalculateDistrictValues();
    void AnalyzeCityPlots();
    void CalculateFoodCurve();
    const GameCore::Map::Plot::Instance * GetBestLocationFor(GameCore::BuildingTypes building, GameCore::PlotCoord * districtLocation, FixedPointT<8> * currentValue) const;
    const GameCore::Map::IInstance::Plot* GetBestLocationFor(GameCore::DistrictTypes district, bool mustBeClear) const;
    // XP2 declaration 0x1fdead0
    GameCore::FixedPoint OddsOfBuilding(GameCore::BuildingTypes building, int numTurns) const;
    // XP2 declaration 0x1fdebb0
    GameCore::FixedPoint OddsOfBuilding(GameCore::UnitTypes unit, int numTurns) const;
    // XP2 declaration 0x1fded00
    GameCore::FixedPoint CachedPresentValueOf(GameCore::UnitTypes unit) const;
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
    // XP2 declaration 0x1fdf520
    bool IsReserved(const GameCore::PlotCoord & location) const;
    // XP2 declaration 0x1fdf600
    int TryReservePlot(const GameCore::PlotCoord & location, GameCore::IDType controller, GameCore::FixedPoint value, unsigned int tag);

    Simulation::PlotCoord GetReservedPlot(Simulation::AICities::Id controller, unsigned int tag) const;
    // XP2 declaration 0x1fdf8b0
    void ReleaseReservation(int curHold, GameCore::IDType controller);
    // XP2 declaration 0x1fdf910
    // DWARF: void GetBestImprovements(int numBestImprovements, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & buildUnitHash, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & unitStartingIndex, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & locations, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & improvementHashes, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const;
    void GetBestImprovements(int numBestImprovements, GameCore::FixedPoint minScore, std::vector<unsigned int> & buildUnitHash, std::vector<int> & unitStartingIndex, std::vector<int> & locations, std::vector<unsigned int> & improvementHashes, std::vector<int> & scores) const;
    // XP2 declaration 0x1fdfed0
    // DWARF: void GetBestQueueItems(uint numItems, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & itemHashes, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const;
    void GetBestQueueItems(unsigned int numItems, GameCore::FixedPoint minScore, std::vector<unsigned int> & itemHashes, std::vector<int> & scores) const;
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
    // XP2 declaration 0x20ddce0
    GameCore::FixedPoint GetCityPseudoYield(GameCore::PseudoYieldTypes yield) const;
    GameCore::FixedPoint GetCityYield(GameCore::YieldTypes yield) const;
    int DefendersNeeded() const;
    int GetCityThreat() const;
    GameCore::FixedPoint GetCityBaseYield(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2b146c0
    void CacheCityPseudoYield(GameCore::FixedPoint amount, GameCore::PseudoYieldTypes yield);
};

} // namespace GameCore::AI

namespace Simulation::AICities {

[[nodiscard]] Int GetBestFormationFor(const GameCore::City::BuildQueue&, Int unit);

}

namespace GameCore::AI {

struct Economic {
    enum class SAVINGS_TYPE : std::int32_t {
        SLUSH_FUND, PURCHASE_SAVING, EXPANSION_SAVING, GREAT_PERSON_SAVING, NUM_SAVINGS_ACCOUNTS
    };

    Simulation::AICities::Int balance_q8 = 0;
    std::vector<Simulation::AICities::Int> savings_q8{0, 0, 0, 0};
    GameCore::Player::Instance* m_player = nullptr;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>, Economic> m_yieldPriorityBoost{};  // 0x200
    auto& yieldPriorityBoosts() { return m_yieldPriorityBoost.m_value; }
    bool TryPurchaseUnit(CityManager&, const GameCore::City::Instance* limit, Simulation::AICities::Int unit, Simulation::AICities::Int formation);

public:
    // XP2 declaration 0x20a3110
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x20a3260
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x20a34b0
    static void Construct();
    // XP2 declaration 0x20a3b80
    void Destruct();
    // XP2 declaration 0x20a3c80
    bool Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x20a3f70
    void InitArchive();
    // XP2 declaration 0x20a3fe0
    void InitializeSignals();
    // XP2 declaration 0x20a4280
    void InitializePostLoad();
    // XP2 declaration 0x20a42d0
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x20a4380
    bool IsInitialized() const;
    // XP2 declaration 0x20a4390
    void Uninitialize();
    // XP2 declaration 0x20a44b0
    void AnalyzeIncome();
    // XP2 declaration 0x20a47a0
    bool TryPurchasePlot(const GameCore::PlotCoord & location);
    // XP2 declaration 0x20a5050
    bool TryPurchaseBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building);
    bool TryUpgradeUnit(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x20a5770
    bool CanPurchasePlot(const GameCore::PlotCoord & location) const;
    // XP2 declaration 0x20a5850
    // DWARF: bool CanAfford(GameCore::FixedPoint cost, GameCore::AI::Economic::SAVINGS_TYPE savings, GameCore::FixedPoint maxSlushFundPercentage) const;
    bool CanAfford(GameCore::FixedPoint cost, SAVINGS_TYPE savings, GameCore::FixedPoint maxSlushFundPercentage) const;
    // XP2 declaration 0x20a5920
    // DWARF: void Spend(GameCore::FixedPoint cost, GameCore::AI::Economic::SAVINGS_TYPE savings);
    void Spend(GameCore::FixedPoint cost, SAVINGS_TYPE savings);
    // XP2 declaration 0x20a5a60
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x20a5a70
    void UnlockNewTradeRoute(GameCore::RouteTypes route);
    // XP2 declaration 0x20a5a90
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x20a6470
    void PurchaseGreatPeople();
    // XP2 declaration 0x20a69f0
    void PurchasePlots();
    // XP2 declaration 0x20a6d80
    void PayOffTribes();
    // XP2 declaration 0x20a7050
    void DestroyUnitsForMaintenance(GameCore::FixedPoint maintenanceNeeded);
    // XP2 declaration 0x20a7440
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x20a7470
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    FixedPointT<8> YieldBonus(GameCore::YieldTypes yield) const;
};

struct CityManager {
    Simulation::CityTransfer::Roster& roster;
    GameCore::City::Operations::Manager operations{roster.player.world.cities.grants.game.processor, roster.player.owner};
    std::vector<Simulation::AICities::Unit> units{};
    std::vector<Simulation::AICities::Building> buildings{};
    Economic economy{};
    Simulation::AICities::Int task_bias = 80;
    std::vector<std::optional<Simulation::AICities::Int>> district_hp{};
    bool war_footing = false, yields_calculated = false;
    bool tech_ready = false, policy_ready = false, diplomacy_ready = false;
    using Slots = RecycledIDContainer<CityBuild, 8, 16>;
    std::map<GameCore::IDType, CityBuild, Simulation::Initialization::SlotOrder> builds{};
    Simulation::Initialization::ComponentSlots slots{};
    // Bind inputs whenever a new city appears in the live player store.
    std::function<void(CityBuild&)> configure{};
    std::function<void(Simulation::AICities::Step, CityBuild&)> run{};
    const Simulation::CityRangeAttack::DistrictStrength* district_strength = nullptr;
    std::function<bool(Simulation::AICities::Id)> tree_exists{};
    std::function<bool(Simulation::AICities::Int building, bool)> anyone_building{};
    std::function<Simulation::AICities::Id(CityBuild&, const std::string&, Simulation::AICities::Int priority)> create_tree{};
    std::function<void(Simulation::AICities::Id, const Simulation::AICities::Trigger&)> assign_trigger{};
    std::function<void(Simulation::AICities::Id event, Simulation::WorkerCityID)> report{};
    std::function<void(CityEvaluationJob&)> submit{};
    Simulation::AICities::CheckTime check_time = [] { return Simulation::AICities::Status::more; };

    enum class Initialization : Simulation::AICities::Int { uninitialized, initializing, initialized };
    Initialization init_state = Initialization::uninitialized;
    std::shared_ptr<void> receiver_lifetime = std::make_shared<int>();
    std::array<std::function<void()>, 5> disconnect{};
    ~CityManager();
    void Initialize(GameCore::AI::Control::Manager&);
    CityBuild& state(Simulation::AICities::Id);
    std::vector<CityBuild*> ordered();
    bool StartTurn(Simulation::AICities::Int priority);
    [[nodiscard]] bool IsDoneOffTurn() const;
    Simulation::AICities::Status DoOffTurn(Simulation::AICities::CheckTime);
    void DoTurnActivate(Simulation::AICities::Int priority, bool first, GameCore::Random&);
    bool DoTurn(Simulation::AICities::Int priority);
    void DoTurnDeactivate(Simulation::AICities::Int priority);

public:
    // XP2 declaration 0x1fcf530
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x1fcf5a0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x1fcf640
    static void Construct(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x1fcf700
    void Destruct();
    // XP2 declaration 0x1fcfe00
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x1fcfe90
    void Uninitialize();
    GameCore::AI::CityBuild * Create();
    GameCore::AI::CityBuild * Find(GameCore::IDType id);
    void Destroy(GameCore::AI::CityBuild * ai);
    // XP2 declaration 0x1fd0030
    // DWARF: static FAutoArchive * CreateCityBuildAi(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static FAutoArchive * CreateCityBuildAi(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x1fd00c0
    // DWARF: static bool DestroyCityBuildAi(FAutoArchiveHeader & destroyArchive);
    static bool DestroyCityBuildAi(FAutoArchiveHeader & destroyArchive);
    bool IsInitialized() const;
};

} // namespace GameCore::AI
