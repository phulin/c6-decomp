#include "Types/StaticArray.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/TurnManager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Game/Processor.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"

namespace GameCore::Player {

static ::Types::StaticArray<bool, 64> ms_abNeedsTurnActivateEvent;
static ::Types::StaticArray<bool, 64> ms_abNeedsFirstTurnActivate;
static ::Types::StaticArray<bool, 64> ms_abNeedsTurnActivate;
static ::Types::StaticArray<bool, 64> ms_abProcessedTurnAutomation;
static ::Types::StaticArray<bool, 64> ms_abIsTurnComplete;
static ::Types::StaticArray<bool, 64> ms_abIsGameTurnComplete;
static ::Types::StaticArray<uint, 64> ms_UpdatesThisPhase;
static ::Types::StaticArray<uint, 64> ms_UpdatesThisTurn;
static ::Types::StaticArray<uint, 64> ms_AIUpdatesThisTurn;
static uint ms_uiActiveCount;
static bool ms_humanFirstActivated;
static PlayerTypes ms_ePlayerProcessingAutomation;

// Linux XP2 RVA 0x27a9f20
Processor::UnitCounts::UnitCounts() {
    m_uiTotalUnits = m_uiCanMoveCount = m_uiAutomatedMoveCount = m_uiNeedsAttentionCount = 0;
}

// Linux XP2 RVA 0x2b5a7b0
void Processor::Initialize(Game::Instance * pkGame) {
    ms_humanFirstActivated = false;
    ms_uiActiveCount = 0;
    ms_ePlayerProcessingAutomation = PlayerTypes::NO_PLAYER;
    for (uint i = 0; i < 64; ++i) {
        ms_abNeedsTurnActivateEvent[i] = true;
        ms_abNeedsFirstTurnActivate[i] = true;
        ms_abNeedsTurnActivate[i] = true;
        ms_abProcessedTurnAutomation[i] = false;
        ms_abIsTurnComplete[i] = false;
        ms_abIsGameTurnComplete[i] = false;
        ms_UpdatesThisPhase[i] = 0;
        ms_UpdatesThisTurn[i] = 0;
        ms_AIUpdatesThisTurn[i] = 0;
    }
}

// Linux XP2 RVA 0x2b5b7d0
void Processor::SetNeedsTurnActivate(Instance & kPlayer, bool bState) {
    ms_abNeedsTurnActivate[static_cast<long>(kPlayer.GetID())] = bState;
}

// Linux XP2 RVA 0x2b5adc0
void Processor::SetTurnActive(Instance & kPlayer, bool bState) {
    if (kPlayer.IsTurnActive() == bState) return;

    ms_uiActiveCount += bState ? 1u : static_cast<uint>(-1);
    CopyAssignment(kPlayer.m_bIsTurnActive, bState);

    ms_abProcessedTurnAutomation[static_cast<long>(kPlayer.GetID())] = false;
    if (bState) {
        ms_abIsTurnComplete[static_cast<long>(kPlayer.GetID())] = false;
        ms_abNeedsTurnActivate[static_cast<long>(kPlayer.GetID())] = false;
        ms_abNeedsTurnActivateEvent[static_cast<long>(kPlayer.GetID())] = true;

        if (!ms_humanFirstActivated && kPlayer.IsHuman()) {
            ms_humanFirstActivated = true;
        }
        if (GameCore::Context::Globals::GetConfiguration()->IsHotseat() && kPlayer.IsHuman()) {
            GameCore::Context::Globals::GetGame()->GetPlayerManager().SetLocalPlayerTo(kPlayer.GetID());
        }
    }

    const uint eventType = kPlayer.GetID() == GameCore::Context::Globals::GetLocalPlayer()
        ? (bState ? 0x11c07b90u : 0x6e63a083u)
        : (bState ? 0xd7b3572bu : 0xf16721cfu);
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(eventType),
                                     static_cast<int>(kPlayer.GetID()));
}

// Linux XP2 RVA 0x2b5b7f0
void Processor::SetPlayerRevived(Instance & kPlayer) {
    SetTurnComplete(kPlayer, true, Events::TurnRequest::RequestSubTypes::NONE);
    ms_abProcessedTurnAutomation[static_cast<long>(kPlayer.GetID())] = true;
    ms_abNeedsTurnActivate[static_cast<long>(kPlayer.GetID())] = false;
}

