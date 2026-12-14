#pragma once

#include "XP2/Types.hpp"
#include "FixedPointT.hpp"
#include "Types/Vector.hpp"
#include "Platform/JobSet.hpp"
#include "Simulation/AiIndices.hpp"
#include "GameCore/AI/BoostSupportFunctions.hpp"
#include "GameCore/AI/MayhemTracker.hpp"
#include "GameCore/AI/VictorySupportFunctions.hpp"
#include "GameCore/AI/DiplomaticSupport.hpp"
#include "GameCore/AI/DiplomaticActionEvaluators.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/AI/Lists/Handler.hpp"
#include "GameCore/AI/TriggeredTreeInfo.hpp"
#include "GameCore/AI/UnitEfficiencyManager.hpp"
#include "GameCore/AI/ReligiousManager.hpp"
#include "GameCore/AI/Operation/OperationConditionFunctions.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"

#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Unit/Movement.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Random.hpp"

#include <array>
#include <atomic>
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

namespace GameCore::Game::Capabilities { class Manager; }
namespace GameCore::Unit { struct Manager; }

namespace Simulation {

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

struct ActivationEffects : Simulation::Movement::Reporter {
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
}

namespace GameCore::City { struct BuildQueue; }

namespace Simulation {

struct PlayerCities {
    const PlayerTurn& owner;
    // Resolved queues in live city container order.
    std::span<GameCore::City::BuildQueue* const> queues;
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
    Simulation::Movement::Unit& movement;
    Combat::MeleeUnit& health;
    SkipTurn::Operations& operations;
    Combat::HealingContext healing{};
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
    void Heal(Combat::HealthEffects& effects);
};

enum class UnitLoss { fallout, water, expired, hero_expired };

struct UnitLossNotification {
    Simulation::Movement::Id unit;
    UnitLoss cause;
    std::uint32_t type;
    std::int32_t owner;
    PlotCoord location;
    std::optional<std::int32_t> hero_class{};
};

struct UnitEndEffects : Combat::HealthEffects {
    using Id = Simulation::Movement::Id;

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

namespace CityTransfer { struct Player; }
}

namespace GameCore::Player { struct Eras; }
namespace GameCore::Game { struct Eras; }
namespace GameCore::Quests { struct Manager; }
namespace GameCore::AI::Control { struct Manager; }
namespace GameCore::Game::Fallout { struct Manager; }
namespace GameCore::Game { struct HeroesManager; }
namespace Simulation::ImprovementEntry { struct Rules; }
namespace GameCore::Game { struct DiplomaticRelations; }
namespace GameCore::Rules::Diplomacy { struct Instance; }
namespace GameCore::Game::Gossip { struct Manager; }

namespace GameCore::Player {

struct TurnManager {
    Simulation::Movement::Player& player;
    Simulation::ActivationEffects& effects;
    // Without a binding all player-manager calls go to the external provider.
    Simulation::PlayerUpkeep* upkeep = nullptr;
    Simulation::CityEndEffects* city_end = nullptr;
    Simulation::UnitEndEffects* unit_end = nullptr;
    Simulation::UnitStart* unit_start = nullptr;
    Simulation::PlayerCities* completion_cities = nullptr;
    Simulation::ImprovementCapture* improvements = nullptr;
    Eras* player_eras = nullptr;
    GameCore::AI::Control::Manager* ai_control = nullptr;
    GameCore::Random* gameplay = nullptr; // Scheduler supplies the world stream when bound.
    Simulation::CityTransfer::Player* city_transfers = nullptr;
    const GameCore::Game::HeroesManager* hero_manager = nullptr;
    Simulation::ImprovementEntry::Rules* entry = nullptr;
    GameCore::Game::Gossip::Manager* gossip = nullptr; // Uses upkeep->diplomacy on major deactivation.
    GameCore::Random& Gameplay() const;
    TurnManager(Simulation::Movement::Player& owner, Simulation::ActivationEffects& effects,
                      Simulation::PlayerUpkeep* upkeep = nullptr) noexcept;
    static TurnManager Initialize(Simulation::Movement::Player& owner, Simulation::ActivationEffects& effects);
    void Uninitialize() noexcept;
    void Reset() noexcept;

