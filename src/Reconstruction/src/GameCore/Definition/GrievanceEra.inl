#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"

// Linux XP2 RVA 0x24226e0
inline uint32 GameCore::Definition::Era::GetEraTypeHash() const {
    return m_EraTypeHash;
}

// Linux XP2 RVA 0x29889e0
inline int32 GameCore::Definition::Era_XP2::GetGrievanceDecayRate() const {
    return m_GrievanceDecayRate;
}
