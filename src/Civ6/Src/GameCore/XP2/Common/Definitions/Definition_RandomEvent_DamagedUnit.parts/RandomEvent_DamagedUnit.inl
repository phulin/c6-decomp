#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_DamagedUnit.h"

// Linux XP2 RVA 0x2a13950
inline uint32 GameCore::Definition::RandomEvent_DamagedUnit::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}

// Linux XP2 RVA 0x2a13960
inline uint32 GameCore::Definition::RandomEvent_DamagedUnit::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}
