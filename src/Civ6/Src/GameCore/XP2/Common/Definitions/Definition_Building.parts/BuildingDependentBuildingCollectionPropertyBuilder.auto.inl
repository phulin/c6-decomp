#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDependentBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
namespace GameCore::Definition {
inline const char * BuildingDependentBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join BuildingPrereqs as T2 on T2.Building = T1.BuildingType "
           "inner join Buildings as T3 on T3.BuildingType = T2.PrereqBuilding "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BuildingDependentBuildingCollectionPropertyBuilder::AssignProperty(Building * building, BuildingReferenceCollection && dependentBuildingCollection) {
    building->SetDependentBuildingCollection(std::move(dependentBuildingCollection));
}
}
