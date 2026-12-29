#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2d81980
inline bool UnitAbility::IsPermanent() const {
    return m_Permanent;
}

} // namespace GameCore::Definition