    [[nodiscard]] bool IsBarbarian() const noexcept;
    void SetAttacksRemaining(Simulation::Movement::Id unit, std::int32_t value);
    void RestoreAttacksRemaining(Simulation::Movement::Id unit);
    void SetProcessedTurn(Simulation::Movement::Id unit, bool processed);
    void UpdateInfluenceMap();
    void DoTurnActivate(bool first, const std::function<void()>& on_activation = {});
    [[nodiscard]] bool IsMajor() const noexcept;
    void DoBeginTurn();
    void DoTurn(const Simulation::PlayerTurn& owner);
    void DoTurnDeactivate(const Simulation::PlayerTurn& owner);
    void SetActivityType(Simulation::TurnUnit& unit, std::uint32_t activity, Simulation::UnitEndEffects& end);
    void UnitsDoEndTurn(std::int32_t turn, Simulation::UnitEndEffects& end, const GameCore::Game::Fallout::Manager* fallout = nullptr);
    void DoEndTurn(std::int32_t turn, const GameCore::Game::Fallout::Manager* fallout = nullptr);
    void DoSetTurnComplete(Simulation::PlayerCities& cities, std::uint32_t reason);

public:
    // XP2 declaration 0x2ba0b20
    void Destruct();
};

} // namespace GameCore::Player

namespace Simulation {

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

}

namespace GameCore::Congress { struct Manager; }
namespace GameCore::Game::Climate { struct Manager; }

namespace Simulation {
namespace RandomEvents { struct Manager; }

namespace World {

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
    [[nodiscard]] Id ChooseByWeight(GameCore::Random& gameplay) const noexcept;
    [[nodiscard]] PossibleEvent ChooseEvent(GameCore::Random& gameplay) const;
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
    Simulation::RandomEvents::Manager* manager = nullptr;
    const GameCore::Game::Capabilities::Manager* capabilities = nullptr;

    [[nodiscard]] Id GetRealism() const noexcept;
    [[nodiscard]] std::int32_t GetExpectedGameTurns() const noexcept;
    bool ChangeVolcanoStatus(Id setting, std::int32_t turn, GameCore::Random& gameplay, Effects& effects);
    void DoTurn(std::int32_t turn, GameCore::Random& gameplay, Effects& effects);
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
    GameCore::Congress::Manager* manager = nullptr;
    const GameCore::Game::Capabilities::Manager* capabilities = nullptr;

    const GameCore::Rules::Diplomacy::Instance* diplomacy_rules = nullptr;

    [[nodiscard]] std::int32_t SessionInterval() const;
    void AwardFavor(Effects& effects);
    void DoTurn(Effects& effects);
};

} // namespace World

}

namespace GameCore::Game { struct GreatPeople; }
namespace GameCore::Trade { struct Manager; }
namespace GameCore::Game::Economic { struct Manager; }

namespace Simulation {
namespace Initialization { struct Initializer; }

struct WorldTurnManager {
    GameCore::Random& gameplay;
    World::Effects& effects;
    // Temporary routes are opaque handles in stock container order.
    std::vector<World::Id> temp_routes{};
    bool timeline_initialized = false;
    World::Religion religion{};
    World::Quests quests{};
    World::RandomEvents random_events{};
    World::Congress congress{};
    GameCore::Game::GreatPeople* great_people = nullptr;
    GameCore::Trade::Manager* trade = nullptr;
    GameCore::Game::Eras* game_eras = nullptr;
    GameCore::Quests::Manager* quest_manager = nullptr;
    GameCore::Game::Climate::Manager* climate_manager = nullptr;
    GameCore::Game::Fallout::Manager* fallout = nullptr;
    GameCore::Game::DiplomaticRelations* relations = nullptr;

    // Slots follow the host's live component collection.
    template<class T> struct MapSlot {
        std::uint32_t index = 0;
        T* manager = nullptr;
    };
    MapSlot<GameCore::Map::Feature::Manager> features{};
    MapSlot<GameCore::Map::River::Manager> rivers{};
    GameCore::Game::Economic::Manager* economy = nullptr;
    GameCore::Game::HeroesManager* hero_manager = nullptr;

