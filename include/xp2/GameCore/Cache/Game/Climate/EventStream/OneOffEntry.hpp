#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Game::Climate::EventStream {

class OneOffEntry {
public:
    // XP2 declaration 0x273e1c0
    OneOffEntry();
    // XP2 declaration 0x273e240
    ~OneOffEntry();
    // XP2 declaration 0x2743d50
    OneOffEntry(GameCore::Cache::Game::Climate::EventStream::OneOffEntry &&);
    // XP2 declaration 0x2744140
    OneOffEntry(const GameCore::Cache::Game::Climate::EventStream::OneOffEntry &);
private:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;  // 0x0
    GameCore::Cache::Game::Climate::OneOffUpdateData m_kValues;  // 0x8
};

} // namespace xp2::GameCore::Cache::Game::Climate::EventStream
