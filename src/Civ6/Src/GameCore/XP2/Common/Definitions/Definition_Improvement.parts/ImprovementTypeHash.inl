#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

// Linux XP2 RVA 0x1fe5b50
inline uint32 GameCore::Definition::Improvement::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}
