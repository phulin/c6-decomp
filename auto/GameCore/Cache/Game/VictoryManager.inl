#pragma once
#include "GameCore/Cache/Game/VictoryManager.hpp"
#include "GameCore/Game/VictoryManager.hpp"
namespace GameCore::Cache::Game {
inline void VictoryManager::Uninitialize() {}
}
namespace GameCore::Cache::Game {
inline void VictoryManager::Check(const GameCore::Game::VictoryManager* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}
}
