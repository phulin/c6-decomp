#pragma once

#include "GameCore/City/Instance.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2428490
inline GameCore::City::CulturalIdentity & Instance::EditCulturalIdentity() {
    return m_kCulturalIdentity;
}

} // namespace GameCore::City
