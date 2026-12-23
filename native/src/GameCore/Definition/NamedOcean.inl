#pragma once

#include "GameCore/Definition/NamedOcean.hpp"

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
