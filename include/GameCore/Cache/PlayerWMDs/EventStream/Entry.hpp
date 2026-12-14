#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Player/WMDs.hpp"

namespace GameCore::Cache::PlayerWMDs::EventStream {

class Entry {
public:
    Entry();
    ~Entry();
    Entry(GameCore::Cache::PlayerWMDs::EventStream::Entry &&);
    Entry(const GameCore::Cache::PlayerWMDs::EventStream::Entry &);

    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::Cache::Player::WMDs::Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::PlayerWMDs::EventStream
