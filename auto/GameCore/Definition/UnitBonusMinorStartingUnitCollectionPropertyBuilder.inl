#pragma once
#include "GameCore/Definition/UnitBonusMinorStartingUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
namespace GameCore::Definition {
inline const char * UnitBonusMinorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BonusMinorStartingUnits as T1 "
           "inner join Units as T2 on T2.UnitType = T1.Unit "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void UnitBonusMinorStartingUnitCollectionPropertyBuilder::AssignProperty(Unit * unit, BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection) {
    unit->SetBonusMinorStartingUnitCollection(std::move(bonusMinorStartingUnitCollection));
}
}
