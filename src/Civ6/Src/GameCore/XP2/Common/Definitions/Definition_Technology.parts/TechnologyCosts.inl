#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2a2e470
inline int32 Technology::GetCost() const {
    return m_Cost;
}

// Linux XP2 RVA 0x2a2e560
inline uint32 Technology::GetTechnologyTypeHash() const {
    return m_TechnologyTypeHash;
}

// Linux XP2 RVA 0x252ad20
inline const TechnologyPrereqReferenceCollection & Technology::GetPrereqTechCollection() const {
    return m_PrereqTechCollection;
}

} // namespace GameCore::Definition
