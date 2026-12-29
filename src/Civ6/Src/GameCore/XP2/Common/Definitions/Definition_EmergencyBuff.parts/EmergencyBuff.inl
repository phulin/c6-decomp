#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyBuff.h"

// Linux XP2 RVA 0x2939130
inline uint32 GameCore::Definition::EmergencyBuff::GetModifierIDHash() const {
    return m_ModifierIDHash;
}
