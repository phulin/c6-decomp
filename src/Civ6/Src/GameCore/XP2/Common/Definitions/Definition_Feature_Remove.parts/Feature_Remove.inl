#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d67b0
inline const GameCore::Definition::Yield * Feature_Remove::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x21d67c0
inline int32 Feature_Remove::GetYield() const {
    return m_Yield;
}

} // namespace GameCore::Definition
