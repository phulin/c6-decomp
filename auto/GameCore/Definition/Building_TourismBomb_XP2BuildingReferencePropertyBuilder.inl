#pragma once
#include "GameCore/Definition/Building_TourismBomb_XP2BuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2.hpp"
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
