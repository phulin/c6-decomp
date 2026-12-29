#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21043a0
inline const CivilizationReferenceCollection & Leader::GetCivilizationCollection() const {
    return m_CivilizationCollection;
}

} // namespace GameCore::Definition
