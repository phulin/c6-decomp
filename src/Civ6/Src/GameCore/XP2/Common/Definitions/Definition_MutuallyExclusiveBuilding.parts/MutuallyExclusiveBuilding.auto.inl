#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::MutuallyExclusiveBuilding::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::MutuallyExclusiveBuilding::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::MutuallyExclusiveBuilding::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void MutuallyExclusiveBuilding::SetBuilding(const char * building) {
    if (building) {
        m_Building = building;
    } else {
        m_Building.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MutuallyExclusiveBuilding::SetMutuallyExclusiveBuilding(const char * mutuallyExclusiveBuilding) {
    if (mutuallyExclusiveBuilding) {
        m_MutuallyExclusiveBuilding = mutuallyExclusiveBuilding;
    } else {
        m_MutuallyExclusiveBuilding.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MutuallyExclusiveBuilding::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }
}
namespace GameCore::Definition {
inline void MutuallyExclusiveBuilding::SetMutuallyExclusiveBuildingReference(const GameCore::Definition::Building * mutuallyExclusiveBuildingReference) { m_MutuallyExclusiveBuildingReference = mutuallyExclusiveBuildingReference; }
}
namespace GameCore::Definition {
inline void MutuallyExclusiveBuilding::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
