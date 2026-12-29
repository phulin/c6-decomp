#pragma once

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x28bdf40
inline const GameCore::Map::Landmass::Instance * Plot::Instance::GetLandmass() const {
    return m_pkLandmass;
}

} // namespace GameCore::Map
