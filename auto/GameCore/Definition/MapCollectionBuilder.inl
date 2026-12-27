#pragma once
#include "GameCore/Definition/MapCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * MapCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Maps";
}
}
namespace GameCore::Definition {
inline const char * MapCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Continents, DefaultPlayers, Description, EstimatedNumCities, FeatureGrainChange, "
           "FogTilesPerBarbarianCamp, GridHeight, GridWidth, MapSizeType, Name, NumCitiesPolicyCostMod, "
           "NumCitiesTechCostMod, NumCitiesUnhealthPercent, NumNaturalWonders, PlateValue, ResearchPercent, "
           "TargetNumCities, TerrainGrainChange, UnitNameModifier FROM Maps ORDER BY rowid";
}
}
