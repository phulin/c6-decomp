#pragma once
#include "GameCore/Definition/Project_XP2RequiredBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
namespace GameCore::Definition {
inline const char * Project_XP2RequiredBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Projects_XP2 as T2 on T2.RequiredBuilding = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Project_XP2RequiredBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_XP2 * row, const GameCore::Definition::Building * value) {
    row->SetRequiredBuildingReference(value);
}
}
