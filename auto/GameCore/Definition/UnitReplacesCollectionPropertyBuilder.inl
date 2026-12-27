#pragma once
#include "GameCore/Definition/UnitReplacesCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
namespace GameCore::Definition {
inline const char * UnitReplacesCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitReplaces as T1 "
           "inner join Units as T2 on T2.UnitType = T1.CivUniqueUnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void UnitReplacesCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitReplaceReferenceCollection && replacesCollection) {
    unit->SetReplacesCollection(std::move(replacesCollection));
}
}
