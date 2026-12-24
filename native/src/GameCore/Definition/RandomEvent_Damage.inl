#pragma once

#include "GameCore/Definition/RandomEvent_Damage.hpp"

// Linux XP2 RVA 0x2974a70
inline int32 GameCore::Definition::RandomEvent_Damage::GetPercentage() const {
    return m_Percentage;
}

// Linux XP2 RVA 0x2dd94d0
inline int32 GameCore::Definition::RandomEvent_Damage::GetExtraRangePercentage() const {
    return m_ExtraRangePercentage;
}
