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
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Game::Gossip {
inline int Manager::ChooseNewSource(GameCore::PlayerTypes ePlayer, GameCore::DiplomaticSourceTypes eSourceType) {
    auto * pGame = GameCore::Context::Globals::GetGame();
    auto kRandom = fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance,
        unsigned short, const char *, unsigned short>(pGame, &GameCore::Game::Instance::GetRandNum);
    return GameCore::Context::Globals::GetPlayer(ePlayer).EditNameManager().GetNextCitizenNameIndex(
        &kRandom, eSourceType);
}
}
