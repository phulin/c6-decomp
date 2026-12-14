#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Eras {
public:
    // XP2 declaration 0x2aee600
    ~Eras();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Eras>"> m_syncArchive;  // 0x0
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pkPlayer;  // 0x98
    xp2::Type<"FAutoVariable<GameCore::EraTypes, GameCore::Player::Eras>"> m_eEra;  // 0xa0
    xp2::Type<"FAutoVariable<GameCore::EraTypes, GameCore::Player::Eras>"> m_eGameEra;  // 0xb8
};

} // namespace xp2::GameCore::Player
