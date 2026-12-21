#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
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
    // Linux XP2 RVA 0x2237c20
    auto* row = new GreatPersonIndividual();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetActionCharges(query->GetInt(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionEffectTextOverride(nullptr);
    } else {
        row->SetActionEffectTextOverride(query->GetText(2));
    }
    row->SetIsActionEffectTileHighlighting(query->GetBool(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionNameTextOverride(nullptr);
    } else {
        row->SetActionNameTextOverride(query->GetText(4));
    }
    row->SetIsActionRequiresAdjacentBarbarianUnit(query->GetBool(5));
    row->SetIsActionRequiresAdjacentMountain(query->GetBool(6));
    row->SetIsActionRequiresAdjacentOwnedTile(query->GetBool(7));
    if (query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresCityGreatWorkObjectType(nullptr);
    } else {
        row->SetActionRequiresCityGreatWorkObjectType(query->GetText(8));
    }
    row->SetIsActionRequiresCityStateTerritory(query->GetBool(9));
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresCompletedDistrictType(nullptr);
    } else {
        row->SetActionRequiresCompletedDistrictType(query->GetText(10));
    }
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresEnemyMilitaryUnitWithinXTiles(Optional<int>(nullptr));
    } else {
        row->SetActionRequiresEnemyMilitaryUnitWithinXTiles(Optional<int>(query->GetInt(11)));
    }
    row->SetIsActionRequiresEnemyTerritory(query->GetBool(12));
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresGoldCost(Optional<int>(nullptr));
    } else {
        row->SetActionRequiresGoldCost(Optional<int>(query->GetInt(13)));
    }
    row->SetIsActionRequiresIncompleteSpaceRaceProject(query->GetBool(14));
    row->SetIsActionRequiresIncompleteWonder(query->GetBool(15));
    if (query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresLandMilitaryUnitWithinXTiles(Optional<int>(nullptr));
    } else {
        row->SetActionRequiresLandMilitaryUnitWithinXTiles(Optional<int>(query->GetInt(16)));
    }
    if (query->ColumnType(17) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresMilitaryUnitDomain(nullptr);
    } else {
        row->SetActionRequiresMilitaryUnitDomain(query->GetText(17));
    }
    if (query->ColumnType(18) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresMissingBuildingType(nullptr);
    } else {
        row->SetActionRequiresMissingBuildingType(query->GetText(18));
    }
    if (query->ColumnType(19) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresNearbyUnitWithTagA(nullptr);
    } else {
        row->SetActionRequiresNearbyUnitWithTagA(query->GetText(19));
    }
    if (query->ColumnType(20) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresNearbyUnitWithTagB(nullptr);
    } else {
        row->SetActionRequiresNearbyUnitWithTagB(query->GetText(20));
    }
    row->SetIsActionRequiresNoMilitaryUnit(query->GetBool(21));
    row->SetIsActionRequiresNonHostileTerritory(query->GetBool(22));
    if (query->ColumnType(23) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresOnOrAdjacentFeatureType(nullptr);
    } else {
        row->SetActionRequiresOnOrAdjacentFeatureType(query->GetText(23));
    }
    row->SetIsActionRequiresOnOrAdjacentNaturalWonder(query->GetBool(24));
    row->SetIsActionRequiresOwnedTile(query->GetBool(25));
    row->SetIsActionRequiresPlayerRelicSlot(query->GetBool(26));
    row->SetIsActionRequiresSuzerainTerritory(query->GetBool(27));
    row->SetIsActionRequiresUnitCanGainExperience(query->GetBool(28));
    if (query->ColumnType(29) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetActionRequiresUnitMilitaryFormation(nullptr);
    } else {
        row->SetActionRequiresUnitMilitaryFormation(query->GetText(29));
    }
    row->SetIsActionRequiresUnownedTile(query->GetBool(30));
    row->SetIsActionRequiresVisibleLuxury(query->GetBool(31));
    if (query->ColumnType(32) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAreaHighlightRadius(Optional<int>(nullptr));
    } else {
        row->SetAreaHighlightRadius(Optional<int>(query->GetInt(32)));
    }
    if (query->ColumnType(33) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBirthEffectTextOverride(nullptr);
    } else {
        row->SetBirthEffectTextOverride(query->GetText(33));
    }
    if (query->ColumnType(34) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBirthNameTextOverride(nullptr);
    } else {
        row->SetBirthNameTextOverride(query->GetText(34));
    }
    row->SetEraType(query->GetText(35));
    row->SetGender(query->GetText(36));
    row->SetGreatPersonClassType(query->GetText(37));
    row->SetGreatPersonIndividualType(query->GetText(38));
    row->SetName(query->GetText(39));
    return row;
}

} // namespace GameCore::Definition
