#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

// Linux XP2 RVA 0x21a3b60
inline bool GameCore::Definition::Unit::IsUseMaxMeleeTrainedStrength() const {
    return m_UseMaxMeleeTrainedStrength;
}
