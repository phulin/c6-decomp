#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingYieldsPerEraPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
namespace GameCore::Definition {
inline const char * BuildingYieldsPerEraPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_YieldsPerEra as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BuildingYieldsPerEraPropertyBuilder::AssignProperty(Building * building, Building_YieldPerEraReferenceCollection && yieldsPerEra) {
    building->SetYieldsPerEra(std::move(yieldsPerEra));
}
}
