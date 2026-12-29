#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.h"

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