    Initialization::Initializer* game = nullptr; // Present for the owned XP2 registry.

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

}

namespace GameCore::Messages {

struct GameTurnComplete;

struct PlayerTurnUnready;

} // namespace GameCore::Messages

namespace GameCore::Diplomacy { struct Manager; }

namespace Simulation {

struct TurnNotifications {
    GameCore::Reporting::Notification::Manager& manager;
    NotificationEffects& effects;
    PlayerDecisions decisions{};
    NotificationUpdate update{};
};

}

namespace GameCore::Configuration::Game { struct Instance; }
namespace GameCore::Phase { class Processor; }

namespace Simulation {

struct AutoplayEffects {
    GameCore::Configuration::Game::Instance* config = nullptr;
    std::function<void(std::int32_t)> control_changed{}, local_changed{}, swap_visibility{};
    std::function<void()> restore_visibility{};
    std::function<void(bool)> script{};
    bool visibility_messages_disabled = false;
};

}

namespace GameCore::AI {

enum class ValueHorizon : int { SHORT, STANDARD, LONG, UNITS, NUM_HORIZONS };

enum class InitializationState : int { UNINITIALIZED, INITIALIZING, INITIALIZED, UNINITIALIZING };

struct GlobalAi {
    FAutoArchiveClassContainer<GlobalAi> m_syncArchive{*this, "GlobalAI"};
private:
    using YieldValues = ::Types::Vector<FixedPoint, ::Types::LinearAlloc::Default<1, 0>>;
    FAutoVariable<YieldValues, GlobalAi> m_yieldAdvantage{"m_yieldAdvantage", m_syncArchive};
    FAutoVariable<YieldValues, GlobalAi> m_yieldError{"m_yieldError", m_syncArchive};
    FAutoVariable<unsigned int, GlobalAi> m_numStartingCities{"m_numStartingCities", m_syncArchive};
    FAutoVariable<MayhemTracker, GlobalAi> m_mayhemTracker{"m_mayhemTracker", m_syncArchive}; // 0x158
    FAutoVariable<Control::Factory, GlobalAi> m_controlFactory{"m_controlFactory", m_syncArchive};
public:
    UnitEfficiencyManager m_unitEfficiencies;
    DiplomaticSupport m_diplomaticSupport; // 0x318
    Operation::OperationConditionFunctions m_operationsSupport;
private:
    VictorySupportFunctions m_victorySupport; // 0x3b8
    std::unique_ptr<DiplomaticActionEvaluators> m_diplomaticActionEvaluators; // 0x3e0
    ReligiousManager m_religiousManager; // 0x408
public:
    GameEffectAnalyzer m_effectAnalyzer;
    // Uninitialize publishes state 3 before waiting for role readers.
    std::atomic<InitializationState> m_eState{InitializationState::UNINITIALIZED};
    Simulation::AiIndices indices;
    Simulation::AiJobList job_list;
    Platform::JobListHandle m_aiJobList = job_list.handle;
    bool m_bJobsRunning{};
    bool m_bJobsReleasedGameCoreLock{};
    std::int32_t work_count = 0;
    // Values after speed adjustment at 0x20f6c40. An empty list means
    // the host has not supplied initialization state for valuation yet.
    FixedPointT<8> m_defaultAiDiscount{};
    std::vector<int> m_valueHorizons{};
    using ModList = ::Types::Vector<ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0>>;
    TreeModifierLists m_allianceModifiers[4]; // 0x2c60
    using ProjectModifiers = ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>>;
    using ImprovementModifiers = ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>>;
    using BuildingModifiers = ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>>;
    using UnitAbilityModifiers = ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>>;
    const UnitAbilityModifiers* m_unitAbilityModifiers{};
    const BuildingModifiers* m_buildingModifiers{};
    using DistrictModifiers = ::Types::Vector<ModList, ::Types::LinearAlloc::Default<1, 0>>;
    const DistrictModifiers* m_districtModifiers{};
    const ImprovementModifiers* m_improvementModifiers{};
    const ProjectModifiers* m_projectModifiers{}; // Borrowed from the analyzer owner.

private:
    friend struct Lists::HandlerTest;
    // GlobalAi.h declaration order also controls reverse query destruction.
    Lists::Handler<int> m_favoredAgendaQuery;
    Lists::Handler<bool> m_favoredCivicQuery;
    Lists::Handler<bool> m_favoredPolicyQuery;
    Lists::Handler<int> m_favoredProjectQuery;
    Lists::Handler<int> m_favoredResolutionQuery;
    Lists::Handler<int> m_favoredDiscussionQuery;
    Lists::Handler<bool> m_favoredTechQuery;
    Lists::Handler<TriggeredTreeInfo> m_triggeredBehaviorTreesQuery;
    Lists::Handler<int> m_favoredWonderQuery;
    Lists::Handler<int> m_favoredDistrictQuery;
    Lists::Handler<int> m_favoredCommemorationsQuery;
    BoostSupportFunctions m_boostSupport;
    Lists::Handler<BoostSupport> m_techBoostSupportQuery;
    Lists::Handler<DiplomaticPreference> m_favoredAllianceQuery;
    Lists::Handler<int> m_favoredDiploActionQuery;
    Lists::Handler<CitySiteEvaluation> m_citySiteQuery;
    Lists::Handler<FixedPointT<8>> m_playerPseudoYieldBonusQuery;
    Lists::Handler<FixedPointT<8>> m_scoutUseQuery;
    Lists::Handler<FixedPointT<8>> m_playerYieldBonusQuery;
    Lists::Handler<FixedPointT<8>> m_playerYieldSensitivityQuery;
    Lists::Handler<FixedPointT<8>> m_unitPreferenceQuery;
    Lists::Handler<int> m_citySettlementQuery;
    Lists::Handler<int> m_citySpecializationQuery;
    Lists::Handler<int> m_homelandMoveQuery;
    Lists::Handler<int> m_savingsQuery;
    Lists::Handler<int> m_tacticalMoveQuery;
    Lists::Handler<int> m_operationsQuery;
    Lists::Handler<int> m_perWarOperationsQuery;
    Lists::Handler<int> m_unitPriorityQuery;
    Lists::Handler<int> m_victoryStrategyQuery;
    Lists::Handler<String::Basic> m_cityTriggersQuery;

public:
    // Join outstanding workers before tearing down their shared AI state.
    Platform::JobSet m_aiJobs;
    [[nodiscard]] bool IsProcessingAi() const noexcept;

