#include "String/BasicT.inl"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"

// Linux XP2 RVA 0x223f550
void GameCore::Definition::MutuallyExclusiveBuilding::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22854d0
int32 GameCore::Definition::MutuallyExclusiveBuilding::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22e8830
void GameCore::Definition::MutuallyExclusiveBuilding::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe5320
const GameCore::Definition::Building * MutuallyExclusiveBuilding::GetMutuallyExclusiveBuildingReference() const { return m_MutuallyExclusiveBuildingReference; }

// Linux XP2 RVA 0x2203500
void MutuallyExclusiveBuilding::SetBuilding(const char * building) {
    if (building) {
        m_Building = building;
    } else {
        m_Building.Empty();
    }
}

// Linux XP2 RVA 0x2203520
void MutuallyExclusiveBuilding::SetMutuallyExclusiveBuilding(const char * mutuallyExclusiveBuilding) {
    if (mutuallyExclusiveBuilding) {
        m_MutuallyExclusiveBuilding = mutuallyExclusiveBuilding;
    } else {
        m_MutuallyExclusiveBuilding.Empty();
    }
}

// Linux XP2 RVA 0x2299e30
void MutuallyExclusiveBuilding::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }

// Linux XP2 RVA 0x2299e60
void MutuallyExclusiveBuilding::SetMutuallyExclusiveBuildingReference(const GameCore::Definition::Building * mutuallyExclusiveBuildingReference) { m_MutuallyExclusiveBuildingReference = mutuallyExclusiveBuildingReference; }

// Linux XP2 RVA 0x231d0d0
void MutuallyExclusiveBuilding::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x223f4f0
MutuallyExclusiveBuilding::MutuallyExclusiveBuilding() = default;

// Linux XP2 RVA 0x227e180
// Linux XP2 RVA 0x227e1b0
MutuallyExclusiveBuilding::~MutuallyExclusiveBuilding() = default;

} // namespace GameCore::Definition
