#pragma once

#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe2480
inline bool ComponentID::operator!=(const GameCore::Player::ComponentID & rhs) const {
    return m_eOwner != rhs.m_eOwner || m_nID != rhs.m_nID || m_eType != rhs.m_eType;
}

} // namespace GameCore::Player
