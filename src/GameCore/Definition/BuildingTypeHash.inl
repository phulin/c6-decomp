#pragma once

#include "GameCore/Definition/Building.hpp"

// Linux XP2 RVA 0x1fe5b70
inline uint32 GameCore::Definition::Building::GetTypeHash() const {
    return m_BuildingTypeHash;
}
