#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x263d690
inline uint32 Civilization::GetCivilizationTypeHash() const {
    return m_CivilizationTypeHash;
}

} // namespace GameCore::Definition
