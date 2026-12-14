#include "GameCore/Definition/MajorStartingUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/major_starting_unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2299850
const char* MajorStartingUnitUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join MajorStartingUnits as T2 on T2.Unit = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2299860
void MajorStartingUnitUnitReferencePropertyBuilder::AssignProperty(
    MajorStartingUnit* row, const Unit* value) {
    row->SetUnitReference(value);
}

} // namespace GameCore::Definition
