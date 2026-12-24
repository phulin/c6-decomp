#pragma once

#include "GameCore/Player/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x24212e0
inline GameCore::Player::Treasury & Instance::EditTreasury() {
    return *m_pkTreasury;
}

} // namespace GameCore::Player
