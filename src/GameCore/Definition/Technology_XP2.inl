#pragma once

#include "GameCore/Definition/Technology_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2a2e730
inline bool Technology_XP2::IsRandomPrereqs() const {
    return m_RandomPrereqs;
}

} // namespace GameCore::Definition
