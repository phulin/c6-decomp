#pragma once
#include "GameCore/Definition/StartingCivicEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
namespace GameCore::Definition {
inline const char * StartingCivicEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join StartingCivics as T2 on T2.Era = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void StartingCivicEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingCivic * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}
}
