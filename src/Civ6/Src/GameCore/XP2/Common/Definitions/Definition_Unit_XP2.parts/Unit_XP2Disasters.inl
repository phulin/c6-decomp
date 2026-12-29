#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x26da270
inline bool Unit_XP2::IsCanCauseDisasters() const {
    return m_CanCauseDisasters;
}

} // namespace GameCore::Definition
