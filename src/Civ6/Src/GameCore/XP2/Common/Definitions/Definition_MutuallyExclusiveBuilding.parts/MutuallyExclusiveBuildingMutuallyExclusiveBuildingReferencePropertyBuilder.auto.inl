#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.parts/MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"
namespace GameCore::Definition {
inline const char * MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join MutuallyExclusiveBuildings as T2 on T2.MutuallyExclusiveBuilding = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * row, const GameCore::Definition::Building * value) {
    row->SetMutuallyExclusiveBuildingReference(value);
}
}
