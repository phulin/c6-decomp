#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x20a8db0
inline int Treasury::GetMaintDiscountPerUnit() const {
    return m_iMaintDiscountPerUnit.get();
}

} // namespace GameCore::Player
