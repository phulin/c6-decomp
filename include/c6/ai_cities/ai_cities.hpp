#pragma once

#include "c6/city_transfer/city_transfer.hpp"
#include "c6/city_yield.hpp"
#include "c6/purchase.hpp"

#include <memory>

namespace c6::ai_cities {

using Int = std::int32_t;
using Id = std::uint32_t;
using found_city::Record;
inline constexpr Id none = 0xffffffff;
inline constexpr Int invalid_value = -9999 * 256; // ValueManager::INVALID_PV

struct CityManager;
struct CityBuild;

// The native evaluation job borrows the city's plot evaluators. A missing
// vector and a bound empty vector have different completion semantics.
struct CityEvaluationJob {
    using Evaluators = std::vector<std::function<void()>>;
    const Evaluators* plots = nullptr;
    bool updated = false;
    void ResetTurn();
    void MarkUpdated();
    [[nodiscard]] bool IsUpdated() const;
    void Execute(Id worker);

};

using Status = OffTurnStatus;
using CheckTime = std::function<Status()>;

enum class Progress : Int { invalid, claimed, submitted, accepted, failed, active, cancelled, completed };
struct Contract {
    Progress progress = Progress::invalid;
    Int value_q8 = 0;
    std::function<bool(const CityBuild&)> validate, update;
    std::function<bool(CityBuild&)> execute;
    std::optional<ProductionItem> request{};
    void FailContract();
    void CancelContract();

};
using Handle = std::shared_ptr<Contract>;

// Extra definition fields absent from the production catalog, in the
// same collection order. Values in the evaluation arrays are signed Q8.
struct Unit {
    bool founder = false, must_purchase = false, promotion_class = false, recon = false;
    Int charges = 0, bombard = 0;
    bool noncombat_pseudo_yield = false;
};

struct Building {
    Int defense = 0, outer_defense = 0, wonder_preference = 0;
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
};

struct PlotEvaluation {
    PlotCoord location;
    bool can_build_district, owned, can_purchase;
    std::vector<Int> districts_q8;
    Reservation reservation{};
    std::vector<Int> buildings_q8{}, improvements_q8{};
    bool can_improve = false, can_place_building = false;
    Int resource = -1;
};

struct DefenseOperation {
    Id tree;
    PlotCoord target = initialization::invalid, rally = initialization::invalid;
};

struct Trigger {
    std::optional<ProductionItem> item{};
    Int improvement = -1, wonder_value = 0;
    Int technology = -1, civic = -1;
    const Map::Plot* plot = nullptr;
};

// Supplied callees operate on the same city, score arrays and event trees.
// No callback may remove a city during an active manager traversal.
enum class Step {
    trade, district_values, terrain, city_plots, food_curve, defenders, best_units
};

struct CityBuild {
    CityManager& manager;
    Id id;
    Int priority = 2, threat = -1;
    bool under_attack = false, done_off_turn = false;
    Int power_surplus_q8 = 0, default_value_q8 = 0;
    std::vector<Handle> contracts{};
    Handle working{};
    std::vector<Id> trees = std::vector<Id>(6, none);
    std::string production_event{}, district_event{}, threat_event{};
    std::string improvement_event{}, wonder_event{};
    Int best_improvement = -1;
    std::vector<PlotEvaluation> plots{};
    CityEvaluationJob evaluation{};
    std::vector<Int> current_q8{}, base_q8{}, working_yields{}, all_yields{}, cached_units_q8{};
    // The first plot evaluation supplies these arrays. Empty means unavailable.
    std::vector<Int> units_q8{}, buildings_q8{}, projects_q8{};
    std::vector<Efficiency> efficiencies{};
    const CityYields* yields = nullptr;
    const CityPurchase* purchase = nullptr;
    // Shared with the host's worker input provider. In collection order.
    std::span<WorkerYield> focus{};
    Int food = 0;

