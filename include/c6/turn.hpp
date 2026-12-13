#pragma once

#include "c6/blocking.hpp"
#include "c6/combat.hpp"
#include "c6/map_turn.hpp"
#include "c6/movement.hpp"
#include "c6/skip_turn.hpp"
#include "c6/random.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace c6 {

namespace capabilities { class Manager; }
namespace unit_lifetime { struct Manager; }

struct PlayerTurn {
    bool valid = false;
    bool alive = false;
    bool human = false;
    bool major = false;
    bool simultaneous = false;

    bool active = false;
    bool needs_activation = false;
    bool needs_activation_event = false;
    bool first_activation = false;
    bool automation_processed = false;
    bool turn_complete = false;
    bool game_turn_complete = false;
    std::uint32_t phase_updates = 0;
    std::uint32_t turn_updates = 0;
    std::uint32_t ai_updates = 0;
    std::int32_t blocking_state = 0;

    [[nodiscard]] bool IsAlive() const noexcept;
    [[nodiscard]] bool NeedsTurnActivate() const noexcept;
    [[nodiscard]] bool IsTurnActive() const noexcept;
    [[nodiscard]] bool CanUnreadyTurn(std::uint32_t mode, bool processing) const noexcept;
    [[nodiscard]] bool IsSimultaneousTurns(std::uint32_t mode) const noexcept;
    [[nodiscard]] bool NeedsSimultaneousActivate(bool simultaneous_turns) const noexcept;
    [[nodiscard]] bool NeedsSequentialActivate(bool simultaneous_turns) const noexcept;
    [[nodiscard]] bool NeedsTurnActivateUpdate() const noexcept;
    [[nodiscard]] bool IsTurnActiveComplete() const noexcept;
    [[nodiscard]] bool IsTurnActiveAndUpdated() const noexcept;
    [[nodiscard]] bool PreviouslyActiveThisTurn() const noexcept;
    [[nodiscard]] bool IsTurnComplete() const noexcept;
    [[nodiscard]] bool IsGameTurnComplete() const noexcept;
    bool SetGameTurnComplete(bool complete) noexcept;
    [[nodiscard]] bool HasProcessedAutomation() const noexcept;
    void SetNeedsTurnActivate(bool value) noexcept;
    [[nodiscard]] std::uint32_t GetPhaseUpdateCount() const noexcept;
    [[nodiscard]] std::uint32_t GetTurnUpdateCount() const noexcept;
    [[nodiscard]] std::uint32_t GetAITurnUpdateCount() const noexcept;
    bool operator==(const PlayerTurn&) const = default;
};

// Player-scoped dependencies of the turn manager. Each step is a
// synchronous call. In particular, cities and units here are player managers,
// separate from the subsequent visits to individual objects.
enum class ActivationStep {
    begin_signal, research, tax, deals, culture, religion, great_people_points,
    influence, quests, diplomacy, cities, heroes, congress, espionage,
    reset_resource_consumption, resources, units, governors, trade, stats, log_stats,
    eras, forced_unit_rebase, improvement_captures, resource_maintenance,
    resource_notifications, trade_capacity_notification, end_signal,
    activation_signal, update_influence_map,
    begin_ai_turn, ai_turn, record_visibility, deactivate_ai_control,
    deactivate_cities, deactivate_resources, end_units, end_cities, end_culture
};

struct ActivationCity {
    std::int32_t owner;
    std::int32_t transfer_player;
    std::int32_t just_conquered_from = -1;
    std::int32_t just_rebelled_from = -1;

    [[nodiscard]] std::int32_t GetJustConqueredFrom() const noexcept;
    [[nodiscard]] std::int32_t GetJustRebelledFrom() const noexcept;
    void SetJustConqueredFrom(std::int32_t from) noexcept;
    void SetJustRebelledFrom(std::int32_t from) noexcept;
};

struct ActivationEffects : movement::Reporter {
    using Id = std::uint32_t;

    virtual void Run(ActivationStep) = 0;
    virtual void CalculateScore(bool) = 0;
    virtual void ActivateAIControl(bool) = 0;

    // Supply live container order. Retain the current object during its visit
    // and the visited prefix of each order. Formation order must stay stable.
    virtual std::span<const Id> CityOrder() const = 0;
    virtual ActivationCity* FindCity(Id) = 0;
    virtual void ActivateCity(Id) = 0;
    virtual void TransferCityByCulturalIdentity(Id, std::int32_t target) = 0;
    virtual std::span<const Id> UnitOrder() const = 0;
    virtual void TurnStartCheck(Id) = 0;
    virtual void CheckPromoteNotification(Id) = 0;
    virtual bool& ProcessedTurn(Id) = 0;
    virtual void ReportAttacksRemaining(Id, std::int32_t value) = 0;
    virtual void ReportProcessedTurn(Id) = 0;
    virtual std::span<const Id> FormationOrder() const = 0;
};

struct PlayerUpkeep;
struct CityBuildQueue;

struct PlayerCities {
    const PlayerTurn& owner;
    // Resolved queues in live city container order.
    std::span<CityBuildQueue* const> queues;
    static void DoTurnActivate(std::int32_t player) noexcept;
    void RemoveUnassignedProductionOverflow();
    void DoSetTurnComplete(std::uint32_t reason);
};

struct TurnDistrict;

struct CityEndEffects {
    using Id = std::uint32_t;

    virtual ~CityEndEffects() = default;
    virtual void StartDestroy(Id city, std::int32_t directive) = 0;
    virtual std::span<const Id> DistrictOrder(Id city) const = 0;
    virtual TurnDistrict* FindDistrict(std::int32_t owner, Id district) = 0;
    virtual void SignalBesieged(Id city) = 0;
    virtual void NotifyBesieged(std::int32_t owner, Id city, std::uint32_t type) = 0;
    virtual std::int32_t GarrisonHeal() const = 0;
    virtual bool IsMajor(std::int32_t player) const = 0;
    virtual bool CanRaze(Id district, std::int32_t player) const = 0;
    virtual void ReportDamage(Id district, std::uint32_t defense, std::int32_t current,
                              std::int32_t previous) = 0;
};

struct TurnDistrict {
    static constexpr std::uint32_t garrison = 0x5e97d629, outer = 0x6da56a3d;
    std::uint32_t id;
    // Live district damage storage shared with the combat manager.
    std::int32_t& garrison_damage;
    std::int32_t& outer_damage;
    bool besieged = false;
    bool city_center = false;
    bool contaminated = false;
    bool pillaged = false;
    std::int32_t garrison_max = 0, outer_max = 0;
    std::int32_t last_turn_damaged = -1;

    [[nodiscard]] std::int32_t GetDamage(std::uint32_t defense) const noexcept;
    void SetDamage(std::uint32_t defense, std::int32_t value, CityEndEffects& effects);
    void SetLastTurnDamaged(std::int32_t turn) noexcept;
    void ChangeDamage(std::uint32_t defense, std::int32_t delta, std::int32_t attacker,
                      std::int32_t turn, CityEndEffects& effects);
};

struct CityEndTurn {
    ActivationEffects& roster;
    CityEndEffects& effects;
    void CheckUnhandledCityDecisions(const PlayerTurn& owner);
    void DoTurnDeactivate(const PlayerTurn& owner);
    void Heal(std::uint32_t city, const ActivationCity& record, std::int32_t turn);
    void DoEndTurn(std::int32_t turn);
};

struct UnitEndPlot {
    std::int32_t index;
    bool water = false;
    std::int32_t fallout_turns = 0;
    std::optional<std::int32_t> fallout_turn{}; // plot property 0x170a779f
};

// Borrow the same movement, combat and operation records used during play.
// The host refreshes the plot and resolved healing inputs when the unit moves.
struct TurnUnit {
    movement::Unit& movement;
    combat::MeleeUnit& health;
    skip_turn::Operations& operations;
    combat::HealingContext healing{};
    UnitEndPlot* plot = nullptr;
    PlotCoord location{-9999, -9999};
    std::int32_t type = -1, hero_class = -1;
    bool human = false;
    std::int32_t fallout_resistance = 0, water_resistance = 0;
    std::optional<std::int32_t> lifespan{};       // 0xb16c65f9
    std::optional<std::int32_t>& movement_plot = movement.movement_plot;

