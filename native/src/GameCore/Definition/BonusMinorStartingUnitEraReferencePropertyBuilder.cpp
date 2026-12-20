#include "GameCore/Definition/BonusMinorStartingUnitEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BonusMinorStartingUnit.hpp"
#include "GameCore/Definition/Era.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2284170
const char * BonusMinorStartingUnitEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join BonusMinorStartingUnits as T2 on T2.Era = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22841d0
void BonusMinorStartingUnitEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::BonusMinorStartingUnit * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

} // namespace GameCore::Definition
