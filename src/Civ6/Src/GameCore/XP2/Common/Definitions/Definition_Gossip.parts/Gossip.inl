#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2756e30
inline int32 Gossip::GetVisibilityLevel() const {
    return m_VisibilityLevel;
}

} // namespace GameCore::Definition
