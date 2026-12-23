#pragma once

#include "GameCore/Definition/NamedVolcano.hpp"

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
