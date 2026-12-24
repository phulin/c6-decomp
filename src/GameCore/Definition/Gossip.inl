#pragma once

#include "GameCore/Definition/Gossip.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2756e30
inline int32 Gossip::GetVisibilityLevel() const {
    return m_VisibilityLevel;
}

} // namespace GameCore::Definition
