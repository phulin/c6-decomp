#pragma once
#include "GameCore/Definition/Project_ResourceCostProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Project_ResourceCost.hpp"
namespace GameCore::Definition {
inline const char * Project_ResourceCostProjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Project_ResourceCosts as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Project_ResourceCostProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_ResourceCost * row, const GameCore::Definition::Project * value) {
    row->SetProjectReference(value);
}
}
