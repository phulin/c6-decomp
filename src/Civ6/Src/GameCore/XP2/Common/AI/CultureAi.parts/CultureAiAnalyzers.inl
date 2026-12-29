#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2036750
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & CultureAi::GetPolicyAnalyzers() const {
    return m_policyModifiers;
}

// Linux XP2 RVA 0x2036760
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & CultureAi::GetGovernmentAnalyzers() const {
    return m_governmentModifiers;
}

// Linux XP2 RVA 0x2036770
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & CultureAi::GetCivicAnalyzers() const {
    return m_civicModifiers;
}

} // namespace GameCore::AI
