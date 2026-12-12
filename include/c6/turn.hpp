#pragma once

#include "c6/movement.hpp"

#include <array>
#include <cstdint>
#include <span>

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

// Required dependencies for the sequential hotseat path. The caller owns the
// world, policies and message queue. No default upkeep or NPC policy is assumed.
class TurnEffects {
public:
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
