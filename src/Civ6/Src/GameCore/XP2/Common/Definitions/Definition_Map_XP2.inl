#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_XP2.h"
namespace GameCore::Definition {
inline const char * Map_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Maps_XP2";
}
}
namespace GameCore::Definition {
inline const char * Map_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CO2For1DegreeTempRise, DesertPlotCountToLabel, LakePlotCountToLabel, MapSizeType, "
           "MountainPlotCountToLabel, OceanPlotCountToLabel, SeaPlotCountToLabel FROM Maps_XP2 ORDER BY rowid";
}
}
