#include "GameCore/Definition/StartingBuildingEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/starting_building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321240
const char* StartingBuildingEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join StartingBuildings as T2 on T2.Era = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2321250
void StartingBuildingEraReferencePropertyBuilder::AssignProperty(
    StartingBuilding* row, const Era* value) {
    row->SetEraReference(value);
}

} // namespace GameCore::Definition
