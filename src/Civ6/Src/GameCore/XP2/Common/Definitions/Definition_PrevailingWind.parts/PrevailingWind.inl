#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PrevailingWind.h"

// Linux XP2 RVA 0x2974810
inline int32 GameCore::Definition::PrevailingWind::GetMinimumLatitude() const {
    return m_MinimumLatitude;
}

// Linux XP2 RVA 0x2974820
inline int32 GameCore::Definition::PrevailingWind::GetMaximumLatitude() const {
    return m_MaximumLatitude;
}

// Linux XP2 RVA 0x2974830
inline int32 GameCore::Definition::PrevailingWind::GetWeight() const {
    return m_Weight;
}
