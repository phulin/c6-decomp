#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

// Linux XP2 RVA 0x1fce710
inline uint32 GameCore::Definition::Civilization::GetTypeHash() const {
    return m_CivilizationTypeHash;
}
