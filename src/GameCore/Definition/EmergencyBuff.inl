#pragma once

#include "GameCore/Definition/EmergencyBuff.hpp"

// Linux XP2 RVA 0x2939130
inline uint32 GameCore::Definition::EmergencyBuff::GetModifierIDHash() const {
    return m_ModifierIDHash;
}
