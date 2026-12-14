#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Player/WMDs.hpp"

namespace GameCore::Cache::PlayerWMDs::EventStream {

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
    GameCore::Cache::Player::WMDs::Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::PlayerWMDs::EventStream
