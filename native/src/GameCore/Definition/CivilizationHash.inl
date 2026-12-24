#pragma once

#include "GameCore/Definition/Civilization.hpp"

// Linux XP2 RVA 0x1fce710
inline uint32 GameCore::Definition::Civilization::GetTypeHash() const {
    return m_CivilizationTypeHash;
}
