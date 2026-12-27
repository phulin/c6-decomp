#pragma once
#include "GameCore/Definition/TerrainClassCollectionBuilder.hpp"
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
