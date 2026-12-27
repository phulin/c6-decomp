#pragma once

#include "Libraries.hpp"

#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/TeamTypes.hpp"

namespace GameCore::Player::Reflection {

struct Constants1 {
    GameCore::PlayerTypes m_id;
    GameCore::TeamTypes m_team;
    GameCore::CivilizationTypes m_eCivilization;
    bool m_bWasEverAlive;
    // XP2 declaration 0x27e33d0
    Constants1();
};

} // namespace GameCore::Player::Reflection
