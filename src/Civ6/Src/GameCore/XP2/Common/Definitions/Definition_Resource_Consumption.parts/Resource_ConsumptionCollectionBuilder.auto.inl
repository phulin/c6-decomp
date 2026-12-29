#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
namespace GameCore::Definition {
inline const char * Resource_ConsumptionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_Consumption";
}
}
namespace GameCore::Definition {
inline const char * Resource_ConsumptionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Accumulate, BaseExtractionRate, CO2perkWh, ImprovedExtractionRate, ObsoleteTech, "
           "PowerProvided, ResourceType, StockpileCap FROM Resource_Consumption ORDER BY rowid";
}
}
