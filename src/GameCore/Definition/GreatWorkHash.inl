#pragma once

#include "GameCore/Definition/GreatWork.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x297aa30
inline uint32 GreatWork::GetGreatWorkTypeHash() const {
    return m_GreatWorkTypeHash;
}

} // namespace GameCore::Definition
