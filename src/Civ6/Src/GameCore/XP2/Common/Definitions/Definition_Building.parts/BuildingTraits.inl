#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a1260
inline uint32 Building::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x29ef7a0
inline const Trait * Building::GetTraitReference() const { return m_TraitReference; }

} // namespace GameCore::Definition
