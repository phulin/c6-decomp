#include "GameCore/Definition/Building_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/building_resource_cost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2287ab0
const char* Building_ResourceCostResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Building_ResourceCosts as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2287ac0
void Building_ResourceCostResourceReferencePropertyBuilder::AssignProperty(
    Building_ResourceCost* row, const Resource* value) {
    row->SetResourceReference(value);
}

} // namespace GameCore::Definition
