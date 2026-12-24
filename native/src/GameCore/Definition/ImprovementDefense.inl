#pragma once

#include "GameCore/Definition/Improvement.hpp"

// Linux XP2 RVA 0x21d5e80
inline int32 GameCore::Definition::Improvement::GetDefenseModifier() const {
    return m_DefenseModifier;
}