    std::int32_t ranged_modifier = 0;
    std::int32_t hero_strength_per_turn = 0; // 0xa5429035
    bool hero_fortify = false; // 0xe222b493
    void ChangeCombatStrengthModifier(std::int32_t amount);
    void ChangeRangedStrengthModifier(std::int32_t amount);

    [[nodiscard]] bool IsDelayedDeath() const noexcept;
    [[nodiscard]] std::uint32_t GetActivityType() const noexcept;
    [[nodiscard]] bool IsAutomated() const noexcept;
    [[nodiscard]] std::int32_t GetWMDFalloutResistance() const noexcept;
    [[nodiscard]] std::int32_t GetWaterDamageResistance() const noexcept;
    void SetEligibleToHeal(bool eligible) noexcept;
    void Heal(combat::HealthEffects& effects);
};

enum class UnitLoss { fallout, water, expired, hero_expired };

struct UnitLossNotification {
    movement::Id unit;
    UnitLoss cause;
    std::uint32_t type;
    std::int32_t owner;
    PlotCoord location;
    std::optional<std::int32_t> hero_class{};
};

struct UnitEndEffects : combat::HealthEffects {
    using Id = movement::Id;

    virtual std::int32_t WaterDamage() const = 0;
    virtual std::int32_t FalloutDamage() const = 0;
    virtual TurnUnit& FindUnit(Id id) = 0;
    virtual void ReportUnit(Id id, std::uint32_t type, std::optional<std::int32_t> value = {}) = 0;
    virtual void NotifyLoss(UnitLossNotification notification) = 0;
    virtual void SignalProperty(Id id, std::uint32_t key) = 0;
    virtual void UnitTakeMovementDamage(Id id, std::int32_t plot) = 0;
    virtual void EndHeroTurn(Id id) = 0;
    virtual void ReportActivity(Id id, std::uint32_t activity) = 0;
    virtual void Destroy(Id id) = 0;
};

struct UnitStart;
struct ImprovementCapture;

struct PlayerHeroes {
    static void DoTurn() noexcept;
};

namespace city_transfer { struct Player; }
namespace eras { struct PlayerEras; struct GameEras; }
namespace quests { struct Manager; }
struct AIControl;

namespace world { struct Fallout; }
namespace heroes { struct Manager; }
namespace improvement_entry { struct Rules; }
namespace diplomacy { struct DiplomaticRelations; struct DiplomacyRules; }
namespace gossip { struct Manager; }

struct PlayerTurnManager {
    movement::Player& player;
    ActivationEffects& effects;
    // Without a binding all player-manager calls go to the external provider.
    PlayerUpkeep* upkeep = nullptr;
    CityEndEffects* city_end = nullptr;
    UnitEndEffects* unit_end = nullptr;
    UnitStart* unit_start = nullptr;
    PlayerCities* completion_cities = nullptr;
    ImprovementCapture* improvements = nullptr;
    eras::PlayerEras* player_eras = nullptr;
    AIControl* ai_control = nullptr;
    Random* gameplay = nullptr; // Scheduler supplies the world stream when bound.
    city_transfer::Player* city_transfers = nullptr;
    const heroes::Manager* hero_manager = nullptr;
    improvement_entry::Rules* entry = nullptr;
    gossip::Manager* gossip = nullptr; // Uses upkeep->diplomacy on major deactivation.
    Random& Gameplay() const;
    PlayerTurnManager(movement::Player& owner, ActivationEffects& effects,
                      PlayerUpkeep* upkeep = nullptr) noexcept;
    static PlayerTurnManager Initialize(movement::Player& owner, ActivationEffects& effects);
    void Uninitialize() noexcept;
    void Reset() noexcept;

    [[nodiscard]] bool IsBarbarian() const noexcept;
    void SetAttacksRemaining(movement::Id unit, std::int32_t value);
    void RestoreAttacksRemaining(movement::Id unit);
    void SetProcessedTurn(movement::Id unit, bool processed);
    void UpdateInfluenceMap();
    void DoTurnActivate(bool first, const std::function<void()>& on_activation = {});
    [[nodiscard]] bool IsMajor() const noexcept;
    void DoBeginTurn();
    void DoTurn(const PlayerTurn& owner);
    void DoTurnDeactivate(const PlayerTurn& owner);
    void SetActivityType(TurnUnit& unit, std::uint32_t activity, UnitEndEffects& end);
    void UnitsDoEndTurn(std::int32_t turn, UnitEndEffects& end, const world::Fallout* fallout = nullptr);
    void DoEndTurn(std::int32_t turn, const world::Fallout* fallout = nullptr);
    void DoSetTurnComplete(PlayerCities& cities, std::uint32_t reason);

#if 0 // XP2 scaffold
// GameCore::Player::TurnManager
public:
    // XP2 declaration 0x2ba0b20
    ~PlayerTurnManager();
#endif // XP2 scaffold
};

struct TurnReport {
    enum class Type : std::uint32_t {
        local_active = 0x11c07b90, local_inactive = 0x6e63a083,
        other_active = 0xd7b3572b, other_inactive = 0xf16721cf,
        activated = 0x8953f126, deactivated = 0x6c4dc5c4, paused_completion = 0xa7b85261,
        local_unready = 0x1100e2cb, other_unready = 0x24e93f28
    };
    Type type;
    std::int32_t player;
    bool first = false;
    std::uint32_t subtype = 0;
    bool operator==(const TurnReport&) const = default;
};

namespace congress { struct Manager; }
namespace climate { struct Manager; }
namespace random_events { struct Manager; }

namespace world {

struct PlayerReligion {
    Id pantheon = -1;
    std::int32_t faith_q8 = 0;

    [[nodiscard]] Id GetPantheon() const noexcept;
    [[nodiscard]] bool HasCreatedPantheon() const noexcept;
    [[nodiscard]] std::int32_t GetFaithBalance() const noexcept;
};

struct Religion {
    std::array<PlayerReligion, 64> players{};
    Id pantheon_player = -1;

    void DoTurn(std::span<const Id> alive_majors);
    [[nodiscard]] bool CanFoundPantheonThisTurn(Id player) const noexcept;
};

struct Quest {
    Id state;
    Id client;
    Id actor;
    Id type;
    Id id;
    std::int32_t started;
    std::int32_t completed;
    Id primary;
    Id secondary;
    bool operator==(const Quest&) const = default;
};

struct Quests {
    std::vector<Quest> current;
    std::vector<Quest> completed;

    void CleanupFinishedQuests();
    void DoTurn();
};

struct PossibleEvent {
    Id type = -1;
    Id severity = -1;
    Id river = -1;
    Id volcano = -1;
    Id feature = -1;
    Id plot = -1;
    bool operator==(const PossibleEvent&) const = default;
};

struct WeightedIndex {
    Id index;
    std::int32_t weight;
};

struct EventChoices {
    std::vector<PossibleEvent> events;
    std::vector<WeightedIndex> weights;

    [[nodiscard]] std::int32_t GetTotalWeight() const noexcept;
    [[nodiscard]] Id ChooseByWeight(Random& gameplay) const noexcept;
    [[nodiscard]] PossibleEvent ChooseEvent(Random& gameplay) const;
};

enum class Step {
    climate, temp_routes_cleared, initialize_timeline, check_lapsed_claims,
    continue_events, climate_notifications, update_fallout, update_reactor_status,
    diplomatic_relations, eras, emergency, recalculate_values, heroes
};

struct Effects {
    virtual ~Effects() = default;
    virtual void Run(Step) = 0;
    virtual std::uint32_t MapComponentCount() const = 0;
    virtual void MapComponentTurn(std::uint32_t index) = 0;
    virtual void CheckGuarantees(Id era, Id player) = 0;
    virtual std::span<const Id> AliveMajors() const = 0;

    virtual std::optional<std::int32_t> PercentVolcanoesActive(Id realism) const = 0;
    virtual void ReportVolcano(Id plot, bool flag) = 0;
    virtual bool IsRevealed(Id player, Id plot) const = 0;
    virtual void NotifyVolcano(Id player, Id plot, std::uint32_t type) = 0;
    virtual void CompilePossibleEvents(Id realism, EventChoices& choices) = 0;
    virtual void LogPossibleEvents(Id realism) = 0;
    virtual void ApplyEvent(const PossibleEvent&) = 0;

