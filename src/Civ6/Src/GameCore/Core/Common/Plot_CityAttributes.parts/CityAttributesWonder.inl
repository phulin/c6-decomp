#pragma once

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x1fe25f0
inline BuildingTypes CityAttributes::GetWonderType() const {
    return static_cast<BuildingTypes>(m_kValues.m_eWonderType);
}

} // namespace GameCore::Map::Plot