    Record& city() const;
    [[nodiscard]] bool HasAnalyzedSurroundings() const;
    void CalculateYields();
    Status DoOffTurn(CheckTime);
    void DoTurnActivate(Int at_priority, bool first, Random&);
    bool DoTurn(Int at_priority);
    void DoTurnDeactivate(Int at_priority);
    bool ReceiveContract(const Handle&);
    void UpdateWorkingContract();
    [[nodiscard]] bool IsUnderThreat() const;
    [[nodiscard]] bool DefensiveBuildsOnly() const;
    void CheckGrowth();
    [[nodiscard]] Int UnitValue(Int unit) const;
    [[nodiscard]] Int BuildingValue(Int building, const Map::Plot*) const;
    [[nodiscard]] Int DistrictValue(Int district, const Map::Plot*) const;
    [[nodiscard]] Int ProjectValue(Int project) const;
    void UpdateBuildQueueForThreat();
    void CheckForThreat();
    void CheckForUnitOrBuilding();
    void CheckForDistrict(Random&);
    [[nodiscard]] Int GetBestImprovementToMake() const;
    [[nodiscard]] const Map::Plot* GetBestLocationFor(Int improvement, Int resource, bool check_resource) const;
    [[nodiscard]] Int ImprovementValue(Int improvement, const Map::Plot*) const;
    void CheckForImprovement();
    void CheckForWonder();
    [[nodiscard]] bool IsValidReservation(const Reservation&) const;
    [[nodiscard]] Int GetBestDistrict(PlotCoord&, Random&) const;
    [[nodiscard]] Int GetBestBuilding(Int& value, bool production, bool defense) const;
    [[nodiscard]] Int GetBestUnit(Int& value, bool production, bool defense) const;
    [[nodiscard]] Int GetBestProject(Int& value) const;
    [[nodiscard]] Int GetBestUnitToBuild(Int domain) const;
    bool BuildBuilding(Int building, Int value, PlotCoord location = initialization::invalid);
    bool BuildUnit(Int unit, Int value);
    bool BuildProject(Int project, Int value);
    void QueueNextBuild();

};

[[nodiscard]] Int GetBestFormationFor(const CityBuildQueue&, Int unit);

struct EconomicAI {
    Int balance_q8 = 0;
    std::vector<Int> savings_q8{0, 0, 0, 0};
    bool TryPurchaseUnit(CityManager&, const Record* limit, Int unit, Int formation);

};

struct CityManager {
    city_transfer::Roster& roster;
    CityOperationManager operations{roster.player.world.cities.grants.game.processor, roster.player.owner};
    std::vector<Unit> units{};
    std::vector<Building> buildings{};
    EconomicAI economy{};
    Int task_bias = 80;
    std::vector<std::optional<Int>> district_hp{};
    bool war_footing = false, yields_calculated = false;
    bool tech_ready = false, policy_ready = false, diplomacy_ready = false;
    std::map<Id, CityBuild> builds{};
    // Bind inputs whenever a new city appears in the live player store.
    std::function<void(CityBuild&)> configure{};
    std::function<void(Step, CityBuild&)> run{};
    std::function<Int(CityBuild&)> calculate_threat{};
    std::function<bool(Id)> tree_exists{};
    std::function<bool(const Map::Plot*, Int improvement, Int owner, bool)> can_improve{};
    std::function<bool(Int building, bool)> anyone_building{};
    std::function<DefenseOperation*(Id, PlotCoord, bool)> start_defense{};
    std::function<std::optional<Int>(const Record&)> city_value{};
    std::function<void(Id tree, Int value_q8, Int priority)> assign_defense{};
    std::function<Id(CityBuild&, const std::string&, Int priority)> create_tree{};
    std::function<void(Id, const Trigger&)> assign_trigger{};
    std::function<void(Id event, WorkerCityID)> report{};
    std::function<void(CityEvaluationJob&)> submit{};
    CheckTime check_time = [] { return Status::more; };

    enum class Initialization : Int { uninitialized, initializing, initialized };
    Initialization init_state = Initialization::uninitialized;
    std::shared_ptr<void> receiver_lifetime = std::make_shared<int>();
    std::array<std::function<void()>, 5> disconnect{};
    ~CityManager();
    void Initialize(AIControl&);
    CityBuild& state(Id);
    std::vector<CityBuild*> ordered();
    bool StartTurn(Int priority);
    [[nodiscard]] bool IsDoneOffTurn() const;
    Status DoOffTurn(CheckTime);
    void DoTurnActivate(Int priority, bool first, Random&);
    bool DoTurn(Int priority);
    void DoTurnDeactivate(Int priority);

};

} // namespace c6::ai_cities