    Lists::Handler<BoostSupport>& GetTechBoostHandler();
    GameCore::AI::BoostSupportFunctions & GetBoostSupport();
    int GetHorizon(GameCore::AI::ValueHorizon horizon) const;
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetProjectModifierAnalyzers() const;
    const ProjectModifiers& GetProjectModifierAnalyzers() const;
    Lists::Handler<String::Basic>& GetCityEventHandler();
    unsigned int GetNumStartingCities() const;
    GameCore::AI::Control::Factory & GetControlFactory();
    void ProcessAi();
    void EndAiProcessing();
    // XP2 declaration 0x2037ae0
    const GameCore::AI::CongressSupport & GetCongressSupport() const;
    Lists::Handler<bool>& GetCivicsHandler();
    Lists::Handler<bool>& GetPoliciesHandler();
    Lists::Handler<int>& GetResolutionHandler();
    Lists::Handler<int>& GetDiscussionHandler();
    GameCore::AI::GameEffectAnalyzer & GetEffectAnalyzer();
    Lists::Handler<DiplomaticPreference>& GetAllianceHandler();
    Lists::Handler<int>& GetDiploActionHandler();
    GameCore::AI::DiplomaticActionEvaluators & GetDiplomaticActionEvaluators();
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetAllianceModifierAnalyzers(int allianceLevel) const;
    const TreeModifierLists& GetAllianceModifierAnalyzers(int allianceLevel) const;
    const GameCore::AI::DiplomaticSupport & GetDiplomaticSupport() const;
    Lists::Handler<int>& GetSavingsHandler();
    // XP2 declaration 0x20b9ee0
    GameCore::AI::EspionageManager & GetEspionageManager();
    // XP2 declaration 0x20f41d0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x20f42d0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x20f59a0
    static void Construct();
    // XP2 declaration 0x20f6760
    void Destruct();
    void Initialize();
    void OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason);
    // XP2 declaration 0x20f99d0
    void InitArchive();
    void InitializeAiSystems();
    void InitializeAnalyzers();
    void InitializeModifierAnalyzers();
    void Uninitialize();
    void WaitForJobs();
    void InitializeFromStartPositions();
    // XP2 declaration 0x20fafb0
    void InitializePostLoad();
    GameCore::FixedPoint GetAverageYield(GameCore::YieldTypes yield) const;
    GameCore::FixedPoint GetAverageYieldError(GameCore::YieldTypes yield) const;
    void SubmitJob(Platform::Job & job, const char * jobName);
    void RunJobs();
    bool AreJobsRunning() const;
private:
    int m_barbarianLeader = -1;
public:
    static bool HasAiPersonality(const GameCore::Player::Instance * player);
    static GameCore::LeaderTypes GetLeaderType(const GameCore::Player::Instance * player);
    // XP2 declaration 0x20fb190
    static GameCore::AgendaTypes GetHistoricalAgenda(const GameCore::Player::Instance * player);
    static const GameCore::AI::GlobalAi & Get();
    // XP2 declaration 0x20fb210
    static const GameCore::AI::GlobalAi & Get(const GameCore::Game::IInstance * pkGame);
    // XP2 declaration 0x20fb220
    static GameCore::AI::GlobalAi & Edit();
    // XP2 declaration 0x20fb230
    static GameCore::AI::GlobalAi & Edit(GameCore::Game::IInstance * pkGame);
    static bool IsInstanced();
    // XP2 declaration 0x20fb260
    static bool IsInstanced(const GameCore::Game::IInstance * pkGame);
    // XP2 declaration 0x2118e40
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetGovernorModifierAnalyzers() const;
    const std::vector<std::vector<GameCore::AI::ModifierAnalyzer>> & GetGovernorModifierAnalyzers() const;
    // XP2 declaration 0x2118f90
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetGovernorPromotionModifierAnalyzers() const;
    const std::vector<std::vector<GameCore::AI::ModifierAnalyzer>> & GetGovernorPromotionModifierAnalyzers() const;
    Lists::Handler<int>& GetWondersHandler();
    Lists::Handler<int>& GetDistrictsHandler();
    Lists::Handler<int>& GetCitySpecializationHandler();
    Lists::Handler<CitySiteEvaluation>& GetCitySiteHandler();
    Lists::Handler<int>& GetAgendaHandler();
    Lists::Handler<int>& GetCommemorationsHandler();
    Lists::Handler<int>& GetCitySettlementHandler();
    Lists::Handler<int>& GetUnitPriorityHandler();
    Lists::Handler<FixedPointT<8>>& GetYieldBonusHandler();
    Lists::Handler<FixedPointT<8>>& GetYieldSensitivityHandler();
    Lists::Handler<FixedPointT<8>>& GetPseudoYieldBonusHandler();
    Lists::Handler<int>& GetProjectsHandler();
    // XP2 declaration 0x2127d20
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetCommemorationModifierAnalyzers() const;
    const std::vector<std::vector<GameCore::AI::ModifierAnalyzer>> & GetCommemorationModifierAnalyzers() const;
    FixedPointT<8> GetDefaultAiDiscount() const;
    Lists::Handler<int>& GetOperationsHandler();
    Lists::Handler<int>& GetPerWarOperationsHandler();
    Lists::Handler<FixedPointT<8>>& GetUnitPreferenceHandler();
    Lists::Handler<FixedPointT<8>>& GetScoutUseHandler();
    Lists::Handler<int>& GetTacticsMoveHandler();
    Lists::Handler<int>& GetHomelandMoveHandler();
    GameCore::AI::Operation::OperationConditionFunctions & GetOperationsSupport();
    GameCore::AI::ReligiousManager & GetReligiousManager();
    Lists::Handler<bool>& GetTechsHandler();
    const GameCore::AI::UnitEfficiencyManager & GetUnitEfficiencyManager() const;
    bool IsInitialized() const;
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetBuildingModifierAnalyzers() const;
    const BuildingModifiers& GetBuildingModifierAnalyzers() const;
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetDistrictModifierAnalyzers() const;
    const DistrictModifiers& GetDistrictModifierAnalyzers() const;
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetImprovementModifierAnalyzers() const;
    const ImprovementModifiers& GetImprovementModifierAnalyzers() const;
    // XP2 declaration 0x21d6210
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetCongressResolutionOptionOneModifierAnalyzers() const;
    const std::vector<std::vector<GameCore::AI::ModifierAnalyzer>> & GetCongressResolutionOptionOneModifierAnalyzers() const;
    // XP2 declaration 0x21d6220
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetCongressResolutionOptionTwoModifierAnalyzers() const;
    const std::vector<std::vector<GameCore::AI::ModifierAnalyzer>> & GetCongressResolutionOptionTwoModifierAnalyzers() const;
    // XP2 declaration 0x21d6310
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetPolicyModifierAnalyzers() const;
    const std::vector<std::vector<GameCore::AI::ModifierAnalyzer>> & GetPolicyModifierAnalyzers() const;
    // DWARF: const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GetUnitAbilityModifierAnalyzers() const;
    const UnitAbilityModifiers& GetUnitAbilityModifierAnalyzers() const;
    GameCore::AI::VictorySupportFunctions & GetVictorySupport();
    Lists::Handler<int>& GetVictoryStrategyHandler();
    Lists::Handler<TriggeredTreeInfo>& GetTriggeredTreesHandler();
    GameCore::AI::MayhemTracker & GetMayhemTracker();
};

} // namespace GameCore::AI

namespace Simulation {

// Required dependencies for the sequential hotseat path. The caller owns the
// world, policies and message queue. No default upkeep or NPC policy is assumed.
class TurnEffects {
public:
    // If bound, the processor runs XP2 upkeep before the BeginWorldTurn signal.
    WorldTurnManager* world = nullptr;
    GameCore::AI::GlobalAi global_ai{};
    AutoplayEffects autoplay_effects{};
    // Bind the initializer's scratch_turn separately from the 64 playable slots.
    const PlayerTurn* scratch_turn = nullptr;
    GameCore::Diplomacy::Manager* diplomacy = nullptr;
    // For bound slots, use the manager instead of the five player turn hooks.
    std::array<GameCore::Player::TurnManager*, 64> managers{};
    std::array<TurnNotifications*, 64> notifications{};
    // A bound empty list still checks diplomacy and engine unready requests.
    std::array<std::vector<GameCore::Unit::Operations::Manager*>*, 64> automation{};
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
    virtual void WaitForJobs() { global_ai.WaitForJobs(); }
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
    virtual void ReportLastTurnPhaseType(std::uint32_t, GameCore::Configuration::Game::Instance&) {}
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
    virtual void BroadcastGameTurnComplete(GameCore::Messages::GameTurnComplete message) = 0;
    virtual void EndWorldTurn(std::int32_t turn) = 0;
    virtual bool TestAutoPlayEndTurn() = 0;
    virtual void ProcessPendingDiplomacy() = 0;
};

}

namespace GameCore::Game::Autoplay {

struct Manager {
    bool active = false;
    bool pending_change = false;
    bool pending_state = false;
    bool end_turn_signaled = false;
    std::int32_t turns = 0;

