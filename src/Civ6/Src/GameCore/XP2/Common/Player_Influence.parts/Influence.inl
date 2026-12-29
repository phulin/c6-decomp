#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b25010
inline const GameCore::Player::Instance & Influence::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b25870
inline GameCore::Player::Instance & Influence::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player
