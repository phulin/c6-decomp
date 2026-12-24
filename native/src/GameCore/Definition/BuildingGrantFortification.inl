#pragma once

#include "GameCore/Definition/Building.hpp"

// Linux XP2 RVA 0x2c439f0
inline int32 GameCore::Definition::Building::GetGrantFortification() const {
    return m_GrantFortification;
}
