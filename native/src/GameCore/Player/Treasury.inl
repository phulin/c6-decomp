#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Treasury.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b9cdc0
inline int Treasury::GetMaintDiscountPerWMDModifier() const {
    return m_iMaintDiscountPerWMDModifier.get();
}

// Linux XP2 RVA 0x2b9c7f0
inline const GameCore::Player::Instance & Treasury::GetPlayer() const {
    return *m_pPlayer;
}

} // namespace GameCore::Player
