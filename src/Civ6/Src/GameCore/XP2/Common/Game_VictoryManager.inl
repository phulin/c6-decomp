#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
inline const GameCore::Game::VictoryManager::VictoryRequirementVector &
GameCore::Game::VictoryManager::GetVictoryRequirements() const {
    return m_VictoryRequirements;
}
