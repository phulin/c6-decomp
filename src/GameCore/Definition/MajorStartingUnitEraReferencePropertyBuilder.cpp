#include "GameCore/Definition/MajorStartingUnitEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2299820
const char * MajorStartingUnitEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join MajorStartingUnits as T2 on T2.Era = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2299830
void MajorStartingUnitEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::MajorStartingUnit * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

} // namespace GameCore::Definition
