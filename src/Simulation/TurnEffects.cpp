#include "Simulation/TurnEffects.hpp"
#include "Simulation/PlayerDecisions.hpp"

namespace Simulation {

bool TurnEffects::EngineWantsUnready(std::int32_t) { return false; }

void TurnEffects::EngineRequest(std::uint32_t) {}

bool TurnEffects::ApproveTurnUnready(std::int32_t, std::uint32_t) { return false; }

std::span<const UnitDecision> TurnEffects::Decisions(std::int32_t id) {
    return notifications[id] ? notifications[id]->decisions.units : std::span<const UnitDecision>{};
}

bool TurnEffects::HasOutOfTurnProcessing(std::int32_t) { return false; }

void TurnEffects::ValidatePending(std::int32_t) {}

bool TurnEffects::HasPendingSessionStatements(std::int32_t, std::int32_t) { return false; }

bool TurnEffects::HasPendingControlStatements(std::int32_t, std::int32_t) { return false; }

bool TurnEffects::HasPendingAction(std::int32_t, std::int32_t) { return false; }

bool TurnEffects::HasPendingDeal(std::int32_t, std::int32_t) { return false; }

bool TurnEffects::HasOpenControlSession(std::int32_t) { return false; }

bool TurnEffects::HasOpenSession(std::int32_t, std::int32_t) { return false; }

void TurnEffects::WaitForJobs() { global_ai.WaitForJobs(); }

bool TurnEffects::IsAtWarWithHumans(std::int32_t) { return false; }

void TurnEffects::TurnModeNotification(std::int32_t, std::uint32_t) {}

std::uint32_t TurnEffects::PhaseCityCount(std::int32_t id) {
    return managers[id] ? managers[id]->effects.CityOrder().size() : 0;
}

std::uint32_t TurnEffects::PhaseUnitCount(std::int32_t id) {
    return managers[id] ? managers[id]->effects.UnitOrder().size() : 0;
}

bool TurnEffects::HasPhaseBlocker(std::int32_t, std::uint32_t) { return false; }

void TurnEffects::BeginPhase(std::uint32_t, std::int32_t phase) { BeginPhase(phase); }

void TurnEffects::ReportLastTurnPhaseType(std::uint32_t, GameCore::Configuration::Game::Instance&) {}

} // namespace Simulation
