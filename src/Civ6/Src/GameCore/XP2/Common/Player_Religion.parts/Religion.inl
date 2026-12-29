#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b622f0
inline const GameCore::Player::Instance & Religion::GetPlayer() const {
    return *m_pPlayer;
}

} // namespace GameCore::Player
