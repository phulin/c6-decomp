#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

// Linux XP2 RVA 0x21d5e80
inline int32 GameCore::Definition::Improvement::GetDefenseModifier() const {
    return m_DefenseModifier;
}
