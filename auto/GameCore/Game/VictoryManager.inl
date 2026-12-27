#pragma once
#include "GameCore/Game/VictoryManager.hpp"
inline const GameCore::Game::VictoryManager::VictoryRequirementVector &
GameCore::Game::VictoryManager::GetVictoryRequirements() const {
    return m_VictoryRequirements;
}
