#pragma once

#include "GameCore/Player/Influence.hpp"
#include "GameCore/ParentPtr.inl"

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
