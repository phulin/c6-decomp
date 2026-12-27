#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Game/VictoryManager.hpp"

namespace GameCore::Cache::GameVictory::EventStream {

class Entry {
public:
    GameCore::Cache::Game::VictoryManager::Values m_kValues;
};

} // namespace GameCore::Cache::GameVictory::EventStream
