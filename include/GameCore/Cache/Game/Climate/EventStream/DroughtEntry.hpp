#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/Game/Climate/DroughtUpdateData.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

class DroughtEntry {
public:
    // XP2 declaration 0x273e0d0
    DroughtEntry();
    // XP2 declaration 0x273e150
    ~DroughtEntry();
    // XP2 declaration 0x2743190
    DroughtEntry(GameCore::Cache::Game::Climate::EventStream::DroughtEntry &&);
    // XP2 declaration 0x27435a0
    DroughtEntry(const GameCore::Cache::Game::Climate::EventStream::DroughtEntry &);
private:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;  // 0x0
    GameCore::Cache::Game::Climate::DroughtUpdateData m_kValues;  // 0x8
};

} // namespace GameCore::Cache::Game::Climate::EventStream
