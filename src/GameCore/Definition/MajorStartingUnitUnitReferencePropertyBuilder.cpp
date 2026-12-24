#include "GameCore/Definition/MajorStartingUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2299850
const char * MajorStartingUnitUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join MajorStartingUnits as T2 on T2.Unit = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2299860
void MajorStartingUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::MajorStartingUnit * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}

} // namespace GameCore::Definition
