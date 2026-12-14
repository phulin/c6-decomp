#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::GameHistoryManager::EventStream {

class RebuildEntry {
public:
    // XP2 declaration 0x27607f0
    RebuildEntry();
    // XP2 declaration 0x2761b60
    ~RebuildEntry();
private:
    xp2::Type<"GameCore::Cache::Game::History::Manager::Values"> m_kValues;  // 0x0
};

} // namespace xp2::GameCore::Cache::GameHistoryManager::EventStream
