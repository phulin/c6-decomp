#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2697520
inline ComponentID::ComponentID(const GameCore::Player::ComponentID * prhs)
    : m_eOwner(-1), m_eType(UNDEFINED), m_nID(INVALID_ID) {
    if (prhs) {
        m_eOwner = prhs->m_eOwner;
        m_eType = prhs->m_eType;
        m_nID = prhs->m_nID;
    }
}

} // namespace GameCore::Player
