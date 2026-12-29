#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

// Linux XP2 RVA 0x1fe5b80
inline uint32 GameCore::Definition::District::GetTypeHash() const {
    return m_DistrictTypeHash;
}
