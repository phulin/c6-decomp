#pragma once
#include "GameCore/Definition/BuildingStartingBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
namespace GameCore::Definition {
inline const char * BuildingStartingBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingBuildings as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.Building "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BuildingStartingBuildingCollectionPropertyBuilder::AssignProperty(Building * building, StartingBuildingReferenceCollection && startingBuildingCollection) {
    building->SetStartingBuildingCollection(std::move(startingBuildingCollection));
}
}
