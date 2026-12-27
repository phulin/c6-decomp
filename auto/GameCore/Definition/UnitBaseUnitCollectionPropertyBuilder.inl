#pragma once
#include "GameCore/Definition/UnitBaseUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
namespace GameCore::Definition {
inline const char * UnitBaseUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitUpgrades as T1 "
           "inner join Units as T2 on T2.UnitType = T1.UpgradeUnit "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void UnitBaseUnitCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitUpgradeReferenceCollection && baseUnitCollection) {
    unit->SetBaseUnitCollection(std::move(baseUnitCollection));
}
}
