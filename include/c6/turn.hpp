#pragma once

#include "c6/movement.hpp"
#include "c6/random.hpp"

#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <vector>

namespace c6 {

struct PlayerTurn {
    bool valid = false;
    bool alive = false;
    bool human = false;
    bool major = false;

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

    [[nodiscard]] bool NeedsTurnActivate() const noexcept;
    [[nodiscard]] bool NeedsSequentialActivate(bool simultaneous_turns) const noexcept;
    [[nodiscard]] bool NeedsTurnActivateUpdate() const noexcept;
    [[nodiscard]] bool IsTurnActiveComplete() const noexcept;
    [[nodiscard]] bool IsTurnActiveAndUpdated() const noexcept;
    [[nodiscard]] bool PreviouslyActiveThisTurn() const noexcept;
    [[nodiscard]] bool IsTurnComplete() const noexcept;
    [[nodiscard]] bool IsGameTurnComplete() const noexcept;
    bool SetGameTurnComplete(bool complete) noexcept;
    [[nodiscard]] bool HasProcessedAutomation() const noexcept;
    [[nodiscard]] std::uint32_t GetPhaseUpdateCount() const noexcept;
    [[nodiscard]] std::uint32_t GetTurnUpdateCount() const noexcept;
    [[nodiscard]] std::uint32_t GetAITurnUpdateCount() const noexcept;
    bool operator==(const PlayerTurn&) const = default;
};

// Player-scoped dependencies of TurnManager::DoTurnActivate. Each step is a
// synchronous call. In particular, cities and units here are player managers,
// separate from the subsequent visits to individual objects.
enum class ActivationStep {
    begin_signal, research, tax, deals, culture, religion, great_people_points,
    influence, quests, diplomacy, cities, heroes, congress, espionage,
    reset_resource_consumption, resources, units, governors, trade, stats, log_stats,
    eras, forced_unit_rebase, improvement_captures, resource_maintenance,
    resource_notifications, trade_capacity_notification, end_signal,
    activation_signal, update_influence_map
};

struct ActivationCity {
    std::int32_t owner;
    std::int32_t transfer_player;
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
    void RemoveUnassignedProductionOverflow();
    void DoSetTurnComplete(std::uint32_t reason);
};

struct PlayerTurnManager {
    movement::Player& player;
    ActivationEffects& effects;
    // Without a binding all player-manager calls go to the external provider.
    PlayerUpkeep* upkeep = nullptr;

    [[nodiscard]] bool IsBarbarian() const noexcept;
    void SetAttacksRemaining(movement::Id unit, std::int32_t value);
    void RestoreAttacksRemaining(movement::Id unit);
    void SetProcessedTurn(movement::Id unit, bool processed);
    void DoTurnActivate(bool first);
    void DoSetTurnComplete(PlayerCities& cities, std::uint32_t reason);
};

struct TurnReport {
    enum class Type : std::uint32_t {
        local_active = 0x11c07b90, local_inactive = 0x6e63a083,
        other_active = 0xd7b3572b, other_inactive = 0xf16721cf,
        activated = 0x8953f126, deactivated = 0x6c4dc5c4, paused_completion = 0xa7b85261
    };
    Type type;
    std::int32_t player;
    bool first = false;
    std::uint32_t subtype = 0;
    bool operator==(const TurnReport&) const = default;
};

namespace world {

using Id = std::int32_t;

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

struct Effects;

struct Volcano {
    Id type;
    Id plot;
    std::int32_t active_since = -1;
    [[nodiscard]] bool IsActive() const noexcept;
};

struct NaturalWonderVolcano {
    Id feature;
    [[nodiscard]] bool IsActive() const noexcept;
};

struct Volcanoes {
    std::vector<Volcano> normal;
    std::vector<NaturalWonderVolcano> wonders;

    [[nodiscard]] std::int32_t GetNumNormalVolcanoes(bool named_only) const noexcept;
    [[nodiscard]] std::int32_t GetNumActiveVolcanoes() const noexcept;
    [[nodiscard]] std::int32_t GetPercentVolcanoesActive() const noexcept;
    void SetVolcanoActive(bool named_only, std::int32_t turn, Random& gameplay, Effects& effects);
    void SetVolcanoInactive(bool named_only, Random& gameplay, Effects& effects);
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

    [[nodiscard]] Id GetRealism() const noexcept;
    [[nodiscard]] std::int32_t GetExpectedGameTurns() const noexcept;
    bool ChangeVolcanoStatus(Id setting, std::int32_t turn, Random& gameplay, Effects& effects);
    void DoTurn(std::int32_t turn, Random& gameplay, Effects& effects);
};

struct TurnSegments {
    // The host supplies Types::GetIndex results and the live disabled flags.
    std::map<std::uint32_t, Id> indices;
    std::vector<bool> disabled;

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

