#include "GameCore/Definition/building_resource_cost.hpp"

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
