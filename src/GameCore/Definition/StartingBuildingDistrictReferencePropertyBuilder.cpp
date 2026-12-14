#include "GameCore/Definition/StartingBuildingDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/starting_building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321210
const char* StartingBuildingDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join StartingBuildings as T2 on T2.District = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2321220
void StartingBuildingDistrictReferencePropertyBuilder::AssignProperty(
    StartingBuilding* row, const District* value) {
    row->SetDistrictReference(value);
}

} // namespace GameCore::Definition