    virtual std::int32_t DiplomaticFavorPerTurnQ8(Id player, bool detailed) const = 0;
    virtual void ChangeDiplomaticFavor(Id player, std::int32_t amount, Id reason) = 0;
    virtual bool HasDiscussions() const = 0;
};

struct RandomEvents {
    bool enabled = false;
    Id realism = -1;
    Id configured_realism = -1;
    std::int32_t game_start = 1;
    std::int32_t game_end = 0;
    std::int32_t start_turn = 1;
    // Resolved game-speed increments. Empty if configuration or speed is absent.
    std::vector<std::optional<std::int32_t>> speed_turns;
    Volcanoes volcanoes;
    EventChoices choices;
    random_events::Manager* manager = nullptr;
    const capabilities::Manager* capabilities = nullptr;

    [[nodiscard]] Id GetRealism() const noexcept;
    [[nodiscard]] std::int32_t GetExpectedGameTurns() const noexcept;
    bool ChangeVolcanoStatus(Id setting, std::int32_t turn, Random& gameplay, Effects& effects);
    void DoTurn(std::int32_t turn, Random& gameplay, Effects& effects);
};

struct TurnSegments {
    // The host supplies Types::GetIndex results and the live disabled flags.
    std::map<std::uint32_t, Id> indices;
    std::vector<bool> disabled;

    bool operator==(const TurnSegments&) const = default;
    [[nodiscard]] Id HashToIndex(std::uint32_t hash) const;
    [[nodiscard]] std::uint32_t IndexToHash(std::uint32_t index) const;
    void WriteIndexToHash(std::ostream&, std::uint32_t index) const;
    std::ostream& WriteSegment(std::ostream&, std::uint32_t index) const;
    std::istream& ReadSegment(std::istream&, std::uint32_t& index) const;
    bool WriteIndexHashArray(std::ostream&) const;
    bool ReadIndexHashArray(std::istream&);
    std::ostream& Write(std::ostream&) const;
    std::istream& Read(std::istream&);
    void SetTurnSegmentDisabled(std::uint32_t type, bool value);
    [[nodiscard]] bool IsTurnSegmentDisabled(std::uint32_t type) const;
};

struct Congress {
    static constexpr std::uint32_t regular = 0xb52a667bu;
    static constexpr std::uint32_t special = 0x2c2337c1u;
    static constexpr std::uint32_t resolution = 0xd74f83e5u;

    bool enabled = false;
    Id era = -1;
    Id initial_era = -1;
    std::int32_t turns_between_sessions = 0;
    std::int32_t session_counter = 0;
    std::int32_t elapsed = 0;
    TurnSegments segments;
    congress::Manager* manager = nullptr;
    const capabilities::Manager* capabilities = nullptr;

    const diplomacy::DiplomacyRules* diplomacy_rules = nullptr;

    [[nodiscard]] std::int32_t SessionInterval() const;
    void AwardFavor(Effects& effects);
    void DoTurn(Effects& effects);
};

} // namespace world

namespace great_people { struct GreatPeople; }
namespace trade { struct Manager; }
namespace monopolies { struct Manager; }

namespace initialization { struct Initializer; }

struct WorldTurnManager {
    Random& gameplay;
    world::Effects& effects;
    // Temporary routes are opaque handles in stock container order.
    std::vector<world::Id> temp_routes{};
    bool timeline_initialized = false;
    world::Religion religion{};
    world::Quests quests{};
    world::RandomEvents random_events{};
    world::Congress congress{};
    great_people::GreatPeople* great_people = nullptr;
    trade::Manager* trade = nullptr;
    eras::GameEras* game_eras = nullptr;
    quests::Manager* quest_manager = nullptr;
    climate::Manager* climate_manager = nullptr;
    world::Fallout* fallout = nullptr;
    diplomacy::DiplomaticRelations* relations = nullptr;

    // Slots follow the host's live component collection.
    template<class T> struct MapSlot {
        std::uint32_t index = 0;
        T* manager = nullptr;
    };
    MapSlot<map_turn::FeatureManager> features{};
    MapSlot<map_turn::RiverManager> rivers{};
    monopolies::Manager* economy = nullptr;
    heroes::Manager* hero_manager = nullptr;

    initialization::Initializer* game = nullptr; // Present for the owned XP2 registry.

    void MapDoTurn(std::int32_t turn);
    std::uint32_t ClearTempRoutes();
    void TradeDoTurn();
    void GreatPeopleDoTurn();
    void FalloutDoTurn();
    void EconomicDoTurn();
    void BaseDoBeginTurn() noexcept;
    void DoBeginTurn(std::int32_t turn);
};

struct RoundReport {
    enum class Type : std::uint32_t {
        upcoming_turn = 0x1e39e493, begin_turn = 0x21535587,
        begin_phase = 0xd3f37746, end_phase = 0x93dd170f,
        timing = 0x1be52206, end_turn = 0x66ade3b3
    };
    Type type;
    std::int32_t first;
    std::optional<std::int32_t> second{};
    bool operator==(const RoundReport&) const = default;
};

struct GameTurnComplete;
struct PlayerTurnUnready;

namespace diplomacy { struct Manager; }

struct TurnNotifications {
    NotificationManager& manager;
    NotificationEffects& effects;
    PlayerDecisions decisions{};
    NotificationUpdate update{};
};

namespace initialization { struct Configuration; }
class Processor;

struct AutoplayEffects {
    initialization::Configuration* config = nullptr;
    std::function<void(std::int32_t)> control_changed{}, local_changed{}, swap_visibility{};
    std::function<void()> restore_visibility{};
    std::function<void(bool)> script{};
    bool visibility_messages_disabled = false;
};

