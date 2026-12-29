#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.parts/Map_GreatPersonClassMapSizeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.h"
namespace GameCore::Definition {
inline const char * Map_GreatPersonClassMapSizeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Maps as T1 "
           "inner join Map_GreatPersonClasses as T2 on T2.MapSizeType = T1.MapSizeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Map_GreatPersonClassMapSizeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Map_GreatPersonClass * row, const GameCore::Definition::Map * value) {
    row->SetMapSizeReference(value);
}
}
