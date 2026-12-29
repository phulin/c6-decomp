#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x21a37d0
inline bool ComponentID::IsInvalid() const {
    return m_eOwner == -1 && m_nID == INVALID_ID;
}

} // namespace GameCore::Player
