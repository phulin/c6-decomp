#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player::Reflection {

class Constants1 {
public:
    // XP2 declaration 0x27e33d0
    Constants1();
private:
    GameCore::PlayerTypes m_id;  // 0x0
    GameCore::TeamTypes m_team;  // 0x4
    GameCore::CivilizationTypes m_eCivilization;  // 0x8
    bool m_bWasEverAlive;  // 0xc
};

} // namespace xp2::GameCore::Player::Reflection
