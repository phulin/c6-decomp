#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

// Linux XP2 RVA 0x21d5360
inline int32 GameCore::Definition::Building::GetMaintenance() const {
    return m_Maintenance;
}
