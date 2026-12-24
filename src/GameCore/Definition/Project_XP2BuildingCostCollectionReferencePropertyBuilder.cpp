#include <utility>
#include "GameCore/Definition/Project_XP2BuildingCostCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "GameCore/Definition/Project_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229b9f0
const char * Project_XP2BuildingCostCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Project_BuildingCosts as T1 "
           "inner join Projects_XP2 as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229bab0
void Project_XP2BuildingCostCollectionReferencePropertyBuilder::AssignProperty(Project_XP2 * project_XP2, Project_BuildingCostReferenceCollection && buildingCostCollectionReference) {
    project_XP2->SetBuildingCostCollectionReference(std::move(buildingCostCollectionReference));
}

} // namespace GameCore::Definition
