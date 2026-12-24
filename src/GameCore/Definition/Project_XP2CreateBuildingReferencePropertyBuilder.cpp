#include "GameCore/Definition/Project_XP2CreateBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Project_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229bd90
const char * Project_XP2CreateBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Projects_XP2 as T2 on T2.CreateBuilding = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229bda0
void Project_XP2CreateBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_XP2 * row, const GameCore::Definition::Building * value) {
    row->SetCreateBuildingReference(value);
}

} // namespace GameCore::Definition