// Linux XP2 RVA 0x2b5bb60
bool Processor::IsTurnComplete(const Instance & kPlayer) {
    return ms_abIsTurnComplete[static_cast<long>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bb80
bool Processor::IsGameTurnComplete(Instance & kPlayer) {
    return ms_abIsGameTurnComplete[static_cast<long>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bba0
bool Processor::SetGameTurnComplete(Instance & kPlayer, bool bState) {
    ms_abIsGameTurnComplete[static_cast<long>(kPlayer.GetID())] = bState;
    return true;
}

// Linux XP2 RVA 0x2b5bbc0
bool Processor::PreviouslyActiveThisTurn(Instance & kPlayer) {
    return !ms_abNeedsTurnActivateEvent[static_cast<long>(kPlayer.GetID())] && !kPlayer.IsTurnActive();
}

// Linux XP2 RVA 0x2b5bbf0
bool Processor::NeedsTurnActivate(const Instance & kPlayer) {
    if (kPlayer.IsAlive()) {
        if (!kPlayer.IsTurnActive()) {
            if (ms_abNeedsTurnActivate[static_cast<long>(kPlayer.GetID())]) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b5bc30
bool Processor::NeedsTurnActivateUpdate(const Instance & kPlayer) {
    if (kPlayer.IsAlive()) {
        if (kPlayer.IsTurnActive()) {
            if (ms_abNeedsTurnActivateEvent[static_cast<long>(kPlayer.GetID())]) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b5bc70
bool Processor::IsTurnActiveAndUpdated(const Instance & kPlayer) {
    if (kPlayer.IsAlive()) {
        if (kPlayer.IsTurnActive()) {
            if (!ms_abNeedsTurnActivateEvent[static_cast<long>(kPlayer.GetID())]) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b5bcb0
bool Processor::NeedsSimultaneousActivate(const Instance & kPlayer) {
    if (NeedsTurnActivate(kPlayer)) {
        if (kPlayer.IsSimultaneousTurns()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b5bce0
bool Processor::NeedsSequentialActivate(const Instance & kPlayer) {
    if (NeedsTurnActivate(kPlayer)) {
        if (!kPlayer.IsSimultaneousTurns()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b5bd10
uint Processor::GetPhaseUpdateCount(const Instance & kPlayer) {
    return ms_UpdatesThisPhase[static_cast<long>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bd30
uint Processor::GetTurnUpdateCount(const Instance & kPlayer) {
    return ms_UpdatesThisTurn[static_cast<long>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bd50
uint Processor::GetAITurnUpdateCount(const Instance & kPlayer) {
    return ms_AIUpdatesThisTurn[static_cast<long>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5be70
bool Processor::IsHumanFirstActivated() {
    return ms_humanFirstActivated;
}

// Linux XP2 RVA 0x2b5c230
bool Processor::HasProcessedAutomation(Instance & kPlayer) {
    return ms_abProcessedTurnAutomation[static_cast<long>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5c3c0
PlayerTypes Processor::GetPlayerProcessingAutomation() {
    return ms_ePlayerProcessingAutomation;
}

// Linux XP2 RVA 0x2b5c610
uint Processor::GetActivePlayerCount() {
    return ms_uiActiveCount;
}

// Linux XP2 RVA 0x2b5c620
uint Processor::GetActiveAIPlayerCount() {
    uint count = 0;
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (!player->IsHuman() && player->IsTurnActive()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b5c6a0
uint Processor::GetActiveHumanPlayerCount() {
    uint count = 0;
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (player->IsHuman() && player->IsTurnActive()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b5c890
bool Processor::AnyNeedTurnActivate() {
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (NeedsTurnActivate(*player)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b5b840
bool Processor::SetTurnComplete(Instance & kPlayer, bool bState, Events::TurnRequest::RequestSubTypes eRequestType) {
    ms_abIsTurnComplete[static_cast<long>(kPlayer.GetID())] = bState;
    if (bState) {
        auto& players = Manager::GetInstance();
        // XP2 calls the completing player's turn manager once per valid slot.
        for (int i = 0; i < 64; ++i) {
            if (players.IsValid(PlayerTypes(i)) && kPlayer.IsAlive()) {
                kPlayer.EditTurnManager().DoSetTurnComplete(eRequestType);
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2b5c250
uint Processor::GetUnprocessedAutomationCount(bool ignoreGameTurnComplete) {
    uint count = 0;
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (ms_abProcessedTurnAutomation[static_cast<long>(player->GetID())]) continue;
        if (ignoreGameTurnComplete && ms_abIsGameTurnComplete[static_cast<long>(player->GetID())]) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b5c300
IDList Processor::GetUnprocessedAutomationIDList() {
    IDList players;
    IDList::base_type& basePlayers = players;
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (!ms_abProcessedTurnAutomation[static_cast<long>(player->GetID())]) basePlayers.push_back(player->GetID());
    }
    return players;
}

// Linux XP2 RVA 0x2b5acb0
void Processor::DoTurn(Instance & kPlayer) {
    kPlayer.EditTurnManager().DoTurn();
    ++ms_UpdatesThisPhase[static_cast<long>(kPlayer.GetID())];
    ++ms_UpdatesThisTurn[static_cast<long>(kPlayer.GetID())];
    if (!kPlayer.IsHuman()) ++ms_AIUpdatesThisTurn[static_cast<long>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5b1a0
void Processor::DoAutomation(Instance & kPlayer) {
    if (ms_abProcessedTurnAutomation[static_cast<long>(kPlayer.GetID())]) return;

    if (!GameCore::Phase::Processor::IsAllowTacticalCommands(kPlayer.GetID()) || !kPlayer.IsAlive()) {
        ms_abProcessedTurnAutomation[static_cast<long>(kPlayer.GetID())] = true;
        return;
    }

    const bool isHuman = kPlayer.IsHuman();
    ms_ePlayerProcessingAutomation = kPlayer.GetID();
    Units & units = kPlayer.EditUnits();
    auto unit = units.Begin();
    auto end = units.End();

    bool hasUnitNeedingAttention = false;
    if (unit != end) {
        do {
            GameCore::Unit::Instance & kUnit = *unit;
            const bool hasPendingOperations = kUnit.HasPendingOperations();
            GameCore::Unit::Operations::Manager::Edit().UpdateAutomation(&kUnit);

            if (isHuman && !GameCore::Unit::Operations::Manager::Get().IsDoingPartialMove(&kUnit) &&
                hasPendingOperations && ms_abIsTurnComplete[static_cast<long>(kPlayer.GetID())] &&
                kUnit.IsReadyToMove() && !kUnit.IsDelayedDeath() && !kUnit.IsAutomated() &&
                !kUnit.CanCyclePast()) {
                kUnit.SetNeedsAttention(true);
                hasUnitNeedingAttention = true;
            }

            ++unit;
            end = units.End();
        } while (unit != end);
    }

    ms_ePlayerProcessingAutomation = PlayerTypes::NO_PLAYER;

    const auto direction = GameCore::Diplomacy::ANY_DIRECTION;
    const bool hasDiplomacyWork =
        GameCore::Diplomacy::Manager::HasPendingSessionStatements(kPlayer.GetID(), direction) ||
        GameCore::Diplomacy::Manager::HasOpenSession(kPlayer.GetID(), PlayerTypes::NO_PLAYER) ||
        GameCore::Diplomacy::Manager::HasPendingSessionStatements(kPlayer.GetID(), direction) ||
        GameCore::Diplomacy::Manager::HasPendingAction(kPlayer.GetID(), direction) ||
        GameCore::Diplomacy::Manager::HasPendingDeal(kPlayer.GetID(), direction) ||
        GameCore::Diplomacy::Manager::HasPendingSessionStatements(
            PlayerControlTypes::AI_CONTROL, direction);

    using Request = GameCore::Events::TurnRequest::RequestSubTypes;
    Request requestType = Request::NONE;
    bool shouldRequestUnready = false;
    if (hasDiplomacyWork) {
        const bool anyMultiplayer = GameCore::Context::Globals::GetConfiguration()->IsAnyMultiplayer();
        shouldRequestUnready = !anyMultiplayer;
        if (anyMultiplayer) requestType = Request::DIPLOMACY;

        if (!GameCore::Context::Globals::GetConfiguration()->IsNetworkMultiplayer() &&
            GameCore::Context::Globals::GetEngineUtility()->IsRequestingPlayerReactivation(kPlayer.GetID())) {
            if (requestType == Request::NONE) requestType = Request::APP_UI;
            shouldRequestUnready = true;
        }
    }

    const bool noHumanUnits = !hasUnitNeedingAttention || !isHuman;
    if (!noHumanUnits || shouldRequestUnready) {
        Request reason = requestType == Request::NONE ? Request::UNIT_NEEDS_ORDERS : requestType;
        if (noHumanUnits) reason = requestType;
        if (RequestTurnUnready(kPlayer,
                reason)) {
            ms_abIsTurnComplete[static_cast<long>(kPlayer.GetID())] = false;
            SetTurnActive(kPlayer, true);
        }
    }

    if (ms_abIsTurnComplete[static_cast<long>(kPlayer.GetID())] || !isHuman) {
        ms_abProcessedTurnAutomation[static_cast<long>(kPlayer.GetID())] = true;
    }
}

// Linux XP2 RVA 0x2b5caa0
void Processor::PlayerTypeChanged(PlayerTypes ePlayer) {
    if (!Manager::GetInstance().IsValid(ePlayer)) return;
    const auto& player = Manager::GetInstance().GetPlayer(ePlayer);
    if (!player.IsHuman() && player.IsTurnActive()) Game::Processor::SetNeedsUpdate(true);
}

} // namespace GameCore::Player
