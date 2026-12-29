#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

// Linux XP2 RVA 0x1fe24f0
inline bool GameCore::Definition::District::IsOnePerCity() const {
    return m_OnePerCity;
}
