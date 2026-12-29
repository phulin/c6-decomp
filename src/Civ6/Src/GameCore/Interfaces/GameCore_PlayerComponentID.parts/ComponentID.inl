#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x1ff8e80
inline ComponentID::ComponentID(const ComponentID& rhs)
    : m_eOwner(rhs.m_eOwner), m_eType(rhs.m_eType), m_nID(rhs.m_nID) {}

// Linux XP2 RVA 0x2003840
inline void ComponentID::Reset() {
    m_eOwner = -1;
    m_nID = INVALID_ID;
}

} // namespace GameCore::Player
