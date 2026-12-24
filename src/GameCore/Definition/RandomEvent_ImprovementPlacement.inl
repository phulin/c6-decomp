#pragma once

#include "GameCore/Definition/RandomEvent_ImprovementPlacement.hpp"

// Linux XP2 RVA 0x2974e40
inline uint32 GameCore::Definition::RandomEvent_ImprovementPlacement::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}

// Linux XP2 RVA 0x2974e50
inline uint32 GameCore::Definition::RandomEvent_ImprovementPlacement::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}
