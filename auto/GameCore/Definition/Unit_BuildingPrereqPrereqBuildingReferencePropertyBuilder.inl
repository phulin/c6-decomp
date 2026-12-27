#pragma once
#include "GameCore/Definition/Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit_BuildingPrereq.hpp"
namespace GameCore::Definition {
inline const char * Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Unit_BuildingPrereqs as T2 on T2.PrereqBuilding = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Unit_BuildingPrereqPrereqBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_BuildingPrereq * row, const GameCore::Definition::Building * value) {
    row->SetPrereqBuildingReference(value);
}
}
