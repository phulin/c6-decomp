#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingStartingBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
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
