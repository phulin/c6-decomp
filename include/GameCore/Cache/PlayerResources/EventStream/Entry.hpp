#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Player/Resources.hpp"

namespace GameCore::Cache::PlayerResources::EventStream {

class Entry {
public:
    // XP2 declaration 0x27e93c0
    Entry();
    // XP2 declaration 0x27e9d80
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::Cache::Player::Resources::Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::PlayerResources::EventStream