    std::int32_t resume_as = -1, observe_as = -1;

    void SetTurns(std::int32_t value) noexcept;
    void SetReturnAsPlayer(std::int32_t id) noexcept;
    void SetObserveAsPlayer(std::int32_t id) noexcept;
    void CheckStateChange(GameCore::Phase::Processor&, const Simulation::AutoplayEffects&);
    void Update(GameCore::Phase::Processor&, const Simulation::AutoplayEffects&);
    void OnPostGameInitialize(bool loaded, GameCore::Phase::Processor&, const Simulation::AutoplayEffects&);
    void SetActive(bool value) noexcept;
    void EndTurn(Simulation::TurnEffects& effects);
    bool operator==(const Manager&) const = default;

public:
    // XP2 declaration 0x28248f0
    static void SetDisableAssertsForAutoplay(bool bState);
    // XP2 declaration 0x2a26a20
    static bool IsActive();
    // XP2 declaration 0x2ca07b0
    static int GetTurns();
    // XP2 declaration 0x2ca07c0
    static GameCore::PlayerTypes GetReturnAsPlayer();
    // XP2 declaration 0x2ca07d0
    static GameCore::PlayerTypes GetObserveAsPlayer();
    // XP2 declaration 0x2ca07e0
    static bool GetDisableAssertsForAutoplay();
};

} // namespace GameCore::Game::Autoplay

namespace GameCore::Definition {

struct TurnSegment {
    static constexpr std::uint32_t single_player = 0xf980657b;
    std::uint32_t hash = single_player;
    bool strategic = true, tactical = true, unready = true;
    std::int32_t base = 30, per_city = 10, per_unit = 5;
    std::optional<std::string> name{};
    [[nodiscard]] const char* GetName() const;
    std::uint32_t collection_index = 0;

