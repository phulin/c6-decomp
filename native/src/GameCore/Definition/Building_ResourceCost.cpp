#include "String/BasicT.inl"
#include "GameCore/Definition/Building_ResourceCost.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Resource.hpp"

// Linux XP2 RVA 0x22275f0
void GameCore::Definition::Building_ResourceCost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2227600
void GameCore::Definition::Building_ResourceCost::SetPerTurnMaintenanceCost(int32 perTurnMaintenanceCost) {
    this->m_PerTurnMaintenanceCost = perTurnMaintenanceCost;
}

// Linux XP2 RVA 0x2227610
void GameCore::Definition::Building_ResourceCost::SetStartProductionCost(int32 startProductionCost) {
    this->m_StartProductionCost = startProductionCost;
}

// Linux XP2 RVA 0x2287a80
int32 GameCore::Definition::Building_ResourceCost::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b1dd0
void GameCore::Definition::Building_ResourceCost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2705cf0
int32 GameCore::Definition::Building_ResourceCost::GetStartProductionCost() const {
    return m_StartProductionCost;
}

// Linux XP2 RVA 0x2b74b40
int32 GameCore::Definition::Building_ResourceCost::GetPerTurnMaintenanceCost() const {
    return m_PerTurnMaintenanceCost;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee100
void Building_ResourceCost::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
    } else {
        m_BuildingType.Empty();
    }
}

// Linux XP2 RVA 0x21ee120
void Building_ResourceCost::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x2287aa0
void Building_ResourceCost::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }

// Linux XP2 RVA 0x2287ad0
void Building_ResourceCost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }

// Linux XP2 RVA 0x231b030
void Building_ResourceCost::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2705cd0
const GameCore::Definition::Building * Building_ResourceCost::GetBuildingReference() const { return m_BuildingReference; }

// Linux XP2 RVA 0x2705ce0
const GameCore::Definition::Resource * Building_ResourceCost::GetResourceReference() const { return m_ResourceReference; }

// Linux XP2 RVA 0x2227590
Building_ResourceCost::Building_ResourceCost() = default;

// Linux XP2 RVA 0x2279630
// Linux XP2 RVA 0x2279660
Building_ResourceCost::~Building_ResourceCost() = default;

} // namespace GameCore::Definition
