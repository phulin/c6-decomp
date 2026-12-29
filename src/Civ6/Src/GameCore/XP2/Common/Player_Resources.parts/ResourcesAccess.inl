#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b74740
inline const GameCore::Player::Instance & Resources::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b74b50
inline GameCore::Player::Instance & Resources::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player
