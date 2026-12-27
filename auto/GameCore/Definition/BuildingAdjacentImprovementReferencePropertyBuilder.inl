#pragma once
#include "GameCore/Definition/BuildingAdjacentImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Improvement.hpp"
namespace GameCore::Definition {
inline const char * BuildingAdjacentImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Buildings as T2 on T2.AdjacentImprovement = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BuildingAdjacentImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Improvement * value) {
    row->SetAdjacentImprovementReference(value);
}
}
