#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Treasury.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x20a8db0
inline int Treasury::GetMaintDiscountPerUnit() const {
    return m_iMaintDiscountPerUnit.get();
}

} // namespace GameCore::Player
