#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MapTemperature.h"
namespace GameCore::Definition {
inline const char * MapTemperatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MapTemperatures";
}
}
namespace GameCore::Definition {
inline const char * MapTemperatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AverageStartingTemperature, Description, MapTemperatureType, Name, Scale FROM "
           "MapTemperatures ORDER BY rowid";
}
}
