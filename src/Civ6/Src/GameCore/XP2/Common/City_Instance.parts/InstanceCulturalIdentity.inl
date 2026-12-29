#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

namespace GameCore::City {

// Linux XP2 RVA 0x2428490
inline GameCore::City::CulturalIdentity & Instance::EditCulturalIdentity() {
    return m_kCulturalIdentity;
}

} // namespace GameCore::City
