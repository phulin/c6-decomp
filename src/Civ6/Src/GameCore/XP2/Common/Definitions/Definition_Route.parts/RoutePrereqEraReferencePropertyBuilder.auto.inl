#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/RoutePrereqEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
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
