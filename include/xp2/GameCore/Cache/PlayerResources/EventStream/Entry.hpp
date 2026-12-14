#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::PlayerResources::EventStream {

class Entry {
public:
    // XP2 declaration 0x27e93c0
    Entry();
    // XP2 declaration 0x27e9d80
    ~Entry();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    xp2::Type<"GameCore::Cache::Player::Resources::Values"> m_kValues;  // 0x8
};

} // namespace xp2::GameCore::Cache::PlayerResources::EventStream
