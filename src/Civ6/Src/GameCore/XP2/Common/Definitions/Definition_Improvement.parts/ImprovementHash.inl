#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

// Linux XP2 RVA 0x1ffbfc0
inline uint32 GameCore::Definition::Improvement::GetTypeHash() const {
    return m_ImprovementTypeHash;
}
