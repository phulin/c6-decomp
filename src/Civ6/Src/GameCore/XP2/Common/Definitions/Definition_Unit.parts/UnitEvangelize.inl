#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

// Linux XP2 RVA 0x213cce0
inline bool GameCore::Definition::Unit::IsEvangelizeBelief() const {
    return m_EvangelizeBelief;
}
