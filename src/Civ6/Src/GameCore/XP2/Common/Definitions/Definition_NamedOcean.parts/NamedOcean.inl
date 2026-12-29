#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOcean.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2e30
inline uint32 NamedOcean::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2df2eb0
inline const CivilizationReferenceCollection & NamedOcean::GetOceanCivilizations() const {
    return m_OceanCivilizations;
}

} // namespace GameCore::Definition
