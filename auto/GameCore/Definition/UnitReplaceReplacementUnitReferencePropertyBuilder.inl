#pragma once
#include "GameCore/Definition/UnitReplaceReplacementUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitReplace.hpp"
namespace GameCore::Definition {
inline const char * UnitReplaceReplacementUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join UnitReplaces as T2 on T2.CivUniqueUnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void UnitReplaceReplacementUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitReplace * row, const GameCore::Definition::Unit * value) {
    row->SetReplacementUnitReference(value);
}
}
