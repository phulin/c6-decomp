#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20592f0
inline int32 GreatWork_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}

// Linux XP2 RVA 0x2059300
inline const Yield * GreatWork_YieldChange::GetYieldReference() const { return m_YieldReference; }

} // namespace GameCore::Definition
