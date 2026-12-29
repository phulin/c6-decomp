#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x295dd30
inline uint32 NamedRiver::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2dea2f0
inline const CivilizationReferenceCollection & NamedRiver::GetRiverCivilizations() const {
    return m_RiverCivilizations;
}

} // namespace GameCore::Definition
