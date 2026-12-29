#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d61c0
inline const GameCore::Definition::Building * Project_XP2::GetCreateBuildingReference() const { return m_CreateBuildingReference; }

// Linux XP2 RVA 0x21d61d0
inline const Project_BuildingCostReferenceCollection & Project_XP2::GetBuildingCostCollectionReference() const {
    return m_BuildingCostCollectionReference;
}

} // namespace GameCore::Definition
