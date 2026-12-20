#include "GameCore/Definition/Improvement_ValidBuildUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2298d40
const char * Improvement_ValidBuildUnitUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Improvement_ValidBuildUnits as T2 on T2.UnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298d70
void Improvement_ValidBuildUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidBuildUnit * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}

} // namespace GameCore::Definition
