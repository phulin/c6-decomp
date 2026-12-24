#pragma once

#include "GameCore/Map/Area/Container.hpp"

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2d064d0
inline const AreaArray & Container::GetAreas() const {
    return m_kAreas;
}

} // namespace GameCore::Map::Area
