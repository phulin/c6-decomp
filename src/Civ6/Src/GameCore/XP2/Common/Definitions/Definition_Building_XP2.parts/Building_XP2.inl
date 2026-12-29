#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x242d240
inline bool Building_XP2::IsNuclearReactor() const {
    return m_NuclearReactor;
}

// Linux XP2 RVA 0x277ebc0
inline uint32 Building_XP2::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x20a12b0
inline const Building * Building_XP2::GetBuildingReference() const {
    return m_BuildingReference;
}

} // namespace GameCore::Definition
