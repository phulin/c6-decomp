#pragma once

#include "GameCore/AI/BarbarianKnowledge.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2167540
inline const GameCore::PlotCoord & BarbarianKnowledge::GetLocation() const {
    return m_campLocation;
}

} // namespace GameCore::AI