// The caller supplies the outstanding work count. No decision jobs run here.
struct GlobalAi {
    std::int32_t work_count = 0;
    [[nodiscard]] bool IsProcessingAi() const noexcept;

#if 0 // XP2 scaffold
// GameCore::AI::GlobalAi
public:
    // XP2 declaration 0x20f59a0
    GlobalAi();
    // XP2 declaration 0x20f6760
    ~GlobalAi();
    // XP2 declaration 0x20f6b10
    void Initialize();
    // XP2 declaration 0x20f9a10
    void InitializeAiSystems();
    // XP2 declaration 0x20fa820
    void Uninitialize();
    // XP2 declaration 0x20faa70
    void InitializeFromStartPositions();
    // XP2 declaration 0x20fafb0
    void InitializePostLoad();
    // XP2 declaration 0x20f9a30
    void InitializeAnalyzers();
    // XP2 declaration 0x20fafc0
    GameCore::FixedPoint GetAverageYield(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x20faff0
    GameCore::FixedPoint GetAverageYieldError(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x1fe5720
    uint GetNumStartingCities() const;
    // XP2 declaration 0x2020cb0
    void ProcessAi();
    // XP2 declaration 0x2020e80
    void EndAiProcessing();
    // XP2 declaration 0x20fb020
    void SubmitJob(Platform::Job & job, const char * jobName);
    // XP2 declaration 0x20fb070
    void RunJobs();
    // XP2 declaration 0x20faa30
    void WaitForJobs();
    // XP2 declaration 0x20fb0c0
    bool AreJobsRunning() const;
    // No separate body
    GameCore::AI::InitializationState GetState() const;
    // XP2 declaration 0x21c14b0
    bool IsInitialized() const;
    // XP2 declaration 0x203af60
    GameCore::AI::GameEffectAnalyzer & GetEffectAnalyzer();
    // XP2 declaration 0x28e1440
    GameCore::AI::MayhemTracker & GetMayhemTracker();
    // XP2 declaration 0x21c1230
    const GameCore::AI::UnitEfficiencyManager & GetUnitEfficiencyManager() const;
    // XP2 declaration 0x201cd20
    GameCore::AI::Control::Factory & GetControlFactory();
    // XP2 declaration 0x1fcc610
    GameCore::AI::BoostSupportFunctions & GetBoostSupport();
    // XP2 declaration 0x2096830
    const GameCore::AI::DiplomaticSupport & GetDiplomaticSupport() const;
    // XP2 declaration 0x2037ae0
    const GameCore::AI::CongressSupport & GetCongressSupport() const;
    // XP2 declaration 0x21664a0
    GameCore::AI::Operation::OperationConditionFunctions & GetOperationsSupport();
    // XP2 declaration 0x21dd450
    GameCore::AI::VictorySupportFunctions & GetVictorySupport();
    // XP2 declaration 0x208e540
    GameCore::AI::DiplomaticActionEvaluators & GetDiplomaticActionEvaluators();
    // XP2 declaration 0x2127fd0
    GameCore::FixedPoint GetDefaultAiDiscount() const;
    // XP2 declaration 0x1fcc8e0
    int GetHorizon(GameCore::AI::ValueHorizon horizon) const;
    // XP2 declaration 0x20fb0d0
    static bool HasAiPersonality(const GameCore::Player::Instance * player);
    // XP2 declaration 0x20fb0f0
    static GameCore::LeaderTypes GetLeaderType(const GameCore::Player::Instance * player);
    // XP2 declaration 0x20fb190
    static GameCore::AgendaTypes GetHistoricalAgenda(const GameCore::Player::Instance * player);
    // XP2 declaration 0x21272d0
    GameCore::AI::Lists::Handler<int> & GetAgendaHandler();
    // XP2 declaration 0x203a900
    GameCore::AI::Lists::Handler<bool> & GetCivicsHandler();
    // XP2 declaration 0x203a910
    GameCore::AI::Lists::Handler<bool> & GetPoliciesHandler();
    // XP2 declaration 0x2127340
    GameCore::AI::Lists::Handler<int> & GetProjectsHandler();
    // XP2 declaration 0x203a920
    GameCore::AI::Lists::Handler<int> & GetResolutionHandler();
    // XP2 declaration 0x203a930
    GameCore::AI::Lists::Handler<int> & GetDiscussionHandler();
    // XP2 declaration 0x218a100
    GameCore::AI::Lists::Handler<bool> & GetTechsHandler();
    // XP2 declaration 0x21ddad0
    GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo> & GetTriggeredTreesHandler();
    // XP2 declaration 0x1fcc340
    GameCore::AI::Lists::Handler<GameCore::AI::BoostSupport> & GetTechBoostHandler();
    // XP2 declaration 0x2126540
    GameCore::AI::Lists::Handler<int> & GetWondersHandler();
    // XP2 declaration 0x2126550
    GameCore::AI::Lists::Handler<int> & GetDistrictsHandler();
    // XP2 declaration 0x21272e0
    GameCore::AI::Lists::Handler<int> & GetCommemorationsHandler();
    // XP2 declaration 0x206e310
    GameCore::AI::Lists::Handler<GameCore::AI::DiplomaticPreference> & GetAllianceHandler();
    // XP2 declaration 0x206e320
    GameCore::AI::Lists::Handler<int> & GetDiploActionHandler();
    // XP2 declaration 0x2126570
    GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation> & GetCitySiteHandler();
    // XP2 declaration 0x2127330
    GameCore::AI::Lists::Handler<FixedPointT<8> > & GetPseudoYieldBonusHandler();
    // XP2 declaration 0x214f650
    GameCore::AI::Lists::Handler<FixedPointT<8> > & GetScoutUseHandler();
    // XP2 declaration 0x2127310
    GameCore::AI::Lists::Handler<FixedPointT<8> > & GetYieldBonusHandler();
    // XP2 declaration 0x2127320
    GameCore::AI::Lists::Handler<FixedPointT<8> > & GetYieldSensitivityHandler();
    // XP2 declaration 0x214f640
    GameCore::AI::Lists::Handler<FixedPointT<8> > & GetUnitPreferenceHandler();
    // XP2 declaration 0x21272f0
    GameCore::AI::Lists::Handler<int> & GetCitySettlementHandler();
    // XP2 declaration 0x2126560
    GameCore::AI::Lists::Handler<int> & GetCitySpecializationHandler();
    // XP2 declaration 0x215aa00
    GameCore::AI::Lists::Handler<int> & GetHomelandMoveHandler();
    // XP2 declaration 0x20a8a90
    GameCore::AI::Lists::Handler<int> & GetSavingsHandler();
    // XP2 declaration 0x215a9f0
    GameCore::AI::Lists::Handler<int> & GetTacticsMoveHandler();
    // XP2 declaration 0x214f620
    GameCore::AI::Lists::Handler<int> & GetOperationsHandler();
    // XP2 declaration 0x214f630
    GameCore::AI::Lists::Handler<int> & GetPerWarOperationsHandler();
    // XP2 declaration 0x2127300
    GameCore::AI::Lists::Handler<int> & GetUnitPriorityHandler();
    // XP2 declaration 0x21dd530
    GameCore::AI::Lists::Handler<int> & GetVictoryStrategyHandler();
    // XP2 declaration 0x1fe4270
    GameCore::AI::Lists::Handler<String::BasicT<String::BasicStringAlloc, ASCII> > & GetCityEventHandler();
    // XP2 declaration 0x20b9ee0
    GameCore::AI::EspionageManager & GetEspionageManager();
    // No separate body
    const GameCore::AI::EspionageManager & GetEspionageManager() const;
    // XP2 declaration 0x2183450
    GameCore::AI::ReligiousManager & GetReligiousManager();
    // No separate body
    const GameCore::AI::ReligiousManager & GetReligiousManager() const;
    // XP2 declaration 0x208ebb0
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetAllianceModifierAnalyzers(int allianceLevel) const;
    // XP2 declaration 0x21d5230
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetBuildingModifierAnalyzers() const;
    // XP2 declaration 0x2127d20
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetCommemorationModifierAnalyzers() const;
    // XP2 declaration 0x21d6210
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetCongressResolutionOptionOneModifierAnalyzers() const;
    // XP2 declaration 0x21d6220
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetCongressResolutionOptionTwoModifierAnalyzers() const;
    // XP2 declaration 0x21d5700
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetDistrictModifierAnalyzers() const;
    // XP2 declaration 0x2118e40
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetGovernorModifierAnalyzers() const;
    // XP2 declaration 0x2118f90
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetGovernorPromotionModifierAnalyzers() const;
    // XP2 declaration 0x21d5d60
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetImprovementModifierAnalyzers() const;
    // No separate body
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetPlayerModifierAnalyzers() const;
    // XP2 declaration 0x21d6310
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetPolicyModifierAnalyzers() const;
    // XP2 declaration 0x1fe2740
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetProjectModifierAnalyzers() const;
    // XP2 declaration 0x21d63b0
    const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetUnitAbilityModifierAnalyzers() const;
    // XP2 declaration 0x20fb200
    static const GameCore::AI::GlobalAi & Get();
    // XP2 declaration 0x20fb210
    static const GameCore::AI::GlobalAi & Get(const GameCore::Game::IInstance * pkGame);
    // XP2 declaration 0x20fb220
    static GameCore::AI::GlobalAi & Edit();
    // XP2 declaration 0x20fb230
    static GameCore::AI::GlobalAi & Edit(GameCore::Game::IInstance * pkGame);
    // XP2 declaration 0x20fb240
    static bool IsInstanced();
    // XP2 declaration 0x20fb260
    static bool IsInstanced(const GameCore::Game::IInstance * pkGame);
private:
    // XP2 declaration 0x20f99d0
    void InitArchive();
    // XP2 declaration 0x20f42d0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x20f41d0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x20f9a40
    void InitializeModifierAnalyzers();
    // XP2 declaration 0x20f8560
    void OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason);
#endif // XP2 scaffold
};

// Required dependencies for the sequential hotseat path. The caller owns the
// world, policies and message queue. No default upkeep or NPC policy is assumed.
class TurnEffects {
public:
    // If bound, the processor runs XP2 upkeep before the BeginWorldTurn signal.
    WorldTurnManager* world = nullptr;
    GlobalAi global_ai{};
    AutoplayEffects autoplay_effects{};
    // Bind the initializer's scratch_turn separately from the 64 playable slots.
    const PlayerTurn* scratch_turn = nullptr;
    diplomacy::Manager* diplomacy = nullptr;
    // For bound slots, use the manager instead of the five player turn hooks.
    std::array<PlayerTurnManager*, 64> managers{};
    std::array<TurnNotifications*, 64> notifications{};
    // A bound empty list still checks diplomacy and engine unready requests.
    std::array<std::vector<skip_turn::Manager*>*, 64> automation{};
    virtual bool EngineWantsUnready(std::int32_t) { return false; }
    std::uint64_t ai_turn_time = 0;
    std::uint32_t ai_turns = 0;
    void TurnComplete(double seconds);
    [[nodiscard]] std::uint64_t GetAccumulatedTurnTime() const noexcept;
    void ResetAccumulatedTurnTime() noexcept;

