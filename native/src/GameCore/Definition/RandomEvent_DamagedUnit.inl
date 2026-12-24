#pragma once

#include "GameCore/Definition/RandomEvent_DamagedUnit.hpp"

// Linux XP2 RVA 0x2a13950
inline uint32 GameCore::Definition::RandomEvent_DamagedUnit::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}

// Linux XP2 RVA 0x2a13960
inline uint32 GameCore::Definition::RandomEvent_DamagedUnit::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}
