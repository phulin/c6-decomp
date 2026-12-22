#pragma once

#include "GameCore/Definition/GreatWork.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22d8d70
inline uint32 GreatWork::GetTypeHash() const {
    return m_GreatWorkTypeHash;
}

} // namespace GameCore::Definition
