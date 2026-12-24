#pragma once

#include "GameCore/Definition/Building.hpp"

// Linux XP2 RVA 0x21d5360
inline int32 GameCore::Definition::Building::GetMaintenance() const {
    return m_Maintenance;
}
