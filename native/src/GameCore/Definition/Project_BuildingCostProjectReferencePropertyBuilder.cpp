#include "GameCore/Definition/Project_BuildingCostProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229b8b0
const char * Project_BuildingCostProjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Project_BuildingCosts as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229b8c0
void Project_BuildingCostProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_BuildingCost * row, const GameCore::Definition::Project * value) {
    row->SetProjectReference(value);
}

} // namespace GameCore::Definition