    // Linux XP2 RVA 0x295d230
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return collection_index; }
    // Linux XP2 RVA 0x230e380
    [[nodiscard]] std::uint32_t GetTypeHash() const { return hash; }

    [[nodiscard]] std::uint32_t GetTurnSegmentTypeHash() const;
    [[nodiscard]] std::int32_t GetTimeLimit_Base() const;
    [[nodiscard]] std::int32_t GetTimeLimit_PerCity() const;
    [[nodiscard]] std::int32_t GetTimeLimit_PerUnit() const;
    [[nodiscard]] bool IsAllowStrategicCommands() const;
    [[nodiscard]] bool IsAllowTacticalCommands() const;
    [[nodiscard]] bool IsAllowTurnUnready() const;
    bool operator==(const TurnSegment&) const = default;

public:
    void SetName(const char* value);
    void SetSound(const char* value);
    void SetTurnSegmentType(const char * turnSegmentType);
    // XP2 declaration 0x2273130
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetIsAllowStrategicCommands(bool value);
    void SetIsAllowTacticalCommands(bool value);
    void SetIsAllowTurnUnready(bool value);
    void SetTimeLimit_Base(std::int32_t value);
    void SetTimeLimit_PerCity(std::int32_t value);
    void SetTimeLimit_PerUnit(std::int32_t value);
    // XP2 declaration 0x2281080
    // XP2 declaration 0x22810c0
    void Destruct();
    void SetCollectionIndex(std::uint32_t value);
    std::string m_TurnSegmentType{};
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    std::int32_t GetDatabaseRowId() const;
    const char* GetSound() const;

