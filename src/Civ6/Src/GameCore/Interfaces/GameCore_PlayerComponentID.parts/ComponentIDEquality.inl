#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2006720
inline bool ComponentID::operator==(const GameCore::Player::ComponentID & rhs) const {
    return m_eOwner == rhs.m_eOwner && m_nID == rhs.m_nID && m_eType == rhs.m_eType;
}

} // namespace GameCore::Player
