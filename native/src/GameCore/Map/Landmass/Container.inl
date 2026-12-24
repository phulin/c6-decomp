#pragma once

#include "GameCore/Map/Landmass/Container.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d13520
inline const Landmass::LandmassArray & Landmass::Container::GetLandmasses() const {
    return m_kLandmasses;
}

} // namespace GameCore::Map
