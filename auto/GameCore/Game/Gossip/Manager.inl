#pragma once
#include "GameCore/Game/Gossip/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/Gossip.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Game/Gossip/TurnVisibility.inl"
namespace GameCore::Game::Gossip {
inline const GameCore::Game::Gossip::TurnVisibility & Manager::GetMostRecent(
    GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer) const {
    if (eViewedPlayer != eViewingPlayer) {
        const auto & kTurnVisibilities = m_turnVisibilities.get();
        for (auto it = kTurnVisibilities.rbegin(); it != kTurnVisibilities.rend(); ++it) {
            if (it->GetViewingPlayer() == eViewingPlayer && it->GetViewedPlayer() == eViewedPlayer) {
                return *it;
            }
        }
    }
    return m_emptyVisibility;
}
}
