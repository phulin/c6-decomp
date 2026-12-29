#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.h"

// Linux XP2 RVA 0x2dd94c0
inline bool GameCore::Definition::RealismSetting::IsExtraRange() const {
    return m_ExtraRange;
}
