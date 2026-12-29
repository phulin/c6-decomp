#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
namespace GameCore::Definition {
inline const char * StartEraCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartEras";
}
}
namespace GameCore::Definition {
inline const char * StartEraCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictProductionRate, EraType, Faith, FirstTurnCivicChange, Gold, GrowthRate, "
           "IgnoreGoodyHutTurn, ObsoleteReligion, ProductionRate, StartingAmenitiesCapital, "
           "StartingAmenitiesOtherCities, StartingHousingCapital, StartingHousingOtherCities, "
           "StartingMeleeStrengthMajor, StartingMeleeStrengthMinor, StartingPopulationCapital, "
           "StartingPopulationOtherCities, StartingRangedStrengthMajor, StartingRangedStrengthMinor, Tiles, Year"
           " FROM StartEras ORDER BY rowid";
}
}