    virtual ~TurnEffects() = default;
    virtual void EngineRequest(std::uint32_t) {}
    virtual bool ApproveTurnUnready(std::int32_t, std::uint32_t) { return false; }
    virtual std::span<const UnitDecision> Decisions(std::int32_t id) {
        return notifications[id] ? notifications[id]->decisions.units : std::span<const UnitDecision>{};
    }
    virtual bool HasOutOfTurnProcessing(std::int32_t) { return false; }
    virtual void ValidatePending(std::int32_t) {}
    virtual bool HasPendingSessionStatements(std::int32_t, std::int32_t) { return false; }
    virtual bool HasPendingControlStatements(std::int32_t, std::int32_t) { return false; }
    virtual bool HasPendingAction(std::int32_t, std::int32_t) { return false; }
    virtual bool HasPendingDeal(std::int32_t, std::int32_t) { return false; }
    virtual bool HasOpenControlSession(std::int32_t) { return false; }
    virtual bool HasOpenSession(std::int32_t, std::int32_t) { return false; }
    virtual void WaitForJobs() {}
    virtual bool IsAtWarWithHumans(std::int32_t) { return false; }
    virtual void TurnModeNotification(std::int32_t, std::uint32_t) {}
    virtual std::uint32_t PhaseCityCount(std::int32_t id) {
        return managers[id] ? managers[id]->effects.CityOrder().size() : 0;
    }
    virtual std::uint32_t PhaseUnitCount(std::int32_t id) {
        return managers[id] ? managers[id]->effects.UnitOrder().size() : 0;
    }
    virtual bool HasPhaseBlocker(std::int32_t, std::uint32_t) { return false; }
    virtual void BeginPlayerTurn(std::int32_t player) = 0;
    virtual void BeginWorldTurn(std::int32_t turn) = 0;
    virtual void BeginPhase(std::int32_t phase) = 0;
    virtual void BeginPhase(std::uint32_t, std::int32_t phase) { BeginPhase(phase); }
    virtual void DoTurnActivate(std::int32_t player, bool first) = 0;
    virtual void DoTurn(std::int32_t player) = 0;
    virtual void DoInactiveAITurn(std::int32_t player) = 0;
    virtual void ReportTurn(TurnReport report) = 0;
    virtual void ReportLastTurnPhaseType(std::uint32_t, initialization::Configuration&) {}
    virtual std::int32_t EndTurnBlockingState(std::int32_t player, bool refresh) = 0;
    virtual bool IsDoneTurn(std::int32_t npc) = 0;
    virtual void DoSetTurnComplete(std::int32_t player, std::uint32_t reason) = 0;
    // True when automation successfully requested turn unready.
    virtual bool DoAutomation(std::int32_t player) = 0;
    virtual void DoTurnDeactivate(std::int32_t player) = 0;
    virtual void EndPhase(std::int32_t phase) = 0;
    virtual void EndPlayerTurn(std::int32_t player) = 0;
    virtual void StartEndTurnTimer() = 0;
    virtual double EndTurnSeconds() const = 0;
    virtual void ReportRound(RoundReport report) = 0;
    virtual void BroadcastGameTurnComplete(GameTurnComplete message) = 0;
    virtual void EndWorldTurn(std::int32_t turn) = 0;
    virtual bool TestAutoPlayEndTurn() = 0;
    virtual void ProcessPendingDiplomacy() = 0;
};

struct Autoplay {
    bool active = false;
    bool pending_change = false;
    bool pending_state = false;
    bool end_turn_signaled = false;
    std::int32_t turns = 0;

    std::int32_t resume_as = -1, observe_as = -1;

    void SetTurns(std::int32_t value) noexcept;
    void SetReturnAsPlayer(std::int32_t id) noexcept;
    void SetObserveAsPlayer(std::int32_t id) noexcept;
    void CheckStateChange(Processor&, const AutoplayEffects&);
    void Update(Processor&, const AutoplayEffects&);
    void OnPostGameInitialize(bool loaded, Processor&, const AutoplayEffects&);
    void SetActive(bool value) noexcept;
    void EndTurn(TurnEffects& effects);
    bool operator==(const Autoplay&) const = default;

#if 0 // XP2 scaffold
// GameCore::Game::Autoplay::Manager
public:
    // XP2 declaration 0x2ca07b0
    static int GetTurns();
    // XP2 declaration 0x2ca07c0
    static GameCore::PlayerTypes GetReturnAsPlayer();
    // XP2 declaration 0x2ca07d0
    static GameCore::PlayerTypes GetObserveAsPlayer();
    // XP2 declaration 0x2a26a20
    static bool IsActive();
    // XP2 declaration 0x28248f0
    static void SetDisableAssertsForAutoplay(bool bState);
    // XP2 declaration 0x2ca07e0
    static bool GetDisableAssertsForAutoplay();
#endif // XP2 scaffold
};

struct TurnSegment {
    static constexpr std::uint32_t single_player = 0xf980657b;
    std::uint32_t hash = single_player;
    bool strategic = true, tactical = true, unready = true;
    std::int32_t base = 30, per_city = 10, per_unit = 5;
    std::optional<std::string> name{};
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] std::uint32_t GetTurnSegmentTypeHash() const;
    [[nodiscard]] std::int32_t GetTimeLimit_Base() const;
    [[nodiscard]] std::int32_t GetTimeLimit_PerCity() const;
    [[nodiscard]] std::int32_t GetTimeLimit_PerUnit() const;
    [[nodiscard]] bool IsAllowStrategicCommands() const;
    [[nodiscard]] bool IsAllowTacticalCommands() const;
    [[nodiscard]] bool IsAllowTurnUnready() const;
    bool operator==(const TurnSegment&) const = default;

#if 0 // XP2 scaffold
// GameCore::Definition::TurnSegment
public:
    // XP2 declaration 0x2273130
    TurnSegment();
    // XP2 declaration 0x2281080
    // XP2 declaration 0x22810c0
    virtual ~TurnSegment();  // virtual slot 0
    // No separate body
    TurnSegment(const GameCore::Definition::TurnSegment &);
    // No separate body
    TurnSegment(GameCore::Definition::TurnSegment &&);
    // No separate body
    GameCore::Definition::TurnSegment & operator=(const GameCore::Definition::TurnSegment &);
    // No separate body
    GameCore::Definition::TurnSegment & operator=(GameCore::Definition::TurnSegment &&);
    // XP2 declaration 0x2323810
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22731b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295d230  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230de50
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x230e380  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ebb0
    const char * GetTypeName() const;
    // XP2 declaration 0x22731c0
    void SetIsAllowStrategicCommands(bool allowStrategicCommands);
    // XP2 declaration 0x22731d0
    void SetIsAllowTacticalCommands(bool allowTacticalCommands);
    // XP2 declaration 0x22731e0
    void SetIsAllowTurnUnready(bool allowTurnUnready);
    // XP2 declaration 0x221a9d0
    void SetName(const char * name);
    // XP2 declaration 0x2a55bf0
    const char * GetSound() const;
    // XP2 declaration 0x221aa30
    void SetSound(const char * sound);
    // XP2 declaration 0x22731f0
    void SetTimeLimit_Base(int32 timeLimit_Base);
    // XP2 declaration 0x2273200
    void SetTimeLimit_PerCity(int32 timeLimit_PerCity);
    // XP2 declaration 0x2273210
    void SetTimeLimit_PerUnit(int32 timeLimit_PerUnit);
    // No separate body
    const char * GetTurnSegmentType() const;
    // XP2 declaration 0x221aa90
    void SetTurnSegmentType(const char * turnSegmentType);
    // XP2 declaration 0x231eb80
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
};

