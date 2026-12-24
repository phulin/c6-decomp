#pragma once

#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x28bdf40
inline const GameCore::Map::Landmass::Instance * Plot::Instance::GetLandmass() const {
    return m_pkLandmass;
}

} // namespace GameCore::Map
