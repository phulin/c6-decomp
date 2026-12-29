#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

// Linux XP2 RVA 0x1fe4c50
inline int32 GameCore::Definition::Building::GetDefenseModifier() const {
    return m_DefenseModifier;
}