    void AwardFavor(Effects& effects);
    void DoTurn(Effects& effects);
};

} // namespace world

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

    void MapDoTurn();
    std::uint32_t ClearTempRoutes();
    void TradeDoTurn();
    void GreatPeopleDoTurn();
    void FalloutDoTurn();
    void EconomicDoTurn();
    void BaseDoBeginTurn() noexcept;
    void DoBeginTurn(std::int32_t turn);
};

// Required dependencies for the sequential hotseat path. The caller owns the
// world, policies and message queue. No default upkeep or NPC policy is assumed.
class TurnEffects {
public:
    // If bound, the processor runs XP2 upkeep before the BeginWorldTurn signal.
    WorldTurnManager* world = nullptr;

    virtual ~TurnEffects() = default;
    virtual void BeginPlayerTurn(std::int32_t player) = 0;
    virtual void BeginWorldTurn(std::int32_t turn) = 0;
    virtual void BeginPhase(std::int32_t phase) = 0;
    virtual void DoTurnActivate(std::int32_t player, bool first) = 0;
    virtual void DoTurn(std::int32_t player) = 0;
    virtual void DoInactiveAITurn(std::int32_t player) = 0;
    virtual void ReportTurn(TurnReport report) = 0;
    virtual std::int32_t EndTurnBlockingState(std::int32_t player, bool refresh) = 0;
    virtual bool IsDoneTurn(std::int32_t npc) = 0;
    virtual void DoSetTurnComplete(std::int32_t player, std::uint32_t reason) = 0;
    // True when automation successfully requested turn unready.
    virtual bool DoAutomation(std::int32_t player) = 0;
    virtual void DoTurnDeactivate(std::int32_t player) = 0;
    virtual void EndPhase(std::int32_t phase) = 0;
    virtual void EndPlayerTurn(std::int32_t player) = 0;
    virtual void EndWorldTurn(std::int32_t turn) = 0;
    virtual void ProcessPendingDiplomacy() = 0;
};

class Processor {
public:
    // Identity turn order, exactly one sequential phase, no out-of-turn work.
    std::array<PlayerTurn, 64> players{};
    std::int32_t turn = 1;
    std::int32_t phase = -1;
    std::int32_t local_player = -1;
    bool new_game = true;
    bool turn_complete = false;
    bool advance_turn = false;
    bool needs_update = false;
    bool human_first_activated = false;
    std::uint32_t active_count = 0;
    bool hotseat = true;

    static bool IsNewTurn(bool new_game, bool turn_complete, bool advance_turn) noexcept;
    [[nodiscard]] bool IsNewTurn() const noexcept;
    [[nodiscard]] std::int32_t ActivePlayer() const;
    [[nodiscard]] bool PlayerDecisionReady(std::int32_t player, bool pending_messages,
                                           bool ai_processing) const noexcept;

    void BeginTurn(TurnEffects& effects);
    void EndTurn(TurnEffects& effects);
    void Update(TurnEffects& effects);
    void GameUpdate(TurnEffects& effects);
    [[nodiscard]] bool NeedsTurnAdvance() const noexcept;
    bool SetTurnComplete(std::int32_t id, bool complete, std::uint32_t reason, TurnEffects& effects);
    void SetTurnActive(std::int32_t id, bool active, TurnEffects& effects);
    void DoTurnActivate(std::int32_t id, TurnEffects& effects);
    void DoTurn(std::int32_t id, TurnEffects& effects);
    void UpdatePlayer(std::int32_t id, TurnEffects& effects);
    void DeactivatePlayer(std::int32_t id, TurnEffects& effects);
    void ExecutePlayerTurnComplete(std::int32_t player, std::uint32_t reason, bool paused,
                                   TurnEffects& effects);

    bool operator==(const Processor&) const = default;

private:
    void ValidateRoster() const;
    void BeginTurn(TurnEffects& effects, bool from_update);
    void ActivateNextPlayer(TurnEffects& effects);
    void DoAutomation(std::int32_t id, TurnEffects& effects);
    void FinishPhase(TurnEffects& effects);
};

// Delivery is distinct from the driver's active-player request checks.
struct PlayerTurnComplete {
    std::int32_t player;
    std::uint32_t reason;
    void Execute(Processor& processor, bool paused, TurnEffects& effects) const;
};

struct GameTurnComplete {
    std::int32_t player;
    void Execute(Processor& processor, TurnEffects& effects) const;
};

} // namespace c6
