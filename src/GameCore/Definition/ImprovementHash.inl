#pragma once

#include "GameCore/Definition/Improvement.hpp"

// Linux XP2 RVA 0x1ffbfc0
inline uint32 GameCore::Definition::Improvement::GetTypeHash() const {
    return m_ImprovementTypeHash;
}