struct TurnPhase {
    static constexpr std::uint32_t sequential = 0x5681fb60, simultaneous = 0xfd4af2d1,
                                   dynamic = 0xbe9088c4;
    std::uint32_t mode = sequential;
    std::uint32_t segment_type = TurnSegment::single_player;
    std::optional<TurnSegment> segment = TurnSegment{};
    static constexpr std::uint32_t local = 0x2a45183d;
    std::uint32_t type = local;
    std::int32_t order = 0;
    [[nodiscard]] std::uint32_t GetTurnPhaseTypeHash() const;
    [[nodiscard]] std::uint32_t GetTurnModeHash() const;
    [[nodiscard]] std::int32_t GetPhaseOrder() const;
    [[nodiscard]] std::uint32_t GetActiveSegmentTypeHash() const;
    [[nodiscard]] const TurnSegment* GetActiveSegment() const;
    bool operator==(const TurnPhase&) const = default;

#if 0 // XP2 scaffold
// GameCore::Definition::TurnPhase
public:
    // XP2 declaration 0x2272e60
    TurnPhase();
    // XP2 declaration 0x2281020
    // XP2 declaration 0x2281060
    virtual ~TurnPhase();  // virtual slot 0
    // No separate body
    TurnPhase(const GameCore::Definition::TurnPhase &);
    // No separate body
    TurnPhase(GameCore::Definition::TurnPhase &&);
    // No separate body
    GameCore::Definition::TurnPhase & operator=(const GameCore::Definition::TurnPhase &);
    // No separate body
    GameCore::Definition::TurnPhase & operator=(GameCore::Definition::TurnPhase &&);
    // XP2 declaration 0x23237a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2272f00
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230db30
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetActiveSegmentType() const;
    // XP2 declaration 0x221a6e0
    void SetActiveSegmentType(const char * activeSegmentType);
    // No separate body
    GameCore::Optional<int> GetID() const;
    // XP2 declaration 0x2272f10
    void SetID(const GameCore::Optional<int> & iD);
    // No separate body
    const char * GetInactiveSegmentType() const;
    // No separate body
    uint32 GetInactiveSegmentTypeHash() const;
    // XP2 declaration 0x221a720
    void SetInactiveSegmentType(const char * inactiveSegmentType);
    // XP2 declaration 0x2272f20
    void SetPhaseOrder(int32 phaseOrder);
    // No separate body
    const char * GetTurnMode() const;
    // XP2 declaration 0x221a7a0
    void SetTurnMode(const char * turnMode);
    // No separate body
    const char * GetTurnPhaseType() const;
    // XP2 declaration 0x221a7e0
    void SetTurnPhaseType(const char * turnPhaseType);
    // XP2 declaration 0x2323820
    void SetActiveSegment(const GameCore::Definition::TurnSegment * activeSegment);
    // No separate body
    const GameCore::Definition::TurnSegment * GetInactiveSegment() const;
    // XP2 declaration 0x2323850
    void SetInactiveSegment(const GameCore::Definition::TurnSegment * inactiveSegment);
    // XP2 declaration 0x231eb50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
#endif // XP2 scaffold
};

class Processor {
public:
    // Player manager order can differ from sequential activation order.
    std::vector<std::int32_t> alive_order{};
    std::array<std::int32_t, 64> turn_order = [] {
        std::array<std::int32_t, 64> ids{};
        for (int i = 0; i < 64; ++i) ids[i] = i;
        return ids;
    }();
    std::array<std::int32_t, 64> last_initial_ai = [] {
        std::array<std::int32_t, 64> turns{};
        turns.fill(-1);
        return turns;
    }();
    std::array<std::int32_t, 64> slot_status{};
    std::int32_t last_ai_turn = -1, processing_automation = -1;
    bool auto_player_game = false;
    bool any_multiplayer = true;
    std::array<PlayerTurn, 64> players{};
    std::int32_t turn = 1;
    std::int32_t phase = -1;
    std::vector<TurnPhase> phases{TurnPhase{}};
    world::TurnSegments segments{{{TurnSegment::single_player, 0}}, {false}};
    std::uint32_t last_valid_phase = 0xffffffffu;
    std::int32_t phase_time_limit = 0;
    bool network_multiplayer = false;
    std::int32_t local_player = -1, local_observer = -1;
    bool new_game = true;
    bool turn_complete = false;
    bool advance_turn = false;
    bool needs_update = false;
    bool human_first_activated = false;
    std::uint32_t active_count = 0;
    bool hotseat = true;
    Autoplay autoplay{};

    // XP2 processor records only. Supply the complete segment catalog in segments.indices.
    void WritePlayerProcessor(std::ostream&) const;
    void ReadPlayerProcessor(std::istream&);
    void WritePhaseProcessor(std::ostream&, const WorldTurnManager* world = nullptr) const;
    void ReadPhaseProcessor(std::istream&, const initialization::Configuration&,
                            WorldTurnManager* world = nullptr);
    void Write(std::ostream&, const WorldTurnManager* world = nullptr) const;
    void Read(std::istream&, const initialization::Configuration&, WorldTurnManager* world = nullptr);
    void InitializePostLoad(initialization::Configuration&, TurnEffects&);
    void PostInitialize(bool loaded, const AutoplayEffects&);
    void PlayerTypeChanged(std::int32_t player);
    void SetAsHuman(std::int32_t player, const AutoplayEffects&);
    void SetAsAI(std::int32_t player, const AutoplayEffects&);
    bool SetLocalPlayerAndObserver(std::int32_t player, std::int32_t observer, bool control,
                                   const AutoplayEffects&);
    bool SetLocalObserverTo(std::int32_t observer, const AutoplayEffects&);
    bool SetLocalPlayerTo(std::int32_t player, const AutoplayEffects&);
    bool SetLocalPlayerToObserver(const AutoplayEffects&);

    static bool IsNewTurn(bool new_game, bool turn_complete, bool advance_turn) noexcept;
    [[nodiscard]] bool IsNewTurn() const noexcept;
    [[nodiscard]] std::int32_t ActivePlayer() const;
    [[nodiscard]] bool PlayerDecisionReady(std::int32_t player, bool pending_messages,
                                           bool ai_processing) const noexcept;

