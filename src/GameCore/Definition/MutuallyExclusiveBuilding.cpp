#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203500
void MutuallyExclusiveBuilding::SetBuilding(const char* building) {
    m_Building = building ? building : "";
}

// Linux XP2 RVA 0x2203520
void MutuallyExclusiveBuilding::SetMutuallyExclusiveBuilding(const char* mutuallyExclusiveBuilding) {
    m_MutuallyExclusiveBuilding = mutuallyExclusiveBuilding ? mutuallyExclusiveBuilding : "";
}

// Linux XP2 RVA 0x223f4f0
MutuallyExclusiveBuilding::MutuallyExclusiveBuilding() = default;

// Linux XP2 RVA 0x227e180
// Linux XP2 RVA 0x227e1b0
MutuallyExclusiveBuilding::~MutuallyExclusiveBuilding() = default;

// Linux XP2 RVA 0x231d0d0
void MutuallyExclusiveBuilding::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22854d0
    [[nodiscard]] std::int32_t MutuallyExclusiveBuilding::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223f550
    void MutuallyExclusiveBuilding::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e8830
    void MutuallyExclusiveBuilding::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2299e30
    void MutuallyExclusiveBuilding::SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }

    // Linux XP2 RVA 0x2299e60
    void MutuallyExclusiveBuilding::SetMutuallyExclusiveBuildingReference(const Building* mutuallyExclusiveBuildingReference) { m_MutuallyExclusiveBuildingReference = mutuallyExclusiveBuildingReference; }

    // Linux XP2 RVA 0x1fe5320
    [[nodiscard]] const Building* MutuallyExclusiveBuilding::GetMutuallyExclusiveBuildingReference() const { return m_MutuallyExclusiveBuildingReference; }

}
