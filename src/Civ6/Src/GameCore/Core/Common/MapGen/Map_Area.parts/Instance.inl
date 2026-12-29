#pragma once

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"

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

// Linux XP2 RVA 0x2003570
inline int Instance::GetID() const {
    return m_iID;
}

// Linux XP2 RVA 0x2bd0eb0
inline bool Instance::IsMountains() const {
    return m_bMountains;
}

// Linux XP2 RVA 0x2cc5480
inline bool Instance::IsCanyons() const {
    return m_bCanyons;
}

} // namespace GameCore::Map::Area
