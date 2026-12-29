#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20591d0
inline uint32 GreatPersonIndividual::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x203b8b0
inline const GreatWorkReferenceCollection & GreatPersonIndividual::GetGreatWorkCollection() const {
    return m_GreatWorkCollection;
}

} // namespace GameCore::Definition
