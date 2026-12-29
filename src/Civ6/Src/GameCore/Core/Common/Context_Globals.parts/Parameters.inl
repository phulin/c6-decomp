#pragma once

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

namespace GameCore::Context {

// Linux XP2 RVA 0x1fe4cb0
inline const GameCore::Game::GlobalParameters * Globals::GetParameters() {
    return ms_pkParameters;
}

} // namespace GameCore::Context
