#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::Reflection {

struct Constants1 {
    GameCore::PlayerTypes m_eLocalPlayer;
    int m_iMaxTurns;
    int m_iGameEndTurn;
};

} // namespace GameCore::Game::Reflection
