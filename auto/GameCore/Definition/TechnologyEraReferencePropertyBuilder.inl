#pragma once
#include "GameCore/Definition/TechnologyEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * TechnologyEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Technologies as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void TechnologyEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Technology * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}
}
