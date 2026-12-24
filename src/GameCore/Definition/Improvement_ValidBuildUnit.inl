#pragma once

#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6910
inline const GameCore::Definition::Unit * Improvement_ValidBuildUnit::GetUnitReference() const { return m_UnitReference; }

} // namespace GameCore::Definition
