#include "GameCore/Definition/UnitPrereqDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2324460
const char * UnitPrereqDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Units as T2 on T2.PrereqDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2324470
void UnitPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::District * value) {
    row->SetPrereqDistrictReference(value);
}

} // namespace GameCore::Definition
