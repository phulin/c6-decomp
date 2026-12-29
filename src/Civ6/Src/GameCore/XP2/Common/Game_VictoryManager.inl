#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
inline const GameCore::Game::VictoryManager::VictoryRequirementVector &
GameCore::Game::VictoryManager::GetVictoryRequirements() const {
    return m_VictoryRequirements;
}
namespace GameCore::Game {
inline bool VictoryManager::IsInitialized() const { return m_Initialized; }
}
