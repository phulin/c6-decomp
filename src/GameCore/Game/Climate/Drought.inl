#pragma once

#include "GameCore/Game/Climate/Drought.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2974030
inline bool Drought::IsActive() const {
    return m_bActive;
}

} // namespace GameCore::Game::Climate
