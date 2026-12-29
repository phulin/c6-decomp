#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

// Linux XP2 RVA 0x1fe5b70
inline uint32 GameCore::Definition::Building::GetTypeHash() const {
    return m_BuildingTypeHash;
}
