#pragma once

#include "GameCore/Definition/Civic_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x297af70
inline bool Civic_XP2::IsRandomPrereqs() const {
    return m_RandomPrereqs;
}

} // namespace GameCore::Definition
