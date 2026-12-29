#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_TourismBomb_XP2.parts/Building_TourismBomb_XP2BuildingReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_TourismBomb_XP2.h"
namespace GameCore::Definition {
inline const char * Building_TourismBomb_XP2BuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Building_TourismBombs_XP2 as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Building_TourismBomb_XP2BuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_TourismBomb_XP2 * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}
}
