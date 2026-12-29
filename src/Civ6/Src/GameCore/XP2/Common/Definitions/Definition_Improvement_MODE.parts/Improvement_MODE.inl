#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x264caa0
inline bool Improvement_MODE::IsIndustry() const {
    return m_Industry;
}

// Linux XP2 RVA 0x264cab0
inline bool Improvement_MODE::IsCorporation() const {
    return m_Corporation;
}

} // namespace GameCore::Definition
