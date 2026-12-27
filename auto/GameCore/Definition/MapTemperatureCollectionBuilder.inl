#pragma once
#include "GameCore/Definition/MapTemperatureCollectionBuilder.hpp"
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
