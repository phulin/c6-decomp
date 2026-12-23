#pragma once

#include "GameCore/Definition/NamedMountain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x295db10
inline uint32 NamedMountain::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2df2c30
inline const CivilizationReferenceCollection & NamedMountain::GetMountainCivilizations() const {
    return m_MountainCivilizations;
}

} // namespace GameCore::Definition
