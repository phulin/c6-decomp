#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Reflection {

struct Constants1 {
    GameCore::PlayerTypes m_eLocalPlayer;
    int m_iMaxTurns;
    int m_iGameEndTurn;
};

} // namespace GameCore::Game::Reflection

namespace GameCore::Game::Reflection {

struct Variants1 {
    int m_iCurrentTurn;
};

} // namespace GameCore::Game::Reflection
