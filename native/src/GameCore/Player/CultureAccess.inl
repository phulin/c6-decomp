#pragma once

#include "GameCore/Player/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2037910
inline GameCore::Player::Culture & Instance::EditCulture() {
    return *m_pkCulture;
}

} // namespace GameCore::Player
