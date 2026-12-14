#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Player/Resources.hpp"

namespace GameCore::Cache::PlayerResources::EventStream {

class Entry {
public:
    Entry();
    ~Entry();

    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::Cache::Player::Resources::Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::PlayerResources::EventStream
