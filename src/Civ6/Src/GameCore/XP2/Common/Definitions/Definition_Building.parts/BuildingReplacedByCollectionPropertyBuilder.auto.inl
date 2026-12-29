#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingReplacedByCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
namespace GameCore::Definition {
inline const char * BuildingReplacedByCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BuildingReplaces as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.ReplacesBuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BuildingReplacedByCollectionPropertyBuilder::AssignProperty(Building * building, BuildingReplaceReferenceCollection && replacedByCollection) {
    building->SetReplacedByCollection(std::move(replacedByCollection));
}
}
