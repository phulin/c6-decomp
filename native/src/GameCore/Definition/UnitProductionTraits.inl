#pragma once

#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21c1180
inline bool Unit::IsZoneOfControl() const { return m_ZoneOfControl; }

// Linux XP2 RVA 0x21c1190
inline const GameCore::Definition::Trait * Unit::GetTraitReference() const { return m_TraitReference; }

} // namespace GameCore::Definition