    [[nodiscard]] bool IsAiProcessing(TurnEffects&) const;
    [[nodiscard]] bool IsTurnProcessing() const noexcept;
    [[nodiscard]] bool IsHumanFirstActivated() const noexcept;
    [[nodiscard]] std::uint32_t GetActivePlayerCount() const noexcept;
    [[nodiscard]] std::uint32_t GetActiveAIPlayerCount() const;
    [[nodiscard]] std::uint32_t GetActiveHumanPlayerCount() const;
    [[nodiscard]] std::uint32_t GetUnprocessedAutomationCount(bool skip_game_complete) const;
    [[nodiscard]] std::vector<std::int32_t> GetUnprocessedAutomationIDList() const;
    [[nodiscard]] std::int32_t GetPlayerProcessingAutomation() const noexcept;
    [[nodiscard]] bool NeedsUpdate() const noexcept;
    void SetNeedsUpdate(bool value) noexcept;
    [[nodiscard]] bool AnyNeedTurnActivate() const noexcept;
    [[nodiscard]] std::int32_t GetPlayerIDForTurnOrder(std::uint32_t index) const;
    [[nodiscard]] std::int32_t CountSeqHumanTurnsUntilPlayerTurn(std::int32_t player,
                                                                 bool completed_only) const;
    [[nodiscard]] std::int32_t GetPhaseTimeLimitForPlayer(std::int32_t player,
                                                          bool include_wait) const;
    [[nodiscard]] std::int32_t GetFirstTurnActiveHuman() const;
    [[nodiscard]] std::int32_t GetCurrentPhase() const noexcept;
    void BeginPhaseTurn() noexcept;
    void EndPhaseTurn() noexcept;
    void InitializeTurnPhaseData(std::span<const TurnPhase> definitions, std::uint32_t type);
    [[nodiscard]] const char* GetPhaseName() const;
    [[nodiscard]] bool IsCurrentTurnSegment(std::uint32_t type) const;
    [[nodiscard]] const std::vector<TurnPhase>& GetTurnPhases() const noexcept;
    [[nodiscard]] const TurnPhase* GetCurrentPhaseDefinition() const;
    [[nodiscard]] std::uint32_t GetCurrentTurnSegment() const;
    [[nodiscard]] std::uint32_t GetPhaseTurnMode() const;
    [[nodiscard]] bool HasDynamicTurnPhases() const;
    [[nodiscard]] bool IsAllowStrategicCommands(std::int32_t player) const;
    [[nodiscard]] bool IsAllowTacticalCommands(std::int32_t player) const;
    [[nodiscard]] bool IsAllowTurnUnready(std::int32_t player) const;
    [[nodiscard]] std::int32_t CalcPhaseTimeLimit(TurnEffects& effects) const;
    [[nodiscard]] std::int32_t GetPhaseTimeLimit() const noexcept;
    bool ActivateNextTurnPhase(bool& changed, TurnEffects& effects);
    void BeginPhase(std::uint32_t previous, TurnEffects& effects);
    void DoAutomation(TurnEffects& effects);
    void DoAutomation(std::int32_t id, TurnEffects& effects);
    void SetSimultaneousTurns(std::int32_t id, bool value, TurnEffects& effects);
    void ActivatePlayersAtTurnStart(TurnEffects& effects);
    bool ActivateNextPlayer(TurnEffects& effects);
    void BeginPlayerTurns(TurnEffects& effects);
    void BeginTurn(TurnEffects& effects);
    void BeginPlayerPhase(TurnEffects& effects);
    void EndPlayerPhase(TurnEffects& effects);
    void EndPhase(TurnEffects& effects);
    void EndPlayerTurns(TurnEffects& effects);
    void EndTurn(TurnEffects& effects);
    void SetAIProcessed(TurnEffects& effects);
    void SetInitialAIProcessed(std::int32_t player, TurnEffects& effects);
    std::vector<std::int32_t> GetPlayersToProcess(TurnEffects& effects);
    std::vector<std::int32_t> GetPlayersToDeactivate(TurnEffects& effects);
    void Update(TurnEffects& effects);
    void GameUpdate(TurnEffects& effects);
    [[nodiscard]] bool NeedsTurnAdvance() const noexcept;
    bool SetTurnComplete(std::int32_t id, bool complete, std::uint32_t reason, TurnEffects& effects);
    void SetTurnActive(std::int32_t id, bool active, TurnEffects& effects);
    void SetPlayerRevived(std::int32_t id, TurnEffects& effects);
    void DoTurnActivate(std::int32_t id, TurnEffects& effects);
    void DoOverstackedCheck(std::int32_t id, unit_lifetime::Manager&, const movement::Placement&) const;
    void DoTurn(std::int32_t id, TurnEffects& effects);
    void UpdatePlayer(std::int32_t id, TurnEffects& effects);
    void UpdateEndTurnBlockingState(std::int32_t id, TurnEffects& effects);
    void DeactivatePlayer(std::int32_t id, TurnEffects& effects);
    bool RequestTurnUnready(const PlayerTurn& player, std::uint32_t reason, TurnEffects& effects) const;
    bool RequestTurnUnready(std::int32_t player, std::uint32_t reason, TurnEffects& effects) const;
    bool HandleSendTurnUnready(bool unreadies, TurnEffects& effects,
                               const std::function<void(PlayerTurnUnready)>& send) const;
    void ExecutePlayerTurnComplete(std::int32_t player, std::uint32_t reason, bool paused,
                                   TurnEffects& effects);

    bool operator==(const Processor&) const = default;

private:
    friend struct Autoplay;
    PlayerDecisions CurrentDecisions(std::int32_t id, const TurnNotifications& binding) const;
    void SyncDiplomacy(TurnEffects& effects) const;
    void ValidateRoster() const;

    std::vector<std::int32_t> LivingPlayers() const;
};

// Delivery is distinct from the driver's active-player request checks.
struct PlayerTurnUnready {
    static std::string_view GetInstanceName();
    static std::unique_ptr<PlayerTurnUnready> CreateMessage();
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    static constexpr std::uint32_t type = 0xe8a26b84;
    std::int32_t player;
    PlayerTurnUnready() noexcept;
    explicit PlayerTurnUnready(std::int32_t player) noexcept;
    void Init(std::int32_t player) noexcept;
    [[nodiscard]] bool GetUnreadiesTurn() const noexcept;
    void Execute(Processor& processor, TurnEffects& effects) const;

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerTurnUnready
public:
    // XP2 declaration 0x2d284c0
    virtual ~PlayerTurnUnready();  // virtual slot 0
protected:
    // XP2 declaration 0x2d28490
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
#endif // XP2 scaffold
};

struct PlayerTurnComplete {
    static constexpr std::uint32_t type = 0xd7c02786;
    PlayerTurnComplete() noexcept;
    explicit PlayerTurnComplete(std::int32_t) noexcept;
    PlayerTurnComplete(std::int32_t, std::uint32_t reason) noexcept;
    void Init(std::int32_t, std::uint32_t reason) noexcept;
    [[nodiscard]] bool GetUnreadiesTurn() const noexcept;
    static std::string_view GetInstanceName();
    static std::unique_ptr<PlayerTurnComplete> CreateMessage();
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    std::int32_t player;
    std::uint32_t reason;
    void Execute(Processor& processor, bool paused, TurnEffects& effects) const;

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerTurnComplete
public:
    // XP2 declaration 0x2d280d0
    virtual ~PlayerTurnComplete();  // virtual slot 0
protected:
    // XP2 declaration 0x2d28060
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
#endif // XP2 scaffold
};

