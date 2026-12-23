#pragma once

#include "GameCore/City/Resources.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2b74d50
inline const int Resources::GetExtraAccumulationForStrategicDiversityModifier() const {
    return m_iExtraAccumulationForStrategicDiversityModifier;
}

} // namespace GameCore::City
