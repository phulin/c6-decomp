#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Game/History/Manager.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream {

class MomentEntry {
public:
    // XP2 declaration 0x2761000
    MomentEntry();
    // XP2 declaration 0x2761d70
    ~MomentEntry();
private:
    GameCore::Cache::Game::History::Manager::Moment m_kValues;  // 0x0
};

} // namespace GameCore::Cache::GameHistoryManager::EventStream
