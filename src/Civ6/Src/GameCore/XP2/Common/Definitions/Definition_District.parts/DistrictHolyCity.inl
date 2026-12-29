#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2883220
inline bool District::IsAllowsHolyCity() const {
    return m_AllowsHolyCity;
}

} // namespace GameCore::Definition
