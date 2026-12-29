#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

namespace GameCore::City {

// Linux XP2 RVA 0x2b74d20
inline const int Resources::GetExtraAccumulationModifier() const {
    return m_iExtraAccumulationModifier;
}

// Linux XP2 RVA 0x2b74d50
inline const int Resources::GetExtraAccumulationForStrategicDiversityModifier() const {
    return m_iExtraAccumulationForStrategicDiversityModifier;
}

// Linux XP2 RVA 0x2be5980
inline const int Resources::GetHarvestBonusModifier() const {
    return m_HarvestBonusModifier;
}

} // namespace GameCore::City
