#include "GameCore/Definition/Unit_BuildingPrereqUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/unit_building_prereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23257a0
const char* Unit_BuildingPrereqUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Unit_BuildingPrereqs as T2 on T2.Unit = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x23257b0
void Unit_BuildingPrereqUnitReferencePropertyBuilder::AssignProperty(
    Unit_BuildingPrereq* row, const Unit* value) {
    row->SetUnitReference(value);
}

} // namespace GameCore::Definition
