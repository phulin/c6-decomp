#pragma once
#include "GameCore/Definition/BuildingUnitsPermittedCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
namespace GameCore::Definition {
inline const char * BuildingUnitsPermittedCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Unit_BuildingPrereqs as T2 on T2.Unit = T1.UnitType "
           "inner join Buildings as T3 on T3.BuildingType = T2.PrereqBuilding "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BuildingUnitsPermittedCollectionPropertyBuilder::AssignProperty(Building * building, UnitReferenceCollection && unitsPermittedCollection) {
    building->SetUnitsPermittedCollection(std::move(unitsPermittedCollection));
}
}
