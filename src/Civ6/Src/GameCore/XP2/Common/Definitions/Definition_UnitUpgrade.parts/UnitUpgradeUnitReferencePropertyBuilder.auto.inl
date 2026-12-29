#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.parts/UnitUpgradeUnitReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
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
