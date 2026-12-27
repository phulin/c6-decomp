#pragma once
#include "GameCore/Definition/BuildingPrereqBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
namespace GameCore::Definition {
inline const char * BuildingPrereqBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join BuildingPrereqs as T2 on T2.PrereqBuilding = T1.BuildingType "
           "inner join Buildings as T3 on T3.BuildingType = T2.Building "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BuildingPrereqBuildingCollectionPropertyBuilder::AssignProperty(Building * building, BuildingReferenceCollection && prereqBuildingCollection) {
    building->SetPrereqBuildingCollection(std::move(prereqBuildingCollection));
}
}
