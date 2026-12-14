#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Game/Climate/StormUpdateData.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

class StormEntry {
public:
    // XP2 declaration 0x273e040
    StormEntry();
    // XP2 declaration 0x273e0c0
    ~StormEntry();
    // XP2 declaration 0x2742b50
    StormEntry(GameCore::Cache::Game::Climate::EventStream::StormEntry &&);
    // XP2 declaration 0x2742f60
    StormEntry(const GameCore::Cache::Game::Climate::EventStream::StormEntry &);
private:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;  // 0x0
    GameCore::Cache::Game::Climate::StormUpdateData m_kValues;  // 0x8
};

} // namespace GameCore::Cache::Game::Climate::EventStream
