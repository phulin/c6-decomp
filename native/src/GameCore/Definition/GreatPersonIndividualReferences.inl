#pragma once

#include "GameCore/Definition/GreatPersonIndividual.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x29d3c90
inline const GreatPersonClass * GreatPersonIndividual::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

// Linux XP2 RVA 0x29d41a0
inline const Era * GreatPersonIndividual::GetEraReference() const { return m_EraReference; }

} // namespace GameCore::Definition
