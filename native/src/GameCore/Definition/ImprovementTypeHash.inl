#pragma once

#include "GameCore/Definition/Improvement.hpp"

// Linux XP2 RVA 0x1fe5b50
inline uint32 GameCore::Definition::Improvement::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}
