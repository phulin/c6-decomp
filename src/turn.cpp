#include "c6/turn.hpp"
#include "c6/upkeep.hpp"
#include "c6/production.hpp"

#include <algorithm>
#include <iterator>
#include <limits>
#include <stdexcept>
#include <vector>

namespace c6 {

// Linux XP2 RVA 0x2b5bb60
bool PlayerTurn::IsTurnComplete() const noexcept {
    return turn_complete;
}

// Linux XP2 RVA 0x2b5bb80
bool PlayerTurn::IsGameTurnComplete() const noexcept {
    return game_turn_complete;
}

// Linux XP2 RVA 0x2b5bba0
bool PlayerTurn::SetGameTurnComplete(bool complete) noexcept {
    game_turn_complete = complete;
    return true;
}

// Linux XP2 RVA 0x2b5c230
bool PlayerTurn::HasProcessedAutomation() const noexcept {
    return automation_processed;
}

// Linux XP2 RVA 0x2b5bd10
std::uint32_t PlayerTurn::GetPhaseUpdateCount() const noexcept {
    return phase_updates;
}

// Linux XP2 RVA 0x2b5bd30
std::uint32_t PlayerTurn::GetTurnUpdateCount() const noexcept {
    return turn_updates;
}

// Linux XP2 RVA 0x2b5bd50
std::uint32_t PlayerTurn::GetAITurnUpdateCount() const noexcept {
    return ai_updates;
}

// Linux XP2 RVA 0x2b5bbf0
bool PlayerTurn::NeedsTurnActivate() const noexcept {
    return alive && !active && needs_activation;
}

// Linux XP2 RVA 0x2b5bce0
bool PlayerTurn::NeedsSequentialActivate(bool simultaneous_turns) const noexcept {
    return NeedsTurnActivate() && !simultaneous_turns;
}

// Linux XP2 RVA 0x2b5bc30
bool PlayerTurn::NeedsTurnActivateUpdate() const noexcept {
    return alive && active && needs_activation_event;
}

// Linux XP2 RVA 0x2b316e0
bool PlayerTurn::IsTurnActiveComplete() const noexcept {
    return active && !NeedsTurnActivateUpdate();
}

// Linux XP2 RVA 0x2b5bc70
bool PlayerTurn::IsTurnActiveAndUpdated() const noexcept {
    return alive && active && !needs_activation_event;
}

// Linux XP2 RVA 0x2b5bbc0
bool PlayerTurn::PreviouslyActiveThisTurn() const noexcept {
    return !needs_activation_event && !active;
}

// Linux XP2 RVA 0x2b31590
bool PlayerTurnManager::IsBarbarian() const noexcept {
    return player.civilization_level == 0xd959ec24u;
}

// Linux XP2 RVA 0x2c27eb0
void PlayerTurnManager::SetAttacksRemaining(movement::Id id, std::int32_t value) {
    auto& unit = player.units.at(id);
    if (unit.attacks_remaining != value) {
        unit.attacks_remaining = value;
        effects.ReportAttacksRemaining(id, unit.attacks_remaining);
    }
}

// Linux XP2 RVA 0x26af860
void PlayerTurnManager::RestoreAttacksRemaining(movement::Id id) {
    SetAttacksRemaining(id, player.units.at(id).GetMaxNumAttacks());
}

// Linux XP2 RVA 0x2c27f70
void PlayerTurnManager::SetProcessedTurn(movement::Id id, bool processed) {
    auto& flag = effects.ProcessedTurn(id);
    if (flag != processed) {
        flag = processed;
        if (flag) {
            effects.ReportProcessedTurn(id);
        }
    }
}

// Linux XP2 RVA 0x2ba0b60
void PlayerTurnManager::DoTurnActivate(bool first) {
    using enum ActivationStep;
    if (first) {
        effects.Run(begin_signal);
        effects.CalculateScore(false);
        if (!IsBarbarian()) {
            for (auto step : {research, tax, deals, culture, religion, great_people_points,
                              influence, quests, diplomacy, cities, heroes, congress, espionage,
                              reset_resource_consumption, resources, units, governors, trade,
                              stats, log_stats}) {
                if (!upkeep) {
                    effects.Run(step);
                    continue;
                }
                auto& u = *upkeep;
                switch (step) {
                case research:
                    u.techs.DoResearch(u.tech_rules, u.science_q8);
                    break;
                case tax:
                    (void)u.treasury.DoTaxForGold(u.gold, u.disband);
                    break;
                case culture:
                    u.culture.DoCulture(u.civic_rules, u.culture_q8, u.anarchy_ended,
                                        u.dark_or_golden_age_started);
                    break;
                case influence:
                    u.influence.AccrueTurn(u.influence_context, u.observe_influence);
                    break;
                case resources:
                    u.resources.DoTurnActivate(u.resource_cities, u.resource_effects);
                    break;
                default:
                    effects.Run(step);
                    break;
                }
            }
        }
        effects.Run(eras);
        effects.Run(forced_unit_rebase);
        effects.Run(improvement_captures);

        // XP2 defers transfers by ID. Later city work can change both the
        // owner and the transfer target of an already visited city.
        std::vector<std::uint32_t> transfers;
        for (std::size_t i = 0;; ++i) {
            const auto order = effects.CityOrder();
            if (i >= order.size()) {
                break;
            }
            const auto id = order[i];
            if (const auto* city = effects.FindCity(id)) {
                effects.ActivateCity(id);
                if (city->transfer_player != -1) {
                    transfers.push_back(id);
                }
            }
        }
        for (const auto id : transfers) {
            if (const auto* city = effects.FindCity(id); city && city->owner != -1) {
                effects.TransferCityByCulturalIdentity(id, city->transfer_player);
            }
        }

        if (!IsBarbarian()) {
            if (upkeep) {
                upkeep->resources.PayResourceMaintenanceCosts(upkeep->building_costs,
                                                              upkeep->resource_effects);
            } else {
                effects.Run(resource_maintenance);
            }
            effects.Run(resource_notifications);
            effects.Run(trade_capacity_notification);
        }

        for (std::size_t i = 0;; ++i) {
            const auto order = effects.UnitOrder();
            if (i >= order.size()) {
                break;
            }
            const auto id = order[i];
            player.RestoreUnitMovement(id, effects);
            RestoreAttacksRemaining(id);
            effects.TurnStartCheck(id);
            effects.CheckPromoteNotification(id);
            SetProcessedTurn(id, false);
        }
        // Only the formation pass retains its end. Members already ran above.
        for (const auto id : effects.FormationOrder()) {
            player.RestoreMovement(id, effects);
        }
        effects.Run(end_signal);
    }
    effects.Run(activation_signal);
    effects.Run(update_influence_map);
    effects.ActivateAIControl(true);
}

bool Processor::IsNewTurn() const noexcept {
    return IsNewTurn(new_game, turn_complete, advance_turn);
}

std::int32_t Processor::ActivePlayer() const {
    std::int32_t active = -1;
    for (std::int32_t id = 0; id < std::ssize(players); ++id) {
        if (players[id].active) {
            if (active != -1) {
                throw std::invalid_argument("simultaneous activation is unsupported");
            }
            active = id;
        }
    }
    return active;
}

bool Processor::PlayerDecisionReady(std::int32_t id, bool pending_messages,
                                    bool ai_processing) const noexcept {
    if (id < 0 || id >= std::ssize(players) || id != local_player) {
        return false;
    }
    const auto& player = players[id];
    return player.human && player.IsTurnActiveComplete() && !pending_messages && !needs_update &&
           !ai_processing && !advance_turn && !turn_complete && !IsNewTurn();
}

void Processor::ValidateRoster() const {
    bool alive_major = false;
    for (const auto& player : players) {
        if ((player.alive && !player.valid) || (player.active && !player.alive)) {
            throw std::invalid_argument("invalid turn player state");
        }
        alive_major |= player.alive && player.major;
    }
    if (!alive_major) {
        throw std::invalid_argument("turn processing without a living major is unsupported");
    }
}

// Linux XP2 RVA 0x2b5adc0
void Processor::SetTurnActive(std::int32_t id, bool active, TurnEffects& effects) {
    auto& player = players.at(id);
    if (player.active == active) {
        return;
    }
    active_count += active ? 1u : -1u;
    player.active = active;
    player.automation_processed = false;
    if (active) {
        player.turn_complete = false;
        player.needs_activation = false;
        player.needs_activation_event = true;
        if (player.human) {
            human_first_activated = true;
            if (hotseat) {
                local_player = id;
            }
        }
    }
    using enum TurnReport::Type;
    const auto type = id == local_player ? (active ? local_active : local_inactive)
                                         : (active ? other_active : other_inactive);
    effects.ReportTurn({type, id});
}

// Partial. Sequential scan only. The scheduler handles phase transitions separately.
// Linux XP2 RVA 0x2a0bf90
void Processor::ActivateNextPlayer(TurnEffects& effects) {
    for (std::int32_t id = 0; id < std::ssize(players); ++id) {
        const auto& player = players[id];
        if (player.valid && player.NeedsSequentialActivate(/*simultaneous_turns=*/false)) {
            SetTurnActive(id, true, effects);
            return;
        }
    }
}

void Processor::BeginTurn(TurnEffects& effects) {
    BeginTurn(effects, false);
}

void Processor::BeginTurn(TurnEffects& effects, bool from_update) {
    ValidateRoster();
    if (!IsNewTurn() || ActivePlayer() != -1 || phase != -1) {
        throw std::invalid_argument("cannot begin turn during an activation or phase");
    }
    if (advance_turn && turn == std::numeric_limits<std::int32_t>::max()) {
        throw std::invalid_argument("turn number exceeds the supported range");
    }

    if (from_update) {
        needs_update = false;
    }
    human_first_activated = false;
    for (std::int32_t id = 0; id < std::ssize(players); ++id) {
        auto& player = players[id];
        player.needs_activation_event = true;
        player.first_activation = true;
        player.needs_activation = true;
        player.automation_processed = false;
        player.turn_complete = false;
        player.game_turn_complete = false;
        player.turn_updates = 0;
        player.ai_updates = 0;
        if (player.valid) {
            player.blocking_state = 0;
        }
        if (player.alive) {
            effects.BeginPlayerTurn(id);
        }
    }

    phase = -1;
    if (advance_turn) {
        ++turn;
    }
    effects.BeginWorldTurn(turn);
    phase = 0;
    for (auto& player : players) {
        player.phase_updates = 0;
    }
    effects.BeginPhase(phase);
    ActivateNextPlayer(effects);
    turn_complete = false;
    advance_turn = false;
    new_game = false;
}

void Processor::EndTurn(TurnEffects& effects) {
    ValidateRoster();
    if (phase != 0 || IsNewTurn() || ActivePlayer() != -1 ||
        std::ranges::any_of(players, &PlayerTurn::NeedsTurnActivate)) {
        throw std::invalid_argument("cannot end turn with outstanding player activations");
    }

    advance_turn = true;
    turn_complete = true;
    for (std::int32_t id = 0; id < std::ssize(players); ++id) {
        if (players[id].alive) {
            effects.EndPlayerTurn(id);
        }
    }
    phase = -1;
    effects.EndWorldTurn(turn);
}

// Linux XP2 RVA 0x2b5ac00
void Processor::DoTurnActivate(std::int32_t id, TurnEffects& effects) {
    auto& player = players.at(id);
    if (player.needs_activation_event) {
        const bool first = player.first_activation;
        player.first_activation = false;
        player.needs_activation_event = false;
        effects.DoTurnActivate(id, first);
        effects.ReportTurn({TurnReport::Type::activated, id, first});
    }
}

// Linux XP2 RVA 0x2b5acb0
void Processor::DoTurn(std::int32_t id, TurnEffects& effects) {
    auto& player = players.at(id);
    effects.DoTurn(id);
    ++player.phase_updates;
    ++player.turn_updates;
    if (!player.human) {
        ++player.ai_updates;
    }
}

// Linux XP2 RVA 0x2b5c720
void Processor::UpdatePlayer(std::int32_t id, TurnEffects& effects) {
    auto& player = players.at(id);
    if (!player.active) {
        effects.DoInactiveAITurn(id);
        return;
    }
    DoTurnActivate(id, effects);
    DoTurn(id, effects);
    if (player.GetPhaseUpdateCount() == 1) {
        player.blocking_state = -1;
    }
    player.blocking_state = effects.EndTurnBlockingState(id, !player.turn_complete);
}

void Processor::DoAutomation(std::int32_t id, TurnEffects& effects) {
    auto& player = players[id];
    if (player.HasProcessedAutomation()) {
        return;
    }
    if (player.alive && effects.DoAutomation(id)) {
        SetTurnActive(id, true, effects);
    }
    player.automation_processed = !player.alive || player.turn_complete || !player.human;
}

// Linux XP2 RVA 0x2b5ad20
void Processor::DeactivatePlayer(std::int32_t id, TurnEffects& effects) {
    auto& player = players.at(id);
    SetTurnActive(id, false, effects);
    DoAutomation(id, effects);
    if (player.active) {
        // Automation reactivated the player in the same activation.
        player.needs_activation_event = false;
        effects.ReportTurn({TurnReport::Type::activated, id, false, 0x07085d90});
    } else {
        effects.DoTurnDeactivate(id);
        effects.ReportTurn({TurnReport::Type::deactivated, id});
    }
}

void Processor::FinishPhase(TurnEffects& effects) {
    // The sequential tactical phase gives unfinished automation another pass.
    for (std::int32_t id = 0; id < std::ssize(players); ++id) {
        const auto& player = players[id];
        if (!player.valid) {
            continue;
        }
        DoAutomation(id, effects);
        if (player.active) {
            return;
        }
        if (!player.automation_processed) {
            break;
        }
    }
    effects.EndPhase(phase);
    EndTurn(effects);
}

void Processor::Update(TurnEffects& effects) {
    std::int32_t active;
    if (IsNewTurn()) {
        BeginTurn(effects, true);
        active = ActivePlayer();
        // The initial human activation yields before the first player update.
        if (active != -1 && players[active].human) {
            return;
        }
    } else {
        ValidateRoster();
        active = ActivePlayer();
        if (phase != 0 || active == -1) {
            throw std::invalid_argument("expected one active player in the sequential phase");
        }
        needs_update = false;
    }

    // An active NPC can consume up to 100 iterations in one GameCore update.
    // A newly queued message waits until control returns to the caller.
    for (int pass = 0; pass < 100 && active != -1; ++pass) {
        UpdatePlayer(active, effects);
        const auto& player = players[active];
        if (player.IsTurnComplete() || player.IsGameTurnComplete() ||
            (!player.human && effects.IsDoneTurn(active))) {
            DeactivatePlayer(active, effects);
        }

        if (!player.active) {
            ActivateNextPlayer(effects);
            if (ActivePlayer() == -1) {
                FinishPhase(effects);
            }
            return;
        }
        if (player.human) {
            return;
        }
    }
}

// Linux XP2 RVA 0x2a5b570
void PlayerCities::RemoveUnassignedProductionOverflow() {
    for (auto* queue : queues) {
        const auto& read = *queue;
        if (!read.Front()) {
            queue->ClearOverflow();
        }
    }
}

// Linux XP2 RVA 0x2a5b640
void PlayerCities::DoSetTurnComplete(std::uint32_t reason) {
    constexpr std::uint32_t user_forced = 0x720b6468, timer_expired = 0x4601eac9;
    if ((reason == user_forced || reason == timer_expired) && owner.human) {
        RemoveUnassignedProductionOverflow();
    }
}

// Linux XP2 RVA 0x2ba17b0
void PlayerTurnManager::DoSetTurnComplete(PlayerCities& cities, std::uint32_t reason) {
    cities.DoSetTurnComplete(reason);
}

// Linux XP2 RVA 0x2b5b840
bool Processor::SetTurnComplete(std::int32_t id, bool complete, std::uint32_t reason,
                                TurnEffects& effects) {
    auto& player = players.at(id);
    player.turn_complete = complete;
    if (complete) {
        // The receiver is always the completing player. A hook can change
        // either the roster or the sender's life state during iteration.
        for (const auto& slot : players) {
            if (slot.valid && player.alive) {
                effects.DoSetTurnComplete(id, reason);
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2661ba0
void Processor::GameUpdate(TurnEffects& effects) {
    Update(effects);
    effects.ProcessPendingDiplomacy();
}

// Linux XP2 RVA 0x2a0d4c0
bool Processor::NeedsTurnAdvance() const noexcept {
    return advance_turn;
}

// Linux XP2 RVA 0x2d27b50
void PlayerTurnComplete::Execute(Processor& processor, bool paused, TurnEffects& effects) const {
    if (player < 0 || player >= std::ssize(processor.players)) {
        return;
    }
    const auto& sender = processor.players[player];
    if (sender.human && paused) {
        effects.ReportTurn({TurnReport::Type::paused_completion, player});
        return;
    }
    if (sender.IsTurnComplete()) {
        return;
    }
    processor.SetTurnComplete(player, true, reason, effects);
    processor.GameUpdate(effects);
    if (sender.active) {
        processor.GameUpdate(effects);
    }
}

// Linux XP2 RVA 0x2d232b0
void GameTurnComplete::Execute(Processor& processor, TurnEffects& effects) const {
    if (processor.NeedsTurnAdvance() || player < 0 || player >= std::ssize(processor.players)) {
        return;
    }
    const auto& sender = processor.players[player];
    processor.players[player].SetGameTurnComplete(true);
    processor.GameUpdate(effects);
    if (sender.active) {
        processor.GameUpdate(effects);
    }
}

void Processor::ExecutePlayerTurnComplete(std::int32_t id, std::uint32_t reason, bool paused,
                                          TurnEffects& effects) {
    if (id < 0 || id >= std::ssize(players) || !players[id].valid) {
        throw std::invalid_argument("invalid turn owner");
    }
    auto& player = players[id];
    if (player.human && paused) {
        throw std::invalid_argument("cannot end a human turn while paused");
    }
    if (player.turn_complete) {
        throw std::invalid_argument("player turn already complete");
    }
    ValidateRoster();
    if (ActivePlayer() != id || phase != 0 || IsNewTurn()) {
        throw std::invalid_argument("only active sequential turn requests are supported");
    }
    PlayerTurnComplete{id, reason}.Execute(*this, paused, effects);
}

} // namespace c6
