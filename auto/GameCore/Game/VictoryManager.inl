#pragma once
#include "GameCore/Game/VictoryManager.hpp"
inline const GameCore::Game::VictoryManager::VictoryRequirementVector &
GameCore::Game::VictoryManager::GetVictoryRequirements() const {
    return m_VictoryRequirements;
}
namespace GameCore::Game {
inline bool VictoryManager::IsInitialized() const { return m_Initialized; }
}
namespace GameCore::Game {
inline GameCore::VictoryTypes VictoryManager::GetWinningVictoryType() const {
    return m_WinningVictoryType;
}
}