struct GameTurnComplete {
    GameTurnComplete() noexcept;
    void Init(std::int32_t) noexcept;
    static std::string_view GetInstanceName();
    static std::unique_ptr<GameTurnComplete> CreateMessage();
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    static constexpr std::uint32_t type = 0x1bdb4f5c;
    static constexpr std::string_view name = "GameTurnComplete";
    std::int32_t player;
    explicit GameTurnComplete(std::int32_t player) noexcept;
    [[nodiscard]] bool GetUnreadiesTurn() const noexcept;
    void Execute(Processor& processor, TurnEffects& effects) const;

#if 0 // XP2 scaffold
// GameCore::Messages::GameTurnComplete
public:
    // XP2 declaration 0x2d23360
    virtual ~GameTurnComplete();  // virtual slot 0
protected:
    // XP2 declaration 0x2d23330
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;  // virtual slot 7
#endif // XP2 scaffold
};

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<int, 1>::WeightedElement {
public:
    // XP2 declaration 0x263ece0
    WeightedElement();
    // XP2 declaration 0x263ee60
    WeightedElement(const GameCore::Utilities::WeightedVector<int, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    int m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<int, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Phase::Processor
namespace GameCore::Phase {
class Processor {
public:
    // XP2 declaration 0x2a54850
    static void Uninitialize();
    // No separate body
    static void BeginPhase();
    // No separate body
    static void EndPhase();
    // XP2 declaration 0x2a55340
    static const char * GetPhaseSound();
    // XP2 declaration 0x2a553d0
    static const char * GetCurrentTurnSegmentName();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Processor
namespace GameCore::Game {
class Processor {
public:
    // Implemented via simulator adapters at 0x2a0b240
    static void Initialize(GameCore::Game::Instance * pkGame);
    // Implemented via simulator adapters at 0x2a0b2d0
    static void Uninitialize();
    // Implemented via simulator adapters at 0x2a0cb70
    static void Update();
    // Implemented via simulator adapters at 0x2a0c430
    static bool IsNewTurn();
    // Implemented via simulator adapters at 0x2a0c460
    static void BeginTurn();
    // Implemented via simulator adapters at 0x2a0c750
    static void EndTurn();
    // Implemented via simulator adapters at 0x2a0c9d0
    static bool IsTurnProcessing();
    // Implemented via simulator adapters at 0x2a0d4c0
    static bool NeedsTurnAdvance();
    // Implemented via simulator adapters at 0x2a0cae0
    static void DoAutomation();
    // Implemented via simulator adapters at 0x2a0c9e0
    static void BeginPhase(int iPreviousPhase);
    // Implemented via simulator adapters at 0x2a0ca90
    static void EndPhase();
    // Implemented via simulator adapters at 0x2a0cac0
    static int GetPlayerIDForTurnOrder(uint turnOrderIdx);
    // Implemented via simulator adapters at 0x2a0d4b0
    static void SetNeedsUpdate(bool bState);
    // Implemented via simulator adapters at 0x2a0d4a0
    static bool NeedsUpdate();
    // Implemented via simulator adapters at 0x2a0d490
    static void PostInitialize(bool bWasLoad);
    // Implemented via simulator adapters at 0x2a0b390
    static void InitializePostLoad();
    // Implemented via simulator adapters at 0x2a0b120
    static void Read(Serialization::IStream & stream);
    // Implemented via simulator adapters at 0x2a0b1c0
    static void Write(Serialization::OStream & stream);
protected:
    // Implemented via simulator adapters at 0x2a0bef0
    static void ActivatePlayersAtTurnStart();
    // Implemented via simulator adapters at 0x2a0bf90
    static bool ActivateNextPlayer();
    // Implemented via simulator adapters at 0x2a0c0c0
    static void GetPlayersToProcess(GameCore::Game::PlayerArray & kPlayersToProcess);
    // Implemented via simulator adapters at 0x2a0c2b0
    static void GetPlayersToDeactivate(GameCore::Game::PlayerArray & kPlayersToProcess);
    // Implemented via simulator adapters at 0x2a0beb0
    static void SetAIProcessed();
    // Implemented via simulator adapters at 0x2a0b2e0
    static void SetInitialAIProcessed(GameCore::PlayerTypes ePlayer);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Processor
namespace GameCore::Player {
class Processor {
private:
    struct UnitCounts;
public:
    // Implemented via simulator adapters at 0x2b5a7b0
    static void Initialize(GameCore::Game::Instance * pkGame);
    // Implemented via simulator adapters at 0x2b5c720
    static void Update(GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5adc0
    static void SetTurnActive(GameCore::Player::Instance & kPlayer, bool bState);
    // Implemented via simulator adapters at 0x2b5b7d0
    static void SetNeedsTurnActivate(GameCore::Player::Instance & kPlayer, bool bState);
    // Implemented via simulator adapters at 0x2b5b7f0
    static void SetPlayerRevived(GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5b8d0
    static bool RequestTurnUnready(GameCore::PlayerTypes ePlayer, GameCore::Events::TurnRequest::RequestSubTypes eRequestType);
    // Implemented via simulator adapters at 0x2b5bb00
    static bool RequestTurnUnready(GameCore::Player::Instance & kPlayer, GameCore::Events::TurnRequest::RequestSubTypes eRequestType);
    // Implemented via simulator adapters at 0x2b5c0d0
    static void GetUnitCounts(const GameCore::Player::Instance & kPlayer, GameCore::Player::Processor::UnitCounts & kCounts);
    // Implemented via simulator adapters at 0x2b5c230
    static bool HasProcessedAutomation(GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5c250
    static uint GetUnprocessedAutomationCount(bool ignoreGameTurnComplete);
    // Implemented via simulator adapters at 0x2b5c300
    static GameCore::Player::IDList GetUnprocessedAutomationIDList();
    // Implemented via simulator adapters at 0x2b5c3c0
    static GameCore::PlayerTypes GetPlayerProcessingAutomation();
    // Implemented via simulator adapters at 0x2b5c610
    static uint GetActivePlayerCount();
    // Implemented via simulator adapters at 0x2b5c620
    static uint GetActiveAIPlayerCount();
    // Implemented via simulator adapters at 0x2b5c6a0
    static uint GetActiveHumanPlayerCount();
    // Implemented via simulator adapters at 0x2b5bb60
    static bool IsTurnComplete(const GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5b840
    static bool SetTurnComplete(GameCore::Player::Instance & kPlayer, bool bState, GameCore::Events::TurnRequest::RequestSubTypes eRequestType);
    // Implemented via simulator adapters at 0x2b5bb80
    static bool IsGameTurnComplete(GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5bba0
    static bool SetGameTurnComplete(GameCore::Player::Instance & kPlayer, bool bState);
    // Implemented via simulator adapters at 0x2b5bbc0
    static bool PreviouslyActiveThisTurn(GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5c890
    static bool AnyNeedTurnActivate();
    // Implemented via simulator adapters at 0x2b5bbf0
    static bool NeedsTurnActivate(const GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5bc30
    static bool NeedsTurnActivateUpdate(const GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5bc70
    static bool IsTurnActiveAndUpdated(const GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5bcb0
    static bool NeedsSimultaneousActivate(const GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5bce0
    static bool NeedsSequentialActivate(const GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5bd10
    static uint GetPhaseUpdateCount(const GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5bd30
    static uint GetTurnUpdateCount(const GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5bd50
    static uint GetAITurnUpdateCount(const GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5be80
    static void SetSimultaneousTurns(GameCore::PlayerTypes ePlayer, bool bState);
    // Implemented via simulator adapters at 0x2b5ad20
    static void DoTurnDeactivate(GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5b1a0
    static void DoAutomation(GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5c3d0
    static void DoOverstackedCheck(GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5a8c0
    static void BeginTurn();
    // Implemented via simulator adapters at 0x2b5aa00
    static void EndTurn();
    // Implemented via simulator adapters at 0x2b5ab10
    static void BeginPhase();
    // Implemented via simulator adapters at 0x2b5abe0
    static void EndPhase();
    // Implemented via simulator adapters at 0x2b5bd70
    static void UpdateEndTurnBlockingState(GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5be10
    static void SetEndTurnBlockingState(GameCore::Player::Instance & kPlayer, GameCore::EndTurnBlockingTypes eEndTurnBlockingType);
    // Implemented via simulator adapters at 0x2b5be70
    static bool IsHumanFirstActivated();
    // Implemented via simulator adapters at 0x2b5caa0
    static void PlayerTypeChanged(GameCore::PlayerTypes ePlayer);
    // Implemented via simulator adapters at 0x2b5c8f0
    static uint32 GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn);
    // Implemented via simulator adapters at 0x2b5c990
    static uint32 CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers);
    // Implemented via simulator adapters at 0x2b5a620
    static void Read(Serialization::IStream & stream);
    // Implemented via simulator adapters at 0x2b5a6f0
    static void Write(Serialization::OStream & stream);
protected:
    // Implemented via simulator adapters at 0x2b5ac00
    static void DoTurnActivate(GameCore::Player::Instance & kPlayer);
    // Implemented via simulator adapters at 0x2b5acb0
    static void DoTurn(GameCore::Player::Instance & kPlayer);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2a56070
// DWARF xutility.h:799; eastl::move_backward<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**)
const GameCore::Definition::TurnPhase ** eastl::move_backward<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**);
// XP2 declaration 0x2a560c0
// DWARF memory.h:335; eastl::uninitialized_move_ptr<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**)
const GameCore::Definition::TurnPhase ** eastl::uninitialized_move_ptr<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**);
// XP2 declaration 0x2a56150
// DWARF xutility.h:747; eastl::move_backward_generic_iterator<false, false>::do_move<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**)
const GameCore::Definition::TurnPhase ** eastl::move_backward_generic_iterator<false, false>::do_move<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**);
// XP2 declaration 0x2a56160
// DWARF xutility.h:722; eastl::move_backward_chooser<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**)
const GameCore::Definition::TurnPhase ** eastl::move_backward_chooser<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**);
// XP2 declaration 0x2a56170
// DWARF xutility.h:712; eastl::move_backward_impl<true, std::__1::random_access_iterator_tag>::do_move<GameCore::Definition::TurnPhase const*>(GameCore::Definition::TurnPhase const* const*, GameCore::Definition::TurnPhase const* const*, GameCore::Definition::TurnPhase const**)
const GameCore::Definition::TurnPhase ** eastl::move_backward_impl<true, std::random_access_iterator_tag>::do_move<GameCore::Definition::TurnPhase const*>(GameCore::Definition::TurnPhase const* const*, GameCore::Definition::TurnPhase const* const*, GameCore::Definition::TurnPhase const**);
#endif // XP2 scaffold: outside stock declarations
