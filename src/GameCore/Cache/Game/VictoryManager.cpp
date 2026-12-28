#include "GameCore/Cache/Game/VictoryManager.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "au/GameCore/Cache/Game/VictoryManager.cpp.h"

namespace GameCore::Cache::Game {



// Linux XP2 RVA 0x276aca0
void VictoryManager::Initialize(const GameCore::Game::VictoryManager* pkGame, bool) { Fill(pkGame, m_kValues, C6_CACHE_FULL); }

// Linux XP2 RVA 0x276acb0
void VictoryManager::Fill(const GameCore::Game::VictoryManager* pkGame, Values& kValues, bool) {
    pkGame->Fill(kValues.m_aTeamVictoryProgress);
}

// Linux XP2 RVA 0x276acc0
void VictoryManager::Uninitialize() {}

// Linux XP2 RVA 0x276acd0
void VictoryManager::Update(const GameCore::Game::VictoryManager* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x276ad00
void VictoryManager::Check(const GameCore::Game::VictoryManager* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x276ad50
void VictoryManager::Update(const Values& kValues) { m_kValues = kValues; }

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {
VictoryManager::VictoryManager() = default;
}

namespace GameCore::Cache::Game {
VictoryManager::~VictoryManager() = default;
}
