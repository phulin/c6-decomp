#include "GameCore/Definition/StartEraCollectionBuilder.hpp"
#include "GameCore/Definition/StartEra.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22183c0
const char * StartEraCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartEras";
}

// Linux XP2 RVA 0x22183d0
const char * StartEraCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictProductionRate, EraType, Faith, FirstTurnCivicChange, Gold, GrowthRate, "
           "IgnoreGoodyHutTurn, ObsoleteReligion, ProductionRate, StartingAmenitiesCapital, "
           "StartingAmenitiesOtherCities, StartingHousingCapital, StartingHousingOtherCities, "
           "StartingMeleeStrengthMajor, StartingMeleeStrengthMinor, StartingPopulationCapital, "
           "StartingPopulationOtherCities, StartingRangedStrengthMajor, StartingRangedStrengthMinor, Tiles, Year"
           " FROM StartEras ORDER BY rowid";
}

} // namespace GameCore::Definition
