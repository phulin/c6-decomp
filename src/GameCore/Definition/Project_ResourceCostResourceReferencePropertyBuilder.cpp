#include "GameCore/Definition/Project_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/project_resource_cost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229b9c0
const char* Project_ResourceCostResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Project_ResourceCosts as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229b9d0
void Project_ResourceCostResourceReferencePropertyBuilder::AssignProperty(
    Project_ResourceCost* row, const Resource* value) {
    row->SetResourceReference(value);
}

} // namespace GameCore::Definition
