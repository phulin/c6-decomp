#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
namespace GameCore::Cache::Game {
inline void VictoryManager::Uninitialize() {}
}
namespace GameCore::Cache::Game {
inline void VictoryManager::Check(const GameCore::Game::VictoryManager* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}
}
