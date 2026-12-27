#pragma once
#include "GameCore/Definition/UnitReplacedByCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
namespace GameCore::Definition {
inline const char * UnitReplacedByCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitReplaces as T1 "
           "inner join Units as T2 on T2.UnitType = T1.ReplacesUnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void UnitReplacedByCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitReplaceReferenceCollection && replacedByCollection) {
    unit->SetReplacedByCollection(std::move(replacedByCollection));
}
}
