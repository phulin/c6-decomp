#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_XP1.h"

// Linux XP2 RVA 0x20368a0
inline bool GameCore::Definition::Policy_XP1::IsRequiresDarkAge() const {
    return m_RequiresDarkAge;
}

// Linux XP2 RVA 0x20368b0
inline bool GameCore::Definition::Policy_XP1::IsRequiresGoldenAge() const {
    return m_RequiresGoldenAge;
}
