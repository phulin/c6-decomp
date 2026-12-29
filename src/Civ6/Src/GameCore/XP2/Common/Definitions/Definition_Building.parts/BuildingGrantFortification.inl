#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

// Linux XP2 RVA 0x2c439f0
inline int32 GameCore::Definition::Building::GetGrantFortification() const {
    return m_GrantFortification;
}
