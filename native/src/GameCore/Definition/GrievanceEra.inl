#pragma once

#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Era_XP2.hpp"

// Linux XP2 RVA 0x24226e0
inline uint32 GameCore::Definition::Era::GetEraTypeHash() const {
    return m_EraTypeHash;
}

// Linux XP2 RVA 0x29889e0
inline int32 GameCore::Definition::Era_XP2::GetGrievanceDecayRate() const {
    return m_GrievanceDecayRate;
}
