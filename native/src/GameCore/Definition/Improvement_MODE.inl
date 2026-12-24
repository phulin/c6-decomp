#pragma once

#include "GameCore/Definition/Improvement_MODE.hpp"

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
