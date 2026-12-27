#pragma once
#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"
namespace GameCore::Definition {
inline const char * Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_InvalidAdjacentFeatures as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}
}
