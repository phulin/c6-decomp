#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2429d50
inline GameCore::GreatPersonClassTypes GreatPerson::GetClass() const { return m_eClass; }

// Linux XP2 RVA 0x242a2f0
inline GameCore::GreatPersonIndividualTypes GreatPerson::GetIndividual() const { return m_eIndividual; }

} // namespace GameCore::Unit
