#pragma once

#include <array>
#include <cstdint>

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
    [[nodiscard]] bool NeedsTurnActivateUpdate() const noexcept;
    [[nodiscard]] bool IsTurnActiveComplete() const noexcept;
    [[nodiscard]] bool IsTurnActiveAndUpdated() const noexcept;
    [[nodiscard]] bool PreviouslyActiveThisTurn() const noexcept;
    bool operator==(const PlayerTurn&) const = default;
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

    static bool IsNewTurn(bool new_game, bool turn_complete, bool advance_turn) noexcept;
    [[nodiscard]] bool IsNewTurn() const noexcept;
    [[nodiscard]] std::int32_t ActivePlayer() const;
    [[nodiscard]] bool PlayerDecisionReady(std::int32_t player, bool pending_messages,
                                           bool ai_processing) const noexcept;

    void BeginTurn(TurnEffects& effects);
    void EndTurn(TurnEffects& effects);
    void Update(TurnEffects& effects);
    void ExecutePlayerTurnComplete(std::int32_t player, std::uint32_t reason, bool paused,
                                   TurnEffects& effects);

    bool operator==(const Processor&) const = default;

private:
    void ValidateRoster() const;
    void BeginTurn(TurnEffects& effects, bool from_update);
    void ActivatePlayer(std::int32_t id);
    void ActivateNextPlayer();
    void DoAutomation(std::int32_t id, TurnEffects& effects);
    void FinishPhase(TurnEffects& effects);
    void UpdatePlayer(std::int32_t id, TurnEffects& effects);
    void DeactivatePlayer(std::int32_t id, TurnEffects& effects);
};

} // namespace c6
