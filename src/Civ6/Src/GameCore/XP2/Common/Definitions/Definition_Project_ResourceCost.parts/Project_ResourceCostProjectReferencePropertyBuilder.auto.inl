#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.parts/Project_ResourceCostProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.h"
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