    std::int32_t database_row_id{};
    std::optional<std::string> sound{};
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

public:
    void SetActiveSegmentType(const char* value);
    void SetInactiveSegmentType(const char* value);
    void SetTurnMode(const char* value);
    void SetTurnPhaseType(const char* value);
    // XP2 declaration 0x2272e60
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetID(const std::optional<int>& value);
    void SetPhaseOrder(std::int32_t value);
    // XP2 declaration 0x2281020
    // XP2 declaration 0x2281060
    void Destruct();
    void SetCollectionIndex(std::uint32_t value);
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    std::int32_t GetDatabaseRowId() const;
    void SetActiveSegment(const GameCore::Definition::TurnSegment * activeSegment);
    const GameCore::Definition::TurnSegment* inactive_segment{};
    void SetInactiveSegment(const GameCore::Definition::TurnSegment * inactiveSegment);

    std::int32_t database_row_id{};
    std::string active_segment_type{};
    std::optional<int> id{};
    std::optional<std::string> inactive_segment_type{};
    std::uint32_t inactive_segment_type_hash{};
    std::string turn_mode{};
    std::string turn_phase_type{};
    std::uint32_t collection_index{};
};

} // namespace GameCore::Definition

namespace GameCore::Phase {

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
    std::array<Simulation::PlayerTurn, 64> players{};
    std::int32_t turn = 1;
    std::int32_t phase = -1;
    std::vector<GameCore::Definition::TurnPhase> phases{GameCore::Definition::TurnPhase{}};
    Simulation::World::TurnSegments segments{{{GameCore::Definition::TurnSegment::single_player, 0}}, {false}};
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
    GameCore::Game::Autoplay::Manager autoplay{};

    // XP2 processor records only. Supply the complete segment catalog in segments.indices.
    void WritePlayerProcessor(std::ostream&) const;
    void ReadPlayerProcessor(std::istream&);
    void WritePhaseProcessor(std::ostream&, const Simulation::WorldTurnManager* world = nullptr) const;
    void ReadPhaseProcessor(std::istream&, const GameCore::Configuration::Game::Instance&,
                            Simulation::WorldTurnManager* world = nullptr);
    void Write(std::ostream&, const Simulation::WorldTurnManager* world = nullptr) const;
    void Read(std::istream&, const GameCore::Configuration::Game::Instance&, Simulation::WorldTurnManager* world = nullptr);
    void InitializePostLoad(GameCore::Configuration::Game::Instance&, Simulation::TurnEffects&);
    void PostInitialize(bool loaded, const Simulation::AutoplayEffects&);
    void PlayerTypeChanged(std::int32_t player);
    void SetAsHuman(std::int32_t player, const Simulation::AutoplayEffects&);
    void SetAsAI(std::int32_t player, const Simulation::AutoplayEffects&);
    bool SetLocalPlayerAndObserver(std::int32_t player, std::int32_t observer, bool control,
                                   const Simulation::AutoplayEffects&);
    bool SetLocalObserverTo(std::int32_t observer, const Simulation::AutoplayEffects&);
    bool SetLocalPlayerTo(std::int32_t player, const Simulation::AutoplayEffects&);
    bool SetLocalPlayerToObserver(const Simulation::AutoplayEffects&);

    static bool IsNewTurn(bool new_game, bool turn_complete, bool advance_turn) noexcept;
    [[nodiscard]] bool IsNewTurn() const noexcept;
    [[nodiscard]] std::int32_t ActivePlayer() const;
    [[nodiscard]] bool PlayerDecisionReady(std::int32_t player, bool pending_messages,
                                           bool ai_processing) const noexcept;

