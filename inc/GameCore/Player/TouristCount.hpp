#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Player {

class TouristCount {
public:
    GameCore::PlayerTypes m_ePlayerTouristsFrom;
    int m_iTouristCount;
    // XP2 declaration 0x2a81ac0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
