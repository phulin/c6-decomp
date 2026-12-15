#include "GameCore/Definition/Building_ResourceCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee100
void Building_ResourceCost::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
}

// Linux XP2 RVA 0x21ee120
void Building_ResourceCost::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
}

// Linux XP2 RVA 0x2227590
Building_ResourceCost::Building_ResourceCost() = default;

// Linux XP2 RVA 0x2279630
// Linux XP2 RVA 0x2279660
Building_ResourceCost::~Building_ResourceCost() = default;

// Linux XP2 RVA 0x231b030
void Building_ResourceCost::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2287a80
    [[nodiscard]] std::int32_t Building_ResourceCost::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22275f0
    void Building_ResourceCost::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b1dd0
    void Building_ResourceCost::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2227600
    void Building_ResourceCost::SetPerTurnMaintenanceCost(std::int32_t perTurnMaintenanceCost) { m_PerTurnMaintenanceCost = perTurnMaintenanceCost; }

    // Linux XP2 RVA 0x2227610
    void Building_ResourceCost::SetStartProductionCost(std::int32_t startProductionCost) { m_StartProductionCost = startProductionCost; }

    // Linux XP2 RVA 0x2287aa0
    void Building_ResourceCost::SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }

    // Linux XP2 RVA 0x2287ad0
    void Building_ResourceCost::SetResourceReference(const Resource* resourceReference) { m_ResourceReference = resourceReference; }

    // Linux XP2 RVA 0x2705cd0
    [[nodiscard]] const Building* Building_ResourceCost::GetBuildingReference() const { return m_BuildingReference; }

    // Linux XP2 RVA 0x2705ce0
    [[nodiscard]] const Resource* Building_ResourceCost::GetResourceReference() const { return m_ResourceReference; }

    // Linux XP2 RVA 0x2b74b40
    [[nodiscard]] std::int32_t Building_ResourceCost::GetPerTurnMaintenanceCost() const { return m_PerTurnMaintenanceCost; }

    // Linux XP2 RVA 0x2705cf0
    [[nodiscard]] std::int32_t Building_ResourceCost::GetStartProductionCost() const { return m_StartProductionCost; }

}
