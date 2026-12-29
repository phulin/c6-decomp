#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.parts/Gossip.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Game::Gossip {
inline int Manager::ChooseNewSource(GameCore::PlayerTypes ePlayer, GameCore::DiplomaticSourceTypes eSourceType) {
    auto * pGame = GameCore::Context::Globals::GetGame();
    auto kRandom = fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance,
        unsigned short, const char *, unsigned short>(pGame, &GameCore::Game::Instance::GetRandNum);
    return GameCore::Context::Globals::GetPlayer(ePlayer).EditNameManager().GetNextCitizenNameIndex(
        &kRandom, eSourceType);
}
}
