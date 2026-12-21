#pragma once

#include "GameCore/Map/Area/Instance.hpp"

namespace GameCore::Map::Area {

// Inlined in Container::Add at 0x2cec7f0.
inline __attribute__((always_inline)) void Instance::SetID(int id) { m_iID = id; }

// Linux XP2 RVA 0x2cc5470
inline bool Instance::IsWater() const {
    return m_bWater;
}

// Linux XP2 RVA 0x2127c30
inline int Instance::GetPlotCount() const {
    return m_iPlotCount;
}

} // namespace GameCore::Map::Area
