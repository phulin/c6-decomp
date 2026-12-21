#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BuildingCollectionBuilder.hpp"
#include "GameCore/Definition/Building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed540
const char * BuildingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Buildings";
}

// Linux XP2 RVA 0x21ed550
const char * BuildingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentCapital, AdjacentDistrict, AdjacentImprovement, AdjacentResource, "
           "AdjacentToMountain, AdvisorType, AllowsHolyCity, BuildingType, Capital, CitizenSlots, "
           "CityAdjacentTerrain, Coast, Cost, DefenseModifier, Description, EnabledByReligion, Entertainment, "
           "GovernmentTierRequirement, GrantFortification, Housing, InternalOnly, IsWonder, Maintenance, "
           "MaxPlayerInstances, MaxWorldInstances, MustBeAdjacentLand, MustBeLake, MustNotBeLake, MustPurchase, "
           "Name, ObsoleteEra, OuterDefenseHitPoints, OuterDefenseStrength, PrereqCivic, PrereqDistrict, "
           "PrereqTech, PurchaseYield, Quote, QuoteAudio, RegionalRange, RequiresAdjacentRiver, "
           "RequiresPlacement, RequiresReligion, RequiresRiver, TraitType, UnlocksGovernmentPolicy FROM "
           "Buildings ORDER BY rowid";
}

// Linux XP2 RVA 0x21ecd30
Building * BuildingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2224640
    auto* row = new Building();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAdjacentCapital(query->GetBool(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdjacentDistrict(nullptr);
    } else {
        row->SetAdjacentDistrict(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdjacentImprovement(nullptr);
    } else {
        row->SetAdjacentImprovement(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdjacentResource(nullptr);
    } else {
        row->SetAdjacentResource(query->GetText(4));
    }
    row->SetIsAdjacentToMountain(query->GetBool(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdvisorType(nullptr);
    } else {
        row->SetAdvisorType(query->GetText(6));
    }
    row->SetIsAllowsHolyCity(query->GetBool(7));
    row->SetBuildingType(query->GetText(8));
    row->SetIsCapital(query->GetBool(9));
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCitizenSlots(Optional<int>(nullptr));
    } else {
        row->SetCitizenSlots(Optional<int>(query->GetInt(10)));
    }
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCityAdjacentTerrain(nullptr);
    } else {
        row->SetCityAdjacentTerrain(query->GetText(11));
    }
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsCoast(Optional<bool>(nullptr));
    } else {
        row->SetIsCoast(Optional<bool>(query->GetBool(12)));
    }
    row->SetCost(query->GetInt(13));
    row->SetDefenseModifier(query->GetInt(14));
    if (query->ColumnType(15) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(15));
    }
    row->SetIsEnabledByReligion(query->GetBool(16));
    row->SetEntertainment(query->GetInt(17));
    if (query->ColumnType(18) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGovernmentTierRequirement(nullptr);
    } else {
        row->SetGovernmentTierRequirement(query->GetText(18));
    }
    row->SetGrantFortification(query->GetInt(19));
    row->SetHousing(query->GetInt(20));
    row->SetIsInternalOnly(query->GetBool(21));
    row->SetIsIsWonder(query->GetBool(22));
    row->SetMaintenance(query->GetInt(23));
    row->SetMaxPlayerInstances(query->GetInt(24));
    row->SetMaxWorldInstances(query->GetInt(25));
    row->SetIsMustBeAdjacentLand(query->GetBool(26));
    row->SetIsMustBeLake(query->GetBool(27));
    row->SetIsMustNotBeLake(query->GetBool(28));
    row->SetIsMustPurchase(query->GetBool(29));
    row->SetName(query->GetText(30));
    row->SetObsoleteEra(query->GetText(31));
    if (query->ColumnType(32) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetOuterDefenseHitPoints(Optional<int>(nullptr));
    } else {
        row->SetOuterDefenseHitPoints(Optional<int>(query->GetInt(32)));
    }
    row->SetOuterDefenseStrength(query->GetInt(33));
    if (query->ColumnType(34) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(34));
    }
    if (query->ColumnType(35) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqDistrict(nullptr);
    } else {
        row->SetPrereqDistrict(query->GetText(35));
    }
    if (query->ColumnType(36) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(36));
    }
    if (query->ColumnType(37) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPurchaseYield(nullptr);
    } else {
        row->SetPurchaseYield(query->GetText(37));
    }
    if (query->ColumnType(38) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetQuote(nullptr);
    } else {
        row->SetQuote(query->GetText(38));
    }
    if (query->ColumnType(39) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetQuoteAudio(nullptr);
    } else {
        row->SetQuoteAudio(query->GetText(39));
    }
    row->SetRegionalRange(query->GetInt(40));
    row->SetIsRequiresAdjacentRiver(query->GetBool(41));
    row->SetIsRequiresPlacement(query->GetBool(42));
    row->SetIsRequiresReligion(query->GetBool(43));
    row->SetIsRequiresRiver(query->GetBool(44));
    if (query->ColumnType(45) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTraitType(nullptr);
    } else {
        row->SetTraitType(query->GetText(45));
    }
    if (query->ColumnType(46) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsUnlocksGovernmentPolicy(Optional<bool>(nullptr));
    } else {
        row->SetIsUnlocksGovernmentPolicy(Optional<bool>(query->GetBool(46)));
    }
    return row;
}

} // namespace GameCore::Definition
