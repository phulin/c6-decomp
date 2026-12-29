#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a0ff0
inline const GameCore::Definition::Trait * District::GetTraitReference() const { return m_TraitReference; }

// Linux XP2 RVA 0x20a1000
inline bool District::IsCityCenter() const { return m_CityCenter; }

} // namespace GameCore::Definition
