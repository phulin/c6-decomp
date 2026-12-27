#pragma once
#include "GameCore/Definition/RoutePrereqEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Route.hpp"
namespace GameCore::Definition {
inline const char * RoutePrereqEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Routes as T2 on T2.PrereqEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void RoutePrereqEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route * row, const GameCore::Definition::Era * value) {
    row->SetPrereqEraReference(value);
}
}
