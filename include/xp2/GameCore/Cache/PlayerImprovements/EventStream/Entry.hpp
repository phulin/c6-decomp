#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::PlayerImprovements::EventStream {

class Entry {
public:
    // XP2 declaration 0x27dcf40
    Entry();
    // XP2 declaration 0x27dcfc0
    ~Entry();
    // XP2 declaration 0x27dd4d0
    Entry(GameCore::Cache::PlayerImprovements::EventStream::Entry &&);
    // XP2 declaration 0x27ddac0
    Entry(const GameCore::Cache::PlayerImprovements::EventStream::Entry &);
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    xp2::Type<"GameCore::Cache::Player::Improvements::Values"> m_kValues;  // 0x8
};

} // namespace xp2::GameCore::Cache::PlayerImprovements::EventStream
