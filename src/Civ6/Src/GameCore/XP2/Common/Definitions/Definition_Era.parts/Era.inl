#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20368d0
inline int32 Era::GetChronologyIndex() const {
    return m_ChronologyIndex;
}

// Linux XP2 RVA 0x2059240
inline uint32 Era::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20dfcd0
inline const TechnologyReferenceCollection & Era::GetTechCollectionReference() const {
    return m_TechCollectionReference;
}

} // namespace GameCore::Definition
