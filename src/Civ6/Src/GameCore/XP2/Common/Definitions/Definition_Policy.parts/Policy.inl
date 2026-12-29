#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"

// Linux XP2 RVA 0x21d5fb0
inline uint32 GameCore::Definition::Policy::GetPolicyTypeHash() const {
    return m_PolicyTypeHash;
}
