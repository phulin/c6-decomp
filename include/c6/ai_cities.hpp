#pragma once

#include "c6/city_transfer.hpp"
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

#if 0 // XP2 scaffold
// GameCore::AI::CityEvaluationJob
public:
    // XP2 declaration 0x1fe6ae0
    virtual ~CityEvaluationJob();  // virtual slot 0
    // XP2 declaration 0x1fd3bb0
    CityEvaluationJob();
    // XP2 declaration 0x1fd3be0
    void Initialize(Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1, 0> > & evaluations);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::AI::Control::Contract
public:
    // XP2 declaration 0x2018960
    // XP2 declaration 0x2018ac0
    virtual ~Contract();  // virtual slot 0
    // XP2 declaration 0x200dbd0
    virtual void InitializePostLoad();  // virtual slot 2
    // XP2 declaration 0x200f460
    bool Execute<GameCore::AI::CityBuild>(GameCore::AI::CityBuild & controller);
    // XP2 declaration 0x200e970
    bool Execute<GameCore::AI::CultureAi>(GameCore::AI::CultureAi & controller);
    // XP2 declaration 0x200e980
    bool Execute<GameCore::AI::Diplomatic>(GameCore::AI::Diplomatic & controller);
    // XP2 declaration 0x200f470
    bool Execute<GameCore::AI::Economic>(GameCore::AI::Economic & controller);
    // XP2 declaration 0x200f480
    bool Execute<GameCore::AI::Religious>(GameCore::AI::Religious & controller);
    // XP2 declaration 0x200e990
    bool Execute<GameCore::AI::Research>(GameCore::AI::Research & controller);
    // XP2 declaration 0x200e6c0
    virtual bool Execute(GameCore::AI::CityBuild & controller);  // virtual slot 3
    // XP2 declaration 0x200e5c0
    virtual bool Execute(GameCore::AI::CultureAi & controller);  // virtual slot 4
    // XP2 declaration 0x200e5d0
    virtual bool Execute(GameCore::AI::Diplomatic & controller);  // virtual slot 5
    // XP2 declaration 0x200e6d0
    virtual bool Execute(GameCore::AI::Economic & controller);  // virtual slot 6
    // XP2 declaration 0x200e6e0
    virtual bool Execute(GameCore::AI::Religious & controller);  // virtual slot 7
    // XP2 declaration 0x200e5e0
    virtual bool Execute(GameCore::AI::Research & controller);  // virtual slot 8
    // XP2 declaration 0x200f490
    bool Update<GameCore::AI::CityBuild>(const GameCore::AI::CityBuild & controller);
    // XP2 declaration 0x200e9a0
    bool Update<GameCore::AI::CultureAi>(const GameCore::AI::CultureAi & controller);
    // XP2 declaration 0x200e9b0
    bool Update<GameCore::AI::Diplomatic>(const GameCore::AI::Diplomatic & controller);
    // XP2 declaration 0x200f4a0
    bool Update<GameCore::AI::Economic>(const GameCore::AI::Economic & controller);
    // XP2 declaration 0x200f4b0
    bool Update<GameCore::AI::Religious>(const GameCore::AI::Religious & controller);
    // XP2 declaration 0x200e9c0
    bool Update<GameCore::AI::Research>(const GameCore::AI::Research & controller);
    // XP2 declaration 0x200e6f0
    virtual bool Update(const GameCore::AI::CityBuild & controller);  // virtual slot 9
    // XP2 declaration 0x200e5f0
    virtual bool Update(const GameCore::AI::CultureAi & controller);  // virtual slot 10
    // XP2 declaration 0x200e600
    virtual bool Update(const GameCore::AI::Diplomatic & controller);  // virtual slot 11
    // XP2 declaration 0x200e700
    virtual bool Update(const GameCore::AI::Economic & controller);  // virtual slot 12
    // XP2 declaration 0x200e710
    virtual bool Update(const GameCore::AI::Religious & controller);  // virtual slot 13
    // XP2 declaration 0x200e610
    virtual bool Update(const GameCore::AI::Research & controller);  // virtual slot 14
    // XP2 declaration 0x200f4c0
    bool Validate<GameCore::AI::CityBuild>(const GameCore::AI::CityBuild & controller) const;
    // XP2 declaration 0x200e9d0
    bool Validate<GameCore::AI::CultureAi>(const GameCore::AI::CultureAi & controller) const;
    // XP2 declaration 0x200e9e0
    bool Validate<GameCore::AI::Diplomatic>(const GameCore::AI::Diplomatic & controller) const;
    // XP2 declaration 0x200f4d0
    bool Validate<GameCore::AI::Economic>(const GameCore::AI::Economic & controller) const;
    // XP2 declaration 0x200f4e0
    bool Validate<GameCore::AI::Religious>(const GameCore::AI::Religious & controller) const;
    // XP2 declaration 0x200e9f0
    bool Validate<GameCore::AI::Research>(const GameCore::AI::Research & controller) const;
    // XP2 declaration 0x200e720
    virtual bool Validate(const GameCore::AI::CityBuild & controller) const;  // virtual slot 15
    // XP2 declaration 0x200e620
    virtual bool Validate(const GameCore::AI::CultureAi & controller) const;  // virtual slot 16
    // XP2 declaration 0x200e630
    virtual bool Validate(const GameCore::AI::Diplomatic & controller) const;  // virtual slot 17
    // XP2 declaration 0x200e730
    virtual bool Validate(const GameCore::AI::Economic & controller) const;  // virtual slot 18
    // XP2 declaration 0x200e740
    virtual bool Validate(const GameCore::AI::Religious & controller) const;  // virtual slot 19
    // XP2 declaration 0x200e640
    virtual bool Validate(const GameCore::AI::Research & controller) const;  // virtual slot 20
    // XP2 declaration 0x200f4f0
    void LogContract<GameCore::AI::CityBuild>(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const;
    // XP2 declaration 0x200ea00
    void LogContract<GameCore::AI::Research>(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const;
    // XP2 declaration 0x20a8da0
    void LogContract<GameCore::AI::Economic>(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Economic & controller) const;
    // XP2 declaration 0x217a5c0
    void LogContract<GameCore::AI::Religious>(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Religious & controller) const;
    // XP2 declaration 0x200e750
    virtual void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const;  // virtual slot 21
    // XP2 declaration 0x200e650
    virtual void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const;  // virtual slot 22
    // XP2 declaration 0x200dca0
    GameCore::IDType GetId() const;
    // XP2 declaration 0x200dc60
    GameCore::IDType GetOwner() const;
    // XP2 declaration 0x1fe48c0
    c6::ai_cities::Contract::ContractProgress GetProgress() const;
    // XP2 declaration 0x1fe5790
    int GetPriority() const;
    // XP2 declaration 0x1fe48e0
    GameCore::FixedPoint GetPresentValue() const;
    // XP2 declaration 0x200dcf0
    int GetTimeLimit() const;
    // XP2 declaration 0x2702bf0
    void SetTimeLimit(int limit);
    // XP2 declaration 0x2019140
    void Claim(GameCore::IDType owner);
    // No separate body
    void SubmitContract(GameCore::IDType);
    // XP2 declaration 0x2021200
    void SubmitContract();
    // XP2 declaration 0x200df40
    void CompleteContract();
    // XP2 declaration 0x2021310
    void MarkContractAccepted();
    // No separate body
    void InvalidateContract();
    // XP2 declaration 0x26db260
    int TimeEstimate() const;
    // No separate body
    bool operator<(const GameCore::AI::Control::Contract &) const;
    // XP2 declaration 0x201cd30
    FAutoArchive & GetAutoArchive();
protected:
    // XP2 declaration 0x20185c0
    Contract();
    // XP2 declaration 0x2018ae0
    GameCore::AI::Control::Handle InitializeBase(GameCore::PlayerTypes player, GameCore::IDType systemOwner, int priority);
    // XP2 declaration 0x200dc40
    void SetStatus(c6::ai_cities::Contract::ContractProgress status);
    // XP2 declaration 0x200dc00
    void SetPresentValue(GameCore::FixedPoint value);
    // XP2 declaration 0x200dcc0
    void SetEstimate(int estimate);
    // XP2 declaration 0x200d8d0
    GameCore::PlayerTypes GetPlayer() const;
    // XP2 declaration 0x2018bd0
    const char * GetStatusString(c6::ai_cities::Contract::ContractProgress progress) const;
    // XP2 declaration 0x2018be0
    virtual void Read(Serialization::IStream & stream);  // virtual slot 23
    // XP2 declaration 0x2018cc0
    virtual void Write(Serialization::OStream & stream) const;  // virtual slot 24
private:
    // XP2 declaration 0x2018b80
    void InitArchive();
    // XP2 declaration 0x2018e00
    void AddHandle();
    // XP2 declaration 0x2018e20
    bool RemoveHandle();
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::AI::CityBuild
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
    // XP2 declaration 0x1fd8a70
    GameCore::FixedPoint YieldAdvantage(GameCore::YieldTypes yield, bool fullPotential) const;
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
    // No separate body
    GameCore::FixedPoint GetPowerSurplus() const;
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
    // XP2 declaration 0x21d52e0
    int GetCityThreat() const;
    // XP2 declaration 0x1fdf2d0
    GameCore::ImprovementTypes GetBestImprovementFor(const GameCore::PlotCoord & plot, const GameCore::Unit::Instance * builder, bool canBuildNow) const;
    // No separate body
    const GameCore::PlotCoord & GetBestPlotToClear() const;
    // XP2 declaration 0x20a8e40
    const GameCore::PlotCoord & GetBestPlotToBuy() const;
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
    void GetBestImprovements(int numBestImprovements, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & buildUnitHash, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & unitStartingIndex, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & locations, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & improvementHashes, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const;
    // XP2 declaration 0x1fdfed0
    void GetBestQueueItems(uint numItems, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & itemHashes, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const;
    // No separate body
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
    // No separate body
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
    // XP2 declaration 0x1fdb870
    void CalculateDefendersNeeded();
    // XP2 declaration 0x1fd8e00
    void AnalyzeTerrain();
    // XP2 declaration 0x1fdda00
    void CalculateDistrictValues();
    // XP2 declaration 0x1fddef0
    void AnalyzeCityPlots();
    // XP2 declaration 0x1fde140
    void CalculateFoodCurve();
    // XP2 declaration 0x1fd7ec0
    void ReconsiderDistrictConstruction(GameCore::DistrictTypes district);
    // XP2 declaration 0x1fd7f60
    void ReconsiderWonderConstruction(GameCore::City::Instance * city, GameCore::BuildingTypes building);
    // XP2 declaration 0x1fdd340
    GameCore::AI::Control::ControlPriority CalculateIsUnderThreat();
    // XP2 declaration 0x1fd3360
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x1fd2fb0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x1fd9060
    void LogAnalyzedPlots();
#endif // XP2 scaffold
};

[[nodiscard]] Int GetBestFormationFor(const CityBuildQueue&, Int unit);

struct EconomicAI {
    Int balance_q8 = 0;
    std::vector<Int> savings_q8{0, 0, 0, 0};
    bool TryPurchaseUnit(CityManager&, const Record* limit, Int unit, Int formation);

#if 0 // XP2 scaffold
// GameCore::AI::Economic
public:
    // XP2 declaration 0x20a34b0
    EconomicAI();
    // XP2 declaration 0x20a3b80
    ~EconomicAI();
    // XP2 declaration 0x20a3c80
    bool Initialize(GameCore::Player::Instance * player);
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
    // XP2 declaration 0x2127f70
    GameCore::FixedPoint YieldBonus(GameCore::YieldTypes yield) const;
    // No separate body
    const GameCore::AI::Trade::Player & GetTradeManager() const;
    // XP2 declaration 0x20a5a90
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x20a47a0
    bool TryPurchasePlot(const GameCore::PlotCoord & location);
    // XP2 declaration 0x20a5050
    bool TryPurchaseBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building);
    // XP2 declaration 0x20a5450
    bool TryUpgradeUnit(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x20a5770
    bool CanPurchasePlot(const GameCore::PlotCoord & location) const;
    // XP2 declaration 0x20a5850
    bool CanAfford(GameCore::FixedPoint cost, c6::ai_cities::EconomicAI::SAVINGS_TYPE savings, GameCore::FixedPoint maxSlushFundPercentage) const;
    // XP2 declaration 0x20a5920
    void Spend(GameCore::FixedPoint cost, c6::ai_cities::EconomicAI::SAVINGS_TYPE savings);
    // XP2 declaration 0x20a5a60
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x20a5a70
    void UnlockNewTradeRoute(GameCore::RouteTypes route);
private:
    // XP2 declaration 0x20a3f70
    void InitArchive();
    // XP2 declaration 0x20a3fe0
    void InitializeSignals();
    // XP2 declaration 0x20a7440
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x20a7470
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x20a7050
    void DestroyUnitsForMaintenance(GameCore::FixedPoint maintenanceNeeded);
    // XP2 declaration 0x20a3260
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x20a3110
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x20a6470
    void PurchaseGreatPeople();
    // XP2 declaration 0x20a69f0
    void PurchasePlots();
    // XP2 declaration 0x20a6d80
    void PayOffTribes();
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::AI::CityManager
public:
    // XP2 declaration 0x1fcf640
    CityManager(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x1fcf700
    ~CityManager();
    // XP2 declaration 0x1fcfe00
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x1fcfe90
    void Uninitialize();
    // No separate body
    GameCore::AI::InitializationState GetState() const;
    // XP2 declaration 0x1fd0700
    bool IsInitialized() const;
    // XP2 declaration 0x1fcff20
    GameCore::AI::CityBuild * Create();
    // XP2 declaration 0x1fcff70
    GameCore::AI::CityBuild * Find(GameCore::IDType id);
    // XP2 declaration 0x1fcff80
    void Destroy(GameCore::AI::CityBuild * ai);
    // XP2 declaration 0x1fcf5a0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x1fcf530
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x1fd0030
    static FAutoArchive * CreateCityBuildAi(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x1fd00c0
    static bool DestroyCityBuildAi(FAutoArchiveHeader & destroyArchive);
#endif // XP2 scaffold
};

} // namespace c6::ai_cities
