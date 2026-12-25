#pragma once

#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x21a37d0
inline bool ComponentID::IsInvalid() const {
    return m_eOwner == -1 && m_nID == INVALID_ID;
}

} // namespace GameCore::Player
