#pragma once

#include "GameCore/AI/ResolutionAnalysis.hpp"

// Linux XP2 RVA 0x2037ab0
inline GameCore::FixedPoint GameCore::AI::ResolutionAnalysis::Value() const {
    return m_value;
}

// Linux XP2 RVA 0x2037ad0
inline int GameCore::AI::ResolutionAnalysis::BestOption() const {
    return m_bestOption;
}
