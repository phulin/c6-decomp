#include "GameCore/Definition/ProjectRequiredBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Project.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229b3f0
const char * ProjectRequiredBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Projects as T2 on T2.RequiredBuilding = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229b400
void ProjectRequiredBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * row, const GameCore::Definition::Building * value) {
    row->SetRequiredBuildingReference(value);
}

} // namespace GameCore::Definition
