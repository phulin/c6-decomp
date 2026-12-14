#include "GameCore/Definition/UnitBaseUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2323be0
const char* UnitBaseUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitUpgrades as T1 "
           "inner join Units as T2 on T2.UnitType = T1.UpgradeUnit "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2323c70
void UnitBaseUnitCollectionPropertyBuilder::AssignProperty(
    Unit* row, UnitUpgradeReferenceCollection&& value) {
    row->SetBaseUnitCollection(std::move(value));
}

} // namespace GameCore::Definition
