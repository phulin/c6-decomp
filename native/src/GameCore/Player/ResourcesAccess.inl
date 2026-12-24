#pragma once

#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/Resources.hpp"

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
