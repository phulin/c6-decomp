#pragma once
#include "GameCore/Definition/Route_ValidBuildUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"
#include "GameCore/Definition/Unit.hpp"
namespace GameCore::Definition {
inline const char * Route_ValidBuildUnitUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Route_ValidBuildUnits as T2 on T2.UnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Route_ValidBuildUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ValidBuildUnit * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}
}
