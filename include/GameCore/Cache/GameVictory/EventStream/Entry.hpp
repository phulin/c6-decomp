#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Game/VictoryManager.hpp"

namespace GameCore::Cache::GameVictory::EventStream {

class Entry {
public:
    // XP2 declaration 0x276bbb0
    Entry();
    // XP2 declaration 0x276c570
    ~Entry();
private:
    GameCore::Cache::Game::VictoryManager::Values m_kValues;  // 0x0
};

} // namespace GameCore::Cache::GameVictory::EventStream
