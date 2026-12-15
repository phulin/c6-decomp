#pragma once

#include <cstdint>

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

} // namespace Simulation
