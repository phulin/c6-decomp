#include "GameCore/Definition/MapTemperatureCollectionBuilder.hpp"
#include "GameCore/Definition/MapTemperature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202400
const char * MapTemperatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MapTemperatures";
}

// Linux XP2 RVA 0x2202410
const char * MapTemperatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AverageStartingTemperature, Description, MapTemperatureType, Name, Scale FROM "
           "MapTemperatures ORDER BY rowid";
}

} // namespace GameCore::Definition
