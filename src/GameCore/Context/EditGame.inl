#pragma once

#include "GameCore/Context/Globals.hpp"

namespace GameCore::Context {

// Linux XP2 RVA 0x21e3ef0
inline GameCore::Game::Instance * Globals::EditGame() {
    return ms_pkCurrentGame;
}

} // namespace GameCore::Context
