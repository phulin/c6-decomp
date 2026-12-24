#pragma once

#include "GameCore/Definition/UnitAbility.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2d81980
inline bool UnitAbility::IsPermanent() const {
    return m_Permanent;
}

} // namespace GameCore::Definition
