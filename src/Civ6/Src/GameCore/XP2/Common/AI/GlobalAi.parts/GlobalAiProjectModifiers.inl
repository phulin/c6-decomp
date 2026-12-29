#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fe2740
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GlobalAi::GetProjectModifierAnalyzers() const {
    return m_projectModifiers;
}

} // namespace GameCore::AI
