#pragma once

#include "GameCore/AI/CityKnowledge.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2004100
inline const GameCore::PlotCoord & CityKnowledge::GetLocation() const {
    return m_location;
}

// Linux XP2 RVA 0x20def20
inline int CityKnowledge::TimeSinceSeen() const {
    return m_turnsSinceObservation;
}

} // namespace GameCore::AI
