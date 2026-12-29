#pragma once

#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2d064d0
inline const AreaArray & Container::GetAreas() const {
    return m_kAreas;
}

} // namespace GameCore::Map::Area
