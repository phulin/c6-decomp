#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5720
inline bool District_XP2::IsPreventsFloods() const {
    return m_PreventsFloods;
}

// Linux XP2 RVA 0x21d5a40
inline bool District_XP2::IsCanal() const {
    return m_Canal;
}

} // namespace GameCore::Definition
