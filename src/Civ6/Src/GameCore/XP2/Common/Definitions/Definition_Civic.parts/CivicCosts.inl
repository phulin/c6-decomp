#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a0e60
inline int32 Civic::GetCost() const {
    return m_Cost;
}

// Linux XP2 RVA 0x297acd0
inline uint32 Civic::GetCivicTypeHash() const {
    return m_CivicTypeHash;
}

// Linux XP2 RVA 0x25200d0
inline const CivicPrereqReferenceCollection & Civic::GetPrereqCivicCollection() const {
    return m_PrereqCivicCollection;
}

} // namespace GameCore::Definition
