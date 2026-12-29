#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.h"
namespace GameCore::Definition {
inline const char * Map_GreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Map_GreatPersonClasses";
}
}
namespace GameCore::Definition {
inline const char * Map_GreatPersonClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatPersonClassType, MapSizeType, MaxWorldInstances FROM Map_GreatPersonClasses ORDER"
           " BY rowid";
}
}
