#include "GameCore/Definition/Project_ResourceCostProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/project_resource_cost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229b960
const char* Project_ResourceCostProjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Project_ResourceCosts as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229b9a0
void Project_ResourceCostProjectReferencePropertyBuilder::AssignProperty(
    Project_ResourceCost* row, const Project* value) {
    row->SetProjectReference(value);
}

} // namespace GameCore::Definition
