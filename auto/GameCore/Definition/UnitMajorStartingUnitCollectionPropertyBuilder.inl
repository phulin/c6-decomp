#pragma once
#include "GameCore/Definition/UnitMajorStartingUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
namespace GameCore::Definition {
inline const char * UnitMajorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from MajorStartingUnits as T1 "
           "inner join Units as T2 on T2.UnitType = T1.Unit "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void UnitMajorStartingUnitCollectionPropertyBuilder::AssignProperty(Unit * unit, MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    unit->SetMajorStartingUnitCollection(std::move(majorStartingUnitCollection));
}
}
