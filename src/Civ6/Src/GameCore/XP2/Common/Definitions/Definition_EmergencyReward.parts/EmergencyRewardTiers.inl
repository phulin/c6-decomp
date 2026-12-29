#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x272e9c0
inline bool EmergencyReward::IsFirstPlace() const {
    return m_FirstPlace;
}

// Linux XP2 RVA 0x272e9d0
inline bool EmergencyReward::IsBottomTier() const {
    return m_BottomTier;
}

// Linux XP2 RVA 0x272e9e0
inline bool EmergencyReward::IsTopTier() const {
    return m_TopTier;
}

} // namespace GameCore::Definition
