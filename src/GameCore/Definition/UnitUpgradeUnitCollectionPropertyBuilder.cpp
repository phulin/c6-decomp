#include <utility>
#include "GameCore/Definition/UnitUpgradeUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2324930
const char * UnitUpgradeUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitUpgrades as T1 "
           "inner join Units as T2 on T2.UnitType = T1.Unit "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2324940
void UnitUpgradeUnitCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitUpgradeReferenceCollection && upgradeUnitCollection) {
    unit->SetUpgradeUnitCollection(std::move(upgradeUnitCollection));
}

} // namespace GameCore::Definition
