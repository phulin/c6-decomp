#pragma once

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

namespace GameCore::Context {

// Linux XP2 RVA 0x21e3ef0
inline GameCore::Game::Instance * Globals::EditGame() {
    return ms_pkCurrentGame;
}

} // namespace GameCore::Context
