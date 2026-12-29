#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20b42c0
inline uint32 UnitOperation::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20b3dd0
inline const District * UnitOperation::GetTargetDistrictReference() const {
    return m_TargetDistrictReference;
}

} // namespace GameCore::Definition
