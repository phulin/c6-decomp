#pragma once

#include "GameCore/Definition/Victory.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23175b0
inline uint32 Victory::GetTypeHash() const {
    return m_VictoryTypeHash;
}

} // namespace GameCore::Definition
