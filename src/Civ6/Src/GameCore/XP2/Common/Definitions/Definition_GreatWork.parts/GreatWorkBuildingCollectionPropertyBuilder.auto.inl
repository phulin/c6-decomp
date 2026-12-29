#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
namespace GameCore::Definition {
inline const char * GreatWorkBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Building_GreatWorks as T2 on T2.BuildingType = T1.BuildingType "
           "inner join GreatWorkSlotTypes as T3 on T3.GreatWorkSlotType = T2.GreatWorkSlotType "
           "inner join GreatWork_ValidSubTypes as T4 on T4.GreatWorkSlotType = T3.GreatWorkSlotType "
           "inner join GreatWorkObjectTypes as T5 on T5.GreatWorkObjectType = T4.GreatWorkObjectType "
           "inner join GreatWorks as T6 on T6.GreatWorkObjectType = T5.GreatWorkObjectType "
           "where T6.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void GreatWorkBuildingCollectionPropertyBuilder::AssignProperty(GreatWork * greatWork, BuildingReferenceCollection && buildingCollection) {
    greatWork->SetBuildingCollection(std::move(buildingCollection));
}
}
