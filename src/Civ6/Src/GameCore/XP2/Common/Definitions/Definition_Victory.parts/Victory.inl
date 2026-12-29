#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23175b0
inline uint32 Victory::GetTypeHash() const {
    return m_VictoryTypeHash;
}

} // namespace GameCore::Definition
