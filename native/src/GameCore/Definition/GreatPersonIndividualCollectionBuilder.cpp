#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatPersonIndividualCollectionBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fd3b0
const char * GreatPersonIndividualCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatPersonIndividuals";
}

// Linux XP2 RVA 0x21fd3c0
const char * GreatPersonIndividualCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActionCharges, ActionEffectTextOverride, ActionEffectTileHighlighting, "
           "ActionNameTextOverride, ActionRequiresAdjacentBarbarianUnit, ActionRequiresAdjacentMountain, "
           "ActionRequiresAdjacentOwnedTile, ActionRequiresCityGreatWorkObjectType, "
           "ActionRequiresCityStateTerritory, ActionRequiresCompletedDistrictType, "
           "ActionRequiresEnemyMilitaryUnitWithinXTiles, ActionRequiresEnemyTerritory, ActionRequiresGoldCost, "
           "ActionRequiresIncompleteSpaceRaceProject, ActionRequiresIncompleteWonder, "
           "ActionRequiresLandMilitaryUnitWithinXTiles, ActionRequiresMilitaryUnitDomain, "
           "ActionRequiresMissingBuildingType, ActionRequiresNearbyUnitWithTagA, "
           "ActionRequiresNearbyUnitWithTagB, ActionRequiresNoMilitaryUnit, ActionRequiresNonHostileTerritory, "
           "ActionRequiresOnOrAdjacentFeatureType, ActionRequiresOnOrAdjacentNaturalWonder, "
           "ActionRequiresOwnedTile, ActionRequiresPlayerRelicSlot, ActionRequiresSuzerainTerritory, "
           "ActionRequiresUnitCanGainExperience, ActionRequiresUnitMilitaryFormation, ActionRequiresUnownedTile,"
           " ActionRequiresVisibleLuxury, AreaHighlightRadius, BirthEffectTextOverride, BirthNameTextOverride, "
           "EraType, Gender, GreatPersonClassType, GreatPersonIndividualType, Name FROM GreatPersonIndividuals "
           "ORDER BY rowid";
}

// Linux XP2 RVA 0x21fcc90
GreatPersonIndividual * GreatPersonIndividualCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<GreatPersonIndividual>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetActionCharges(query->GetInt(1));
    row->SetActionEffectTextOverride(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetIsActionEffectTileHighlighting(query->GetBool(3));
    row->SetActionNameTextOverride(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    row->SetIsActionRequiresAdjacentBarbarianUnit(query->GetBool(5));
    row->SetIsActionRequiresAdjacentMountain(query->GetBool(6));
    row->SetIsActionRequiresAdjacentOwnedTile(query->GetBool(7));
    row->SetActionRequiresCityGreatWorkObjectType(query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(8));
    row->SetIsActionRequiresCityStateTerritory(query->GetBool(9));
    row->SetActionRequiresCompletedDistrictType(query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(10));
    row->SetActionRequiresEnemyMilitaryUnitWithinXTiles(query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(11)));
    row->SetIsActionRequiresEnemyTerritory(query->GetBool(12));
    row->SetActionRequiresGoldCost(query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(13)));
    row->SetIsActionRequiresIncompleteSpaceRaceProject(query->GetBool(14));
    row->SetIsActionRequiresIncompleteWonder(query->GetBool(15));
    row->SetActionRequiresLandMilitaryUnitWithinXTiles(query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(16)));
    row->SetActionRequiresMilitaryUnitDomain(query->ColumnType(17) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(17));
    row->SetActionRequiresMissingBuildingType(query->ColumnType(18) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(18));
    row->SetActionRequiresNearbyUnitWithTagA(query->ColumnType(19) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(19));
    row->SetActionRequiresNearbyUnitWithTagB(query->ColumnType(20) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(20));
    row->SetIsActionRequiresNoMilitaryUnit(query->GetBool(21));
    row->SetIsActionRequiresNonHostileTerritory(query->GetBool(22));
    row->SetActionRequiresOnOrAdjacentFeatureType(query->ColumnType(23) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(23));
    row->SetIsActionRequiresOnOrAdjacentNaturalWonder(query->GetBool(24));
    row->SetIsActionRequiresOwnedTile(query->GetBool(25));
    row->SetIsActionRequiresPlayerRelicSlot(query->GetBool(26));
    row->SetIsActionRequiresSuzerainTerritory(query->GetBool(27));
    row->SetIsActionRequiresUnitCanGainExperience(query->GetBool(28));
    row->SetActionRequiresUnitMilitaryFormation(query->ColumnType(29) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(29));
    row->SetIsActionRequiresUnownedTile(query->GetBool(30));
    row->SetIsActionRequiresVisibleLuxury(query->GetBool(31));
    row->SetAreaHighlightRadius(query->ColumnType(32) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(32)));
    row->SetBirthEffectTextOverride(query->ColumnType(33) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(33));
    row->SetBirthNameTextOverride(query->ColumnType(34) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(34));
    row->SetEraType(query->GetText(35));
    row->SetGender(query->GetText(36));
    row->SetGreatPersonClassType(query->GetText(37));
    row->SetGreatPersonIndividualType(query->GetText(38));
    row->SetName(query->GetText(39));
    return row.release();
}

} // namespace GameCore::Definition
