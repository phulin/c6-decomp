#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGreatPersonPointsReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
namespace GameCore::Definition {
inline const char * BuildingGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_GreatPersonPoints as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BuildingGreatPersonPointsReferencePropertyBuilder::AssignProperty(Building * building, Building_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    building->SetGreatPersonPointsReference(std::move(greatPersonPointsReference));
}
}
