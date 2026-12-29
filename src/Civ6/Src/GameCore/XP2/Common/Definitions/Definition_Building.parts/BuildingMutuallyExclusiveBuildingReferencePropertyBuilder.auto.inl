#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
namespace GameCore::Definition {
inline const char * BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from MutuallyExclusiveBuildings as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.Building "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BuildingMutuallyExclusiveBuildingReferencePropertyBuilder::AssignProperty(Building * building, MutuallyExclusiveBuildingReferenceCollection && mutuallyExclusiveBuildingReference) {
    building->SetMutuallyExclusiveBuildingReference(std::move(mutuallyExclusiveBuildingReference));
}
}
