#pragma once
#include "GameCore/Definition/UnitUpgradeUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
namespace GameCore::Definition {
inline const char * UnitUpgradeUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitUpgrades as T1 "
           "inner join Units as T2 on T2.UnitType = T1.Unit "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void UnitUpgradeUnitCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitUpgradeReferenceCollection && upgradeUnitCollection) {
    unit->SetUpgradeUnitCollection(std::move(upgradeUnitCollection));
}
}
