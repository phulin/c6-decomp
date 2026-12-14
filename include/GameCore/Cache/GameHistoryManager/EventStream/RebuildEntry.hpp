#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/Game/History/Manager.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream {

class RebuildEntry {
public:
    // XP2 declaration 0x27607f0
    RebuildEntry();
    // XP2 declaration 0x2761b60
    ~RebuildEntry();
private:
    GameCore::Cache::Game::History::Manager::Values m_kValues;  // 0x0
};

} // namespace GameCore::Cache::GameHistoryManager::EventStream
