#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Game::Climate::EventStream {

class ResourceConsumedEntry {
public:
    // XP2 declaration 0x273dfd0
    ResourceConsumedEntry();
    // XP2 declaration 0x2742360
    ResourceConsumedEntry(GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry &&);
    // XP2 declaration 0x2742940
    ResourceConsumedEntry(const GameCore::Cache::Game::Climate::EventStream::ResourceConsumedEntry &);
private:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;  // 0x0
    GameCore::Cache::Game::Climate::ResourceConsumedUpdateData m_kValues;  // 0x4
};

} // namespace xp2::GameCore::Cache::Game::Climate::EventStream
