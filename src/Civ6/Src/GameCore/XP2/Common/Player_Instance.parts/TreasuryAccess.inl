#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x206f340
inline const GameCore::Player::Treasury & Instance::GetTreasury() const {
    return *m_pkTreasury;
}

} // namespace GameCore::Player
