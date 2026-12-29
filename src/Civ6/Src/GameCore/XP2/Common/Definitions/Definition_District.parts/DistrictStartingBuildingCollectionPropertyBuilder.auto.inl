#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictStartingBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
namespace GameCore::Definition {
inline const char * DistrictStartingBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingBuildings as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.District "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DistrictStartingBuildingCollectionPropertyBuilder::AssignProperty(District * district, StartingBuildingReferenceCollection && startingBuildingCollection) {
    district->SetStartingBuildingCollection(std::move(startingBuildingCollection));
}
}
