#pragma once

#include "xp2/types.hpp"

namespace GameCore::Player::Reflection {

class Constants1 {
public:
    Constants1();
    GameCore::PlayerTypes m_id;  // 0x0
    GameCore::TeamTypes m_team;  // 0x4
    GameCore::CivilizationTypes m_eCivilization;  // 0x8
    bool m_bWasEverAlive;  // 0xc
};

} // namespace GameCore::Player::Reflection
