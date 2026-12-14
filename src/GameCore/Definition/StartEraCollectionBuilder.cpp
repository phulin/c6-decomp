#include "Database/interfaces.hpp"
#include "c6/initialization/initialization.hpp"
#include <memory>
#include "GameCore/Definition/StartEraCollectionBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218100
StartEra* StartEraCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<StartEra>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictProductionRate(query->GetInt(1));
    row->SetEraType(query->GetText(2));
    row->SetFaith(query->GetInt(3));
    row->SetIsFirstTurnCivicChange(query->GetBool(4));
    row->SetGold(query->GetInt(5));
    row->SetGrowthRate(query->GetInt(6));
    row->SetIsIgnoreGoodyHutTurn(query->GetBool(7));
    row->SetIsObsoleteReligion(query->GetBool(8));
    row->SetProductionRate(query->GetInt(9));
    row->SetStartingAmenitiesCapital(query->GetInt(10));
    row->SetStartingAmenitiesOtherCities(query->GetInt(11));
    row->SetStartingHousingCapital(query->GetInt(12));
    row->SetStartingHousingOtherCities(query->GetInt(13));
    row->SetStartingMeleeStrengthMajor(query->GetInt(14));
    row->SetStartingMeleeStrengthMinor(query->GetInt(15));
    row->SetStartingPopulationCapital(query->GetInt(16));
    row->SetStartingPopulationOtherCities(query->GetInt(17));
    row->SetStartingRangedStrengthMajor(query->GetInt(18));
    row->SetStartingRangedStrengthMinor(query->GetInt(19));
    row->SetTiles(query->GetInt(20));
    row->SetYear(query->GetInt(21));
    return row.release();
}

// Linux XP2 RVA 0x22183c0
const char* StartEraCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartEras";
}

// Linux XP2 RVA 0x22183d0
const char* StartEraCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictProductionRate, EraType, Faith, FirstTurnCivicChange, Gold, GrowthRate, "
           "IgnoreGoodyHutTurn, ObsoleteReligion, ProductionRate, StartingAmenitiesCapital, "
           "StartingAmenitiesOtherCities, StartingHousingCapital, StartingHousingOtherCities, "
           "StartingMeleeStrengthMajor, StartingMeleeStrengthMinor, StartingPopulationCapital, "
           "StartingPopulationOtherCities, StartingRangedStrengthMajor, StartingRangedStrengthMinor, Tiles, Year"
           " FROM StartEras ORDER BY rowid";
}

} // namespace GameCore::Definition
