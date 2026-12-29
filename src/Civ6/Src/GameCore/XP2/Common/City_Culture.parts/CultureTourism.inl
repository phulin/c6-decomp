#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

namespace GameCore::City {

// Linux XP2 RVA 0x2a81450
inline GameCore::EraTypes Culture::GetMinEraEnhancedTourism() const {
    return m_eMinEraEnhancedTourism;
}

// Linux XP2 RVA 0x28830b0
inline int Culture::GetTourismFromGreenEnergyModifier() const {
    return m_iTourismFromGreenEnergyModifier;
}

// Linux XP2 RVA 0x2883200
inline int Culture::GetTourismPerFeature() const { return m_iTourismPerFeature; }

} // namespace GameCore::City
