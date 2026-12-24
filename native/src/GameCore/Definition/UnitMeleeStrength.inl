#pragma once

#include "GameCore/Definition/Unit.hpp"

// Linux XP2 RVA 0x21a3b60
inline bool GameCore::Definition::Unit::IsUseMaxMeleeTrainedStrength() const {
    return m_UseMaxMeleeTrainedStrength;
}
