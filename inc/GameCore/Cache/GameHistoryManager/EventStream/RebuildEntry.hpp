#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Game/History/Manager.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream {

class RebuildEntry {
public:
    GameCore::Cache::Game::History::Manager::Values m_kValues;
};

} // namespace GameCore::Cache::GameHistoryManager::EventStream
