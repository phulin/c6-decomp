#include "GameCore/Definition/UnitReplaceBaseUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23256a0
const char * UnitReplaceBaseUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join UnitReplaces as T2 on T2.ReplacesUnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x23256b0
void UnitReplaceBaseUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitReplace * row, const GameCore::Definition::Unit * value) {
    row->SetBaseUnitReference(value);
}

} // namespace GameCore::Definition
