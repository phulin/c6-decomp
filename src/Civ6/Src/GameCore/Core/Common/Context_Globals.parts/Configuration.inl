#pragma once

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

namespace GameCore::Context {

// Linux XP2 RVA 0x2003e60
inline const GameCore::Configuration::Game::Instance * Globals::GetConfiguration() {
    return ms_pkConfiguration;
}

} // namespace GameCore::Context
