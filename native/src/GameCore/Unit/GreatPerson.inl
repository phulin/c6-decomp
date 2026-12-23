#pragma once

#include "GameCore/Unit/GreatPerson.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2429d50
inline GameCore::GreatPersonClassTypes GreatPerson::GetClass() const { return m_eClass; }

// Linux XP2 RVA 0x242a2f0
inline GameCore::GreatPersonIndividualTypes GreatPerson::GetIndividual() const { return m_eIndividual; }

} // namespace GameCore::Unit
