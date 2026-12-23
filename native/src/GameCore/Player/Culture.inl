#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x203b960
inline GameCore::Player::Culture::CivicQueue & Culture::EditCivicQueue() {
    return m_kCivicQueue.edit();
}

// Linux XP2 RVA 0x2a80080
inline const GameCore::Player::Instance & Culture::GetPlayer() const {
    return *m_pPlayer;
}

} // namespace GameCore::Player
