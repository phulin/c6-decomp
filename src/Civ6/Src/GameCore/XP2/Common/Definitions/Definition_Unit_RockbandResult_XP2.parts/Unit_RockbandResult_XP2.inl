#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RockbandResult_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x295e1e0
inline uint32 Unit_RockbandResult_XP2::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2bf3d70
inline int32 Unit_RockbandResult_XP2::GetBaseProbability() const {
    return m_BaseProbability;
}

} // namespace GameCore::Definition
