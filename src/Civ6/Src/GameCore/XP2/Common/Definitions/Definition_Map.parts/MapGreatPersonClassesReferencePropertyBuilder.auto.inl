#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.parts/MapGreatPersonClassesReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
namespace GameCore::Definition {
inline const char * MapGreatPersonClassesReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Map_GreatPersonClasses as T1 "
           "inner join Maps as T2 on T2.MapSizeType = T1.MapSizeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void MapGreatPersonClassesReferencePropertyBuilder::AssignProperty(Map * map, Map_GreatPersonClassReferenceCollection && greatPersonClassesReference) {
    map->SetGreatPersonClassesReference(std::move(greatPersonClassesReference));
}
}
