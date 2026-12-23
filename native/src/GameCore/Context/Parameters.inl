#pragma once

#include "GameCore/Context/Globals.hpp"

namespace GameCore::Context {

// Linux XP2 RVA 0x1fe4cb0
inline const GameCore::Game::GlobalParameters * Globals::GetParameters() {
    return ms_pkParameters;
}

} // namespace GameCore::Context
