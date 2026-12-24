#pragma once

#include "GameCore/Definition/RealismSetting.hpp"

// Linux XP2 RVA 0x2dd94c0
inline bool GameCore::Definition::RealismSetting::IsExtraRange() const {
    return m_ExtraRange;
}
