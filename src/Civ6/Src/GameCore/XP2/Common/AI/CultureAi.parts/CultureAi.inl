#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x210e430
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CultureAi::EditFavoredResolutions() {
    return m_favoredResolutions.edit();
}

// Linux XP2 RVA 0x210e4c0
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CultureAi::EditFavoredDiscussions() {
    return m_favoredDiscussions.edit();
}

} // namespace GameCore::AI
