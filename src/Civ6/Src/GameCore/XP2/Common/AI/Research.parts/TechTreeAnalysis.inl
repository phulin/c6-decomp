#pragma once

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2189db0
inline int TechTreeAnalysis::GetNumTurns() const {
    return m_turnsToResearch;
}

// Linux XP2 RVA 0x2189dc0
inline bool TechTreeAnalysis::HasBoost() const {
    return m_hasBoost;
}

// Linux XP2 RVA 0x2189d00
inline GameCore::TechTypes TechTreeAnalysis::GoalTech() const { return m_tech; }

// Linux XP2 RVA 0x218a000
inline void TechTreeAnalysis::Increase(GameCore::FixedPoint amount) {
    if (!m_hasTech) m_fullValue += amount;
}

} // namespace GameCore::AI
