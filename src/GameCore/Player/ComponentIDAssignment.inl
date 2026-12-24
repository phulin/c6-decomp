#pragma once

#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fcd6d0
inline GameCore::Player::ComponentID & ComponentID::operator=(const GameCore::Player::ComponentID & rhs) {
    m_eOwner = rhs.m_eOwner;
    m_nID = rhs.m_nID;
    m_eType = rhs.m_eType;
    return *this;
}

} // namespace GameCore::Player
