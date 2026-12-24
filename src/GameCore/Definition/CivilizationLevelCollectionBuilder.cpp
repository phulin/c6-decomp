#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/CivilizationLevelCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eff50
GameCore::Definition::CivilizationLevel * CivilizationLevelCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a540
    auto* row = new CivilizationLevel();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsCanAnnexTilesWithCulture(query->GetBool(1));
    row->SetIsCanAnnexTilesWithGold(query->GetBool(2));
    row->SetIsCanAnnexTilesWithReceivedInfluence(query->GetBool(3));
    row->SetIsCanBuildWonders(query->GetBool(4));
    row->SetIsCanEarnGreatPeople(query->GetBool(5));
    row->SetIsCanFoundCities(query->GetBool(6));
    row->SetIsCanGiveInfluence(query->GetBool(7));
    row->SetIsCanReceiveInfluence(query->GetBool(8));
    row->SetCivilizationLevelType(query->GetText(9));
    row->SetIsIgnoresUnitStrategicResourceRequirements(query->GetBool(10));
    row->SetStartingTilesForCity(query->GetInt(11));
    return row;
}

// Linux XP2 RVA 0x21f0100
const char * CivilizationLevelCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivilizationLevels";
}

// Linux XP2 RVA 0x21f0110
const char * CivilizationLevelCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CanAnnexTilesWithCulture, CanAnnexTilesWithGold, CanAnnexTilesWithReceivedInfluence, "
           "CanBuildWonders, CanEarnGreatPeople, CanFoundCities, CanGiveInfluence, CanReceiveInfluence, "
           "CivilizationLevelType, IgnoresUnitStrategicResourceRequirements, StartingTilesForCity FROM "
           "CivilizationLevels ORDER BY rowid";
}

} // namespace GameCore::Definition
