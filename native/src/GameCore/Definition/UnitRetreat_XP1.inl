#pragma once

#include "GameCore/Definition/UnitRetreat_XP1.hpp"

// Linux XP2 RVA 0x28e05a0
inline uint32 GameCore::Definition::UnitRetreat_XP1::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}
