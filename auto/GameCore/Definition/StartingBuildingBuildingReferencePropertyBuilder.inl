#pragma once
#include "GameCore/Definition/StartingBuildingBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/StartingBuilding.hpp"
namespace GameCore::Definition {
inline const char * StartingBuildingBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join StartingBuildings as T2 on T2.Building = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void StartingBuildingBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}
}
