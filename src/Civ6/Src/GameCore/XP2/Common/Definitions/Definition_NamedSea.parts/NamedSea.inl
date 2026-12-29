#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSea.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2f70
inline uint32 NamedSea::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2df2ff0
inline const CivilizationReferenceCollection & NamedSea::GetSeaCivilizations() const {
    return m_SeaCivilizations;
}

} // namespace GameCore::Definition
