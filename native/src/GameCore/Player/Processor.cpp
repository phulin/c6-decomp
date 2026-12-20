#include "Types/StaticArray.inl"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/TurnManager.hpp"
#include "GameCore/Game/Processor.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"

namespace GameCore::Player {

namespace {
::Types::StaticArray<bool, 64> ms_abNeedsTurnActivateEvent;
::Types::StaticArray<bool, 64> ms_abNeedsFirstTurnActivate;
::Types::StaticArray<bool, 64> ms_abNeedsTurnActivate;
::Types::StaticArray<bool, 64> ms_abProcessedTurnAutomation;
::Types::StaticArray<bool, 64> ms_abIsTurnComplete;
::Types::StaticArray<bool, 64> ms_abIsGameTurnComplete;
::Types::StaticArray<uint, 64> ms_UpdatesThisPhase;
::Types::StaticArray<uint, 64> ms_UpdatesThisTurn;
::Types::StaticArray<uint, 64> ms_AIUpdatesThisTurn;
uint ms_uiActiveCount;
bool ms_humanFirstActivated;
PlayerTypes ms_ePlayerProcessingAutomation;
}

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
    ms_abNeedsTurnActivate[static_cast<uint>(kPlayer.GetID())] = bState;
}

// Linux XP2 RVA 0x2b5b7f0
void Processor::SetPlayerRevived(Instance & kPlayer) {
    SetTurnComplete(kPlayer, true, Events::TurnRequest::RequestSubTypes::NONE);
    ms_abProcessedTurnAutomation[static_cast<uint>(kPlayer.GetID())] = true;
    ms_abNeedsTurnActivate[static_cast<uint>(kPlayer.GetID())] = false;
}

// Linux XP2 RVA 0x2b5bb60
bool Processor::IsTurnComplete(const Instance & kPlayer) {
    return ms_abIsTurnComplete[static_cast<uint>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bb80
bool Processor::IsGameTurnComplete(Instance & kPlayer) {
    return ms_abIsGameTurnComplete[static_cast<uint>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bba0
bool Processor::SetGameTurnComplete(Instance & kPlayer, bool bState) {
    ms_abIsGameTurnComplete[static_cast<uint>(kPlayer.GetID())] = bState;
    return true;
}

// Linux XP2 RVA 0x2b5bbc0
bool Processor::PreviouslyActiveThisTurn(Instance & kPlayer) {
    return !ms_abNeedsTurnActivateEvent[static_cast<uint>(kPlayer.GetID())] && !kPlayer.IsTurnActive();
}

// Linux XP2 RVA 0x2b5bbf0
bool Processor::NeedsTurnActivate(const Instance & kPlayer) {
    return kPlayer.IsAlive() && !kPlayer.IsTurnActive() &&
           ms_abNeedsTurnActivate[static_cast<uint>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bc30
bool Processor::NeedsTurnActivateUpdate(const Instance & kPlayer) {
    return kPlayer.IsAlive() && kPlayer.IsTurnActive() &&
           ms_abNeedsTurnActivateEvent[static_cast<uint>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bc70
bool Processor::IsTurnActiveAndUpdated(const Instance & kPlayer) {
    return kPlayer.IsAlive() && kPlayer.IsTurnActive() &&
           !ms_abNeedsTurnActivateEvent[static_cast<uint>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bcb0
bool Processor::NeedsSimultaneousActivate(const Instance & kPlayer) {
    return NeedsTurnActivate(kPlayer) && kPlayer.IsSimultaneousTurns();
}

// Linux XP2 RVA 0x2b5bce0
bool Processor::NeedsSequentialActivate(const Instance & kPlayer) {
    return NeedsTurnActivate(kPlayer) && !kPlayer.IsSimultaneousTurns();
}

// Linux XP2 RVA 0x2b5bd10
uint Processor::GetPhaseUpdateCount(const Instance & kPlayer) {
    return ms_UpdatesThisPhase[static_cast<uint>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bd30
uint Processor::GetTurnUpdateCount(const Instance & kPlayer) {
    return ms_UpdatesThisTurn[static_cast<uint>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bd50
uint Processor::GetAITurnUpdateCount(const Instance & kPlayer) {
    return ms_AIUpdatesThisTurn[static_cast<uint>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5be70
bool Processor::IsHumanFirstActivated() {
    return ms_humanFirstActivated;
}

// Linux XP2 RVA 0x2b5c230
bool Processor::HasProcessedAutomation(Instance & kPlayer) {
    return ms_abProcessedTurnAutomation[static_cast<uint>(kPlayer.GetID())];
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
    ms_abIsTurnComplete[static_cast<uint>(kPlayer.GetID())] = bState;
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
        if (ms_abProcessedTurnAutomation[static_cast<uint>(player->GetID())]) continue;
        if (ignoreGameTurnComplete && ms_abIsGameTurnComplete[static_cast<uint>(player->GetID())]) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b5c300
IDList Processor::GetUnprocessedAutomationIDList() {
    IDList players;
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (!ms_abProcessedTurnAutomation[static_cast<uint>(player->GetID())]) players.push_back(player->GetID());
    }
    return players;
}

// Linux XP2 RVA 0x2b5acb0
void Processor::DoTurn(Instance & kPlayer) {
    kPlayer.EditTurnManager().DoTurn();
    ++ms_UpdatesThisPhase[static_cast<uint>(kPlayer.GetID())];
    ++ms_UpdatesThisTurn[static_cast<uint>(kPlayer.GetID())];
    if (!kPlayer.IsHuman()) ++ms_AIUpdatesThisTurn[static_cast<uint>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5caa0
void Processor::PlayerTypeChanged(PlayerTypes ePlayer) {
    if (!Manager::GetInstance().IsValid(ePlayer)) return;
    const auto& player = Manager::GetInstance().GetPlayer(ePlayer);
    if (!player.IsHuman() && player.IsTurnActive()) Game::Processor::SetNeedsUpdate(true);
}

} // namespace GameCore::Player
