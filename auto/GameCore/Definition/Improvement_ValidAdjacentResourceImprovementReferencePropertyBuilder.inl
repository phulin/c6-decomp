#pragma once
#include "GameCore/Definition/Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
namespace GameCore::Definition {
inline const char * Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_ValidAdjacentResources as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}
}
