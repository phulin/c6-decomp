#pragma once

#include "GameCore/Context/Globals.hpp"

namespace GameCore::Context {

// Linux XP2 RVA 0x2003e60
inline const GameCore::Configuration::Game::Instance * Globals::GetConfiguration() {
    return ms_pkConfiguration;
}

} // namespace GameCore::Context
