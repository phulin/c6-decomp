#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::PlayerWMDs::EventStream {

class Entry {
public:
    // XP2 declaration 0x27f6780
    Entry();
    // XP2 declaration 0x27f6800
    ~Entry();
    // XP2 declaration 0x27f6d10
    Entry(GameCore::Cache::PlayerWMDs::EventStream::Entry &&);
    // XP2 declaration 0x27f7300
    Entry(const GameCore::Cache::PlayerWMDs::EventStream::Entry &);
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    xp2::Type<"GameCore::Cache::Player::WMDs::Values"> m_kValues;  // 0x8
};

} // namespace xp2::GameCore::Cache::PlayerWMDs::EventStream
