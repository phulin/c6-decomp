#pragma once
#include "GameCore/Definition/Resource_ConsumptionCollectionBuilder.hpp"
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
