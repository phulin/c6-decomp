#pragma once
#include "GameCore/Definition/UnitUpgradeUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"
namespace GameCore::Definition {
inline const char * UnitUpgradeUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join UnitUpgrades as T2 on T2.Unit = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void UnitUpgradeUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitUpgrade * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}
}