    [[nodiscard]] bool IsAiProcessing(Simulation::TurnEffects&) const;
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
    void InitializeTurnPhaseData(std::span<const GameCore::Definition::TurnPhase> definitions, std::uint32_t type);
    [[nodiscard]] const char* GetPhaseName() const;
    [[nodiscard]] bool IsCurrentTurnSegment(std::uint32_t type) const;
    [[nodiscard]] const std::vector<GameCore::Definition::TurnPhase>& GetTurnPhases() const noexcept;
    [[nodiscard]] const GameCore::Definition::TurnPhase* GetCurrentPhaseDefinition() const;
    [[nodiscard]] std::uint32_t GetCurrentTurnSegment() const;
    [[nodiscard]] std::uint32_t GetPhaseTurnMode() const;
    [[nodiscard]] bool HasDynamicTurnPhases() const;
    [[nodiscard]] bool IsAllowStrategicCommands(std::int32_t player) const;
    [[nodiscard]] bool IsAllowTacticalCommands(std::int32_t player) const;
    [[nodiscard]] bool IsAllowTurnUnready(std::int32_t player) const;
    [[nodiscard]] std::int32_t CalcPhaseTimeLimit(Simulation::TurnEffects& effects) const;
    [[nodiscard]] std::int32_t GetPhaseTimeLimit() const noexcept;
    bool ActivateNextTurnPhase(bool& changed, Simulation::TurnEffects& effects);
    void BeginPhase(std::uint32_t previous, Simulation::TurnEffects& effects);
    void DoAutomation(Simulation::TurnEffects& effects);
    void DoAutomation(std::int32_t id, Simulation::TurnEffects& effects);
    void SetSimultaneousTurns(std::int32_t id, bool value, Simulation::TurnEffects& effects);
    void ActivatePlayersAtTurnStart(Simulation::TurnEffects& effects);
    bool ActivateNextPlayer(Simulation::TurnEffects& effects);
    void BeginPlayerTurns(Simulation::TurnEffects& effects);
    void BeginTurn(Simulation::TurnEffects& effects);
    void BeginPlayerPhase(Simulation::TurnEffects& effects);
    void EndPlayerPhase(Simulation::TurnEffects& effects);
    void EndPhase(Simulation::TurnEffects& effects);
    void EndPlayerTurns(Simulation::TurnEffects& effects);
    void EndTurn(Simulation::TurnEffects& effects);
    void SetAIProcessed(Simulation::TurnEffects& effects);
    void SetInitialAIProcessed(std::int32_t player, Simulation::TurnEffects& effects);
    std::vector<std::int32_t> GetPlayersToProcess(Simulation::TurnEffects& effects);
    std::vector<std::int32_t> GetPlayersToDeactivate(Simulation::TurnEffects& effects);
    void Update(Simulation::TurnEffects& effects);
    void GameUpdate(Simulation::TurnEffects& effects);
    [[nodiscard]] bool NeedsTurnAdvance() const noexcept;
    bool SetTurnComplete(std::int32_t id, bool complete, std::uint32_t reason, Simulation::TurnEffects& effects);
    void SetTurnActive(std::int32_t id, bool active, Simulation::TurnEffects& effects);
    void SetPlayerRevived(std::int32_t id, Simulation::TurnEffects& effects);
    void DoTurnActivate(std::int32_t id, Simulation::TurnEffects& effects);
    void DoOverstackedCheck(std::int32_t id, GameCore::Unit::Manager&, const GameCore::Rules::Players::Shared::Instance&) const;
    void DoTurn(std::int32_t id, Simulation::TurnEffects& effects);
    void UpdatePlayer(std::int32_t id, Simulation::TurnEffects& effects);
    void UpdateEndTurnBlockingState(std::int32_t id, Simulation::TurnEffects& effects);
    void DeactivatePlayer(std::int32_t id, Simulation::TurnEffects& effects);
    bool RequestTurnUnready(const Simulation::PlayerTurn& player, std::uint32_t reason, Simulation::TurnEffects& effects) const;
    bool RequestTurnUnready(std::int32_t player, std::uint32_t reason, Simulation::TurnEffects& effects) const;
    bool HandleSendTurnUnready(bool unreadies, Simulation::TurnEffects& effects,
                               const std::function<void(GameCore::Messages::PlayerTurnUnready)>& send) const;
    void ExecutePlayerTurnComplete(std::int32_t player, std::uint32_t reason, bool paused,
                                   Simulation::TurnEffects& effects);

    bool operator==(const Processor&) const = default;

private:
    friend struct GameCore::Game::Autoplay::Manager;
    Simulation::PlayerDecisions CurrentDecisions(std::int32_t id, const Simulation::TurnNotifications& binding) const;
    void SyncDiplomacy(Simulation::TurnEffects& effects) const;
    void ValidateRoster() const;

    std::vector<std::int32_t> LivingPlayers() const;

public:
    // XP2 declaration 0x2a54850
    static void Uninitialize();
    // XP2 declaration 0x2a55340
    static const char * GetPhaseSound();
    [[nodiscard]] const char* GetCurrentTurnSegmentName() const;
};

} // namespace GameCore::Phase

namespace GameCore::Messages {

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
    void Execute(GameCore::Phase::Processor& processor, Simulation::TurnEffects& effects) const;

public:
    // XP2 declaration 0x2d28490
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
    // XP2 declaration 0x2d284c0
    void Destruct();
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
    void Execute(GameCore::Phase::Processor& processor, bool paused, Simulation::TurnEffects& effects) const;

public:
    // XP2 declaration 0x2d28060
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
    // XP2 declaration 0x2d280d0
    void Destruct();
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
    void Execute(GameCore::Phase::Processor& processor, Simulation::TurnEffects& effects) const;

public:
    // XP2 declaration 0x2d23330
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
    // XP2 declaration 0x2d23360
    void Destruct();
};

} // namespace GameCore::Messages
