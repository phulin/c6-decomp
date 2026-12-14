#include "GameCore/Definition/UnitUpgradeUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/unit_upgrade.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2325700
const char* UnitUpgradeUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join UnitUpgrades as T2 on T2.Unit = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2325710
void UnitUpgradeUnitReferencePropertyBuilder::AssignProperty(
    UnitUpgrade* row, const Unit* value) {
    row->SetUnitReference(value);
}

} // namespace GameCore::Definition
