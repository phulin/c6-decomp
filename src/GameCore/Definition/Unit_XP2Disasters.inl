#pragma once

#include "GameCore/Definition/Unit_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x26da270
inline bool Unit_XP2::IsCanCauseDisasters() const {
    return m_CanCauseDisasters;
}

} // namespace GameCore::Definition
