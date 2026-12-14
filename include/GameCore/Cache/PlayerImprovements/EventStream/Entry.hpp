#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/Player/Improvements.hpp"

namespace GameCore::Cache::PlayerImprovements::EventStream {

class Entry {
public:
    Entry();
    ~Entry();
    Entry(Entry&&);
    Entry(const Entry&);

    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::Cache::Player::Improvements::Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::PlayerImprovements::EventStream
