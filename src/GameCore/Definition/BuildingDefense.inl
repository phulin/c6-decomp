#pragma once

#include "GameCore/Definition/Building.hpp"

// Linux XP2 RVA 0x1fe4c50
inline int32 GameCore::Definition::Building::GetDefenseModifier() const {
    return m_DefenseModifier;
}
