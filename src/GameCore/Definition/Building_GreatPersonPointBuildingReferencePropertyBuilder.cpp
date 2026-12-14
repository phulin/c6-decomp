#include "GameCore/Definition/Building_GreatPersonPointBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/building_great_person_point.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22875d0
const char* Building_GreatPersonPointBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Building_GreatPersonPoints as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2287600
void Building_GreatPersonPointBuildingReferencePropertyBuilder::AssignProperty(
    Building_GreatPersonPoint* row, const Building* value) {
    row->SetBuildingReference(value);
}

} // namespace GameCore::Definition
