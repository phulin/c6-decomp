#pragma once

#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d13520
inline const Landmass::LandmassArray & Landmass::Container::GetLandmasses() const {
    return m_kLandmasses;
}

} // namespace GameCore::Map
