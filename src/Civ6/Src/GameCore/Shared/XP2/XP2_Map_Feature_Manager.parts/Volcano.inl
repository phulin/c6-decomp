#pragma once

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2a13670
inline const GameCore::Map::Feature::PlotIndexVector & Volcano::GetAffectedPlots() const {
    return m_affectedPlots;
}

// Linux XP2 RVA 0x2dd9610
inline const eastl::vector<FixedPointT<8>, eastl::allocator> & Volcano::GetEruptionPeriods() const {
    return m_eruptionPeriodsBySeverity;
}

} // namespace GameCore::Map::Feature
