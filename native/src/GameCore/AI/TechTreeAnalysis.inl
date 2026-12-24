#pragma once

#include "FixedPointT.inl"
#include "GameCore/AI/TechTreeAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x218a000
inline void TechTreeAnalysis::Increase(GameCore::FixedPoint amount) {
    if (!m_hasTech) m_fullValue += amount;
}

} // namespace GameCore::AI
