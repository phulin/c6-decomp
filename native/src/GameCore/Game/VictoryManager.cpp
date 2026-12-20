#include "GameCore/Game/VictoryManager.hpp"

// Linux XP2 RVA 0x2a31db0
bool GameCore::Game::VictoryManager::IsInitialized() const { return m_Initialized; }

// Linux XP2 RVA 0x2a33790
GameCore::TeamTypes GameCore::Game::VictoryManager::GetWinningTeam() const { return m_WinningTeam; }

// Linux XP2 RVA 0x2a33ac0
GameCore::VictoryTypes GameCore::Game::VictoryManager::GetWinningVictoryType() const { return m_WinningVictoryType; }
