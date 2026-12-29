#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.h"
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
