#pragma once

#include "GameCore/Player/Religion.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b622f0
inline const GameCore::Player::Instance & Religion::GetPlayer() const {
    return *m_pPlayer;
}

} // namespace GameCore::Player
