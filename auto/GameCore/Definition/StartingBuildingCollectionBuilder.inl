#pragma once
#include "GameCore/Definition/StartingBuildingCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * StartingBuildingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingBuildings";
}
}
namespace GameCore::Definition {
inline const char * StartingBuildingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Building, District, Era, MinDifficulty, MinorOnly FROM StartingBuildings ORDER BY "
           "rowid";
}
}
