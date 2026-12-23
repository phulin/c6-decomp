#pragma once

#include "GameCore/Definition/Policy_XP1.hpp"

// Linux XP2 RVA 0x20368a0
inline bool GameCore::Definition::Policy_XP1::IsRequiresDarkAge() const {
    return m_RequiresDarkAge;
}

// Linux XP2 RVA 0x20368b0
inline bool GameCore::Definition::Policy_XP1::IsRequiresGoldenAge() const {
    return m_RequiresGoldenAge;
}
