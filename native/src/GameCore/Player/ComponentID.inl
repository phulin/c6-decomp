#pragma once

#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x1ff8e80
inline ComponentID::ComponentID(const ComponentID& rhs)
    : m_eOwner(rhs.m_eOwner), m_eType(rhs.m_eType), m_nID(rhs.m_nID) {}

} // namespace GameCore::Player
