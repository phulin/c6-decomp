#pragma once

#include "GameCore/Unit/Religion.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x28e0b20
inline int Religion::GetDistrictFaithOnPlunder() const {
    return m_iPlunderDistrictFaithYield;
}

// Linux XP2 RVA 0x28e0b30
inline int Religion::GetImprovementFaithOnPlunder() const {
    return m_iPlunderImprovementFaithYield;
}

} // namespace GameCore::Unit
