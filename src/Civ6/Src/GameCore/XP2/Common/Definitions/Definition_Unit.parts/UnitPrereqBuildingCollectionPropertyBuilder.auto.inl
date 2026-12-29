#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPrereqBuildingCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
namespace GameCore::Definition {
inline const char * UnitPrereqBuildingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Unit_BuildingPrereqs as T2 on T2.PrereqBuilding = T1.BuildingType "
           "inner join Units as T3 on T3.UnitType = T2.Unit "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void UnitPrereqBuildingCollectionPropertyBuilder::AssignProperty(Unit * unit, BuildingReferenceCollection && prereqBuildingCollection) {
    unit->SetPrereqBuildingCollection(std::move(prereqBuildingCollection));
}
}
