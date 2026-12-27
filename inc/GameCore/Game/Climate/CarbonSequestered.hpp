#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::Climate {

class CarbonSequestered {
public:
    GameCore::PlayerTypes m_ePlayer;
    int m_iAmount;
    // XP2 declaration 0x2975050
    AutoVariableString toString() const;
};

} // namespace GameCore::Game::Climate
