#pragma once
#include "GameCore/Definition/Map_GreatPersonClassCollectionBuilder.hpp"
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
