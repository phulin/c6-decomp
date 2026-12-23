#pragma once

#include "GameCore/Map/Feature/Volcano.hpp"

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2a13670
inline const GameCore::Map::Feature::PlotIndexVector & Volcano::GetAffectedPlots() const {
    return m_affectedPlots;
}

} // namespace GameCore::Map::Feature
