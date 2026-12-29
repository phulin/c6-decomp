#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe51c0
inline bool Building::IsMustPurchase() const {
    return m_MustPurchase;
}

// Linux XP2 RVA 0x1fe5340
inline const BuildingReferenceCollection & Building::GetDependentBuildingCollection() const {
    return m_DependentBuildingCollection;
}

} // namespace GameCore::Definition
