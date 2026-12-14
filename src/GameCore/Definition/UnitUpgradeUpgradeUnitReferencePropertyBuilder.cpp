#include "GameCore/Definition/UnitUpgradeUpgradeUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/unit_upgrade.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2325730
const char* UnitUpgradeUpgradeUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join UnitUpgrades as T2 on T2.UpgradeUnit = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2325740
void UnitUpgradeUpgradeUnitReferencePropertyBuilder::AssignProperty(
    UnitUpgrade* row, const Unit* value) {
    row->SetUpgradeUnitReference(value);
}

} // namespace GameCore::Definition
