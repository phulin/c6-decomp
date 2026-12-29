#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x213cc70
inline Targets::const_iterator Targets::begin() const {
    return m_targets.get().begin();
}

// Linux XP2 RVA 0x213cc80
inline Targets::const_iterator Targets::end() const {
    return m_targets.get().end();
}

} // namespace GameCore::AI
