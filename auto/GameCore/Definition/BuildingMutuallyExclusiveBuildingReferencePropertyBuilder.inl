#pragma once
#include "GameCore/Definition/BuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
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
