#include "GameCore/Definition/EmergencyScoreSourceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f71c0
GameCore::Definition::EmergencyScoreSource * EmergencyScoreSourceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<EmergencyScoreSource>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAttackedEnemyCity(query->GetBool(1));
    row->SetDescription(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetEmergencyType(query->GetText(3));
    row->SetIsFromAtWar(query->GetBool(4));
    row->SetIsFromBadCO2Footprint(query->GetBool(5));
    row->SetFromBuilding(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(6));
    row->SetIsFromCO2Footprint(query->GetBool(7));
    row->SetFromDistrict(query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(8));
    row->SetIsFromFavor(query->GetBool(9));
    row->SetIsFromGold(query->GetBool(10));
    row->SetFromGreatPerson(query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(11));
    row->SetFromProject(query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(12));
    row->SetIsFromSacrificedUnitStrength(query->GetBool(13));
    row->SetIsKilledEnemyUnit(query->GetBool(14));
    row->SetIsMilitaryInEnemyTerritory(query->GetBool(15));
    row->SetIsReligionAttackedEnemy(query->GetBool(16));
    row->SetIsReligiousInEnemyTerritory(query->GetBool(17));
    row->SetIsReligiousUnitsInEnemyTerritory(query->GetBool(18));
    row->SetScoreAmount(query->GetInt(19));
    row->SetScoreSourceType(query->ColumnType(20) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(20));
    row->SetIsSpreadReligion(query->GetBool(21));
    return row.release();
}

// Linux XP2 RVA 0x21f7550
const char * EmergencyScoreSourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyScoreSources";
}

// Linux XP2 RVA 0x21f7560
const char * EmergencyScoreSourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AttackedEnemyCity, Description, EmergencyType, FromAtWar, FromBadCO2Footprint, "
           "FromBuilding, FromCO2Footprint, FromDistrict, FromFavor, FromGold, FromGreatPerson, FromProject, "
           "FromSacrificedUnitStrength, KilledEnemyUnit, MilitaryInEnemyTerritory, ReligionAttackedEnemy, "
           "ReligiousInEnemyTerritory, ReligiousUnitsInEnemyTerritory, ScoreAmount, ScoreSourceType, "
           "SpreadReligion FROM EmergencyScoreSources ORDER BY rowid";
}

} // namespace GameCore::Definition
