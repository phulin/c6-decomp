#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingPrereq.parts/BuildingPrereqPrereqBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingPrereq.h"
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
