#pragma once

#include "GameCore/Definition/Unit.hpp"

// Linux XP2 RVA 0x213cce0
inline bool GameCore::Definition::Unit::IsEvangelizeBelief() const {
    return m_EvangelizeBelief;
}
