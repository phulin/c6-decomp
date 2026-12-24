#pragma once

#include "GameCore/Definition/RandomEvent.hpp"

// Linux XP2 RVA 0x22f8d60
inline uint32 GameCore::Definition::RandomEvent::GetTypeHash() const {
    return m_RandomEventTypeHash;
}
