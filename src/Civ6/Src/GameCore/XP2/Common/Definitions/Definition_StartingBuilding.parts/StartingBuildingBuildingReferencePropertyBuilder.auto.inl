#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.parts/StartingBuildingBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.h"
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
