#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/AI/Diplomatic.hpp"
#include "GameCore/Cache/Player/Diplomacy.hpp"

namespace GameCore::Cache::PlayerDiplomacy::EventStream {

// Implicit special members.
// Linux XP2 RVA 0x27cfb90 0x27cfc10 0x27d0130 0x27d0800
class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::Cache::Player::Diplomacy::Values m_kValues;  // 0x8
    GameCore::Cache::AI::Diplomatic::Values m_kAIValues;  // 0xd50
};

} // namespace GameCore::Cache::PlayerDiplomacy::EventStream
