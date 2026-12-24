#pragma once

#include "GameCore/AI/CultureAi.hpp"
#include "FAutoVariableAccess.inl"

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
