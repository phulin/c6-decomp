#pragma once
#include "GameCore/Definition/StartingBoostedTechnologyEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/StartingBoostedTechnology.hpp"
namespace GameCore::Definition {
inline const char * StartingBoostedTechnologyEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join StartingBoostedTechnologies as T2 on T2.Era = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void StartingBoostedTechnologyEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedTechnology * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}
}
