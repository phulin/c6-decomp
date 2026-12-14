#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::PlayerGovernors::EventStream {

class Entry {
public:
    // XP2 declaration 0x27d93f0
    Entry();
    // XP2 declaration 0x27d9470
    ~Entry();
    // XP2 declaration 0x27d9980
    Entry(GameCore::Cache::PlayerGovernors::EventStream::Entry &&);
    // XP2 declaration 0x27da210
    Entry(const GameCore::Cache::PlayerGovernors::EventStream::Entry &);
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    xp2::Type<"GameCore::Cache::Player::Governors::Values"> m_kValues;  // 0x8
};

} // namespace xp2::GameCore::Cache::PlayerGovernors::EventStream
