#pragma once
#include "GameCore/Definition/BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/BuildingPrereq.hpp"
namespace GameCore::Definition {
inline const char * BuildingPrereqPrereqBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join BuildingPrereqs as T2 on T2.PrereqBuilding = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BuildingPrereqPrereqBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingPrereq * row, const GameCore::Definition::Building * value) {
    row->SetPrereqBuildingReference(value);
}
}
