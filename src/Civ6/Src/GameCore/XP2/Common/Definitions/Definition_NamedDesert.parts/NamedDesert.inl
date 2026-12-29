#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x295d8f0
inline uint32 NamedDesert::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2df2b00
inline const CivilizationReferenceCollection & NamedDesert::GetDesertCivilizations() const {
    return m_DesertCivilizations;
}

} // namespace GameCore::Definition
