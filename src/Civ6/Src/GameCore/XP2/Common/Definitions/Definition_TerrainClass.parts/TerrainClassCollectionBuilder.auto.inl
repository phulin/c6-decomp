#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
namespace GameCore::Definition {
inline const char * TerrainClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TerrainClasses";
}
}
namespace GameCore::Definition {
inline const char * TerrainClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, TerrainClassType FROM TerrainClasses ORDER BY rowid";
}
}
