#pragma once

#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Player/Processor.hpp"

#include <array>
#include <cstdint>
#include <span>
#include <vector>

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

} // namespace Simulation
