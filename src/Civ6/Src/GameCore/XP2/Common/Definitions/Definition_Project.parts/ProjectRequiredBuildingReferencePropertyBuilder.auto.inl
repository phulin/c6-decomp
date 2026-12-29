#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectRequiredBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
namespace GameCore::Definition {
inline const char * ProjectRequiredBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Projects as T2 on T2.RequiredBuilding = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void ProjectRequiredBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * row, const GameCore::Definition::Building * value) {
    row->SetRequiredBuildingReference(value);
}
}
