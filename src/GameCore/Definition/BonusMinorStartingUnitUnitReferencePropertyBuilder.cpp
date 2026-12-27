#include "GameCore/Definition/BonusMinorStartingUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BonusMinorStartingUnit.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2284200
const char * BonusMinorStartingUnitUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join BonusMinorStartingUnits as T2 on T2.Unit = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2284210
void BonusMinorStartingUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::BonusMinorStartingUnit * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}

} // namespace GameCore::Definition
