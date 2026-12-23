#pragma once

#include "GameCore/Map/StartRegion/Instance.hpp"

namespace GameCore::Map::StartRegion {

// Linux XP2 RVA 0x2ccd6e0
inline const GameCore::Map::Area::Boundaries & Instance::GetBoundaries() const {
    return m_Boundaries;
}

} // namespace GameCore::Map::StartRegion
