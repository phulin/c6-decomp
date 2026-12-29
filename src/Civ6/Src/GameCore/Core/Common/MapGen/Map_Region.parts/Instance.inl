#pragma once

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

namespace GameCore::Map::Region {

// Inlined in Container::Add at 0x2d09b30.
inline __attribute__((always_inline)) void Instance::SetID(IDType id) { m_id = id; }

// Linux XP2 RVA 0x2127a80
inline int Instance::GetPlotCount() const {
    return m_plotCount;
}

// Linux XP2 RVA 0x2002a60
inline GameCore::IDType Instance::GetID() const {
    return m_id;
}

} // namespace GameCore::Map::Region
