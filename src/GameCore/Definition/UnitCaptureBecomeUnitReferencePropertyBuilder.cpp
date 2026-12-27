#include "GameCore/Definition/UnitCaptureBecomeUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitCapture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2324db0
const char * UnitCaptureBecomeUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join UnitCaptures as T2 on T2.BecomesUnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2324dc0
void UnitCaptureBecomeUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCapture * row, const GameCore::Definition::Unit * value) {
    row->SetBecomeUnitReference(value);
}

} // namespace GameCore::Definition
