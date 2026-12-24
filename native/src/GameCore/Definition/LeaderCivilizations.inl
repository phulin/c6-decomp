#pragma once

#include "GameCore/Definition/Leader.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21043a0
inline const CivilizationReferenceCollection & Leader::GetCivilizationCollection() const {
    return m_CivilizationCollection;
}

} // namespace GameCore::Definition
