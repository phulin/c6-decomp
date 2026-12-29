#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/BoostBuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
namespace GameCore::Definition {
inline const char * BoostBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Boosts as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BoostBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}
}
