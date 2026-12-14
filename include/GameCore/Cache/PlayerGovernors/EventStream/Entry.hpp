#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/Player/Governors.hpp"

namespace GameCore::Cache::PlayerGovernors::EventStream {

// Implicit special members.
// Linux XP2 RVA 0x27d93f0 0x27d9470 0x27d9980 0x27da210
class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::Cache::Player::Governors::Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::PlayerGovernors::EventStream
