#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2907600
inline uint32 NamedVolcano::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2dd96e0
inline const CivilizationReferenceCollection & NamedVolcano::GetVolcanoCivilizations() const {
    return m_VolcanoCivilizations;
}

} // namespace GameCore::Definition
