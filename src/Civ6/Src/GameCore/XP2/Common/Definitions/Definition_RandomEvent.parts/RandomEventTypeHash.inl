#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"

// Linux XP2 RVA 0x22f8d60
inline uint32 GameCore::Definition::RandomEvent::GetTypeHash() const {
    return m_RandomEventTypeHash;
}
