#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2974030
inline bool Drought::IsActive() const {
    return m_bActive;
}

} // namespace GameCore::Game::Climate
