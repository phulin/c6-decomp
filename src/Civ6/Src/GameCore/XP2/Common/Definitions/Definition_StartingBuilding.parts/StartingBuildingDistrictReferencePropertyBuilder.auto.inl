#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.parts/StartingBuildingDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.h"
namespace GameCore::Definition {
inline const char * StartingBuildingDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join StartingBuildings as T2 on T2.District = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void StartingBuildingDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding * row, const GameCore::Definition::District * value) {
    row->SetDistrictReference(value);
}
}
