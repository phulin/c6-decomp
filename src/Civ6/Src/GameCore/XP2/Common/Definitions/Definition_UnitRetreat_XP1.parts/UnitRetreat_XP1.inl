#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.h"

// Linux XP2 RVA 0x28e05a0
inline uint32 GameCore::Definition::UnitRetreat_XP1::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}
