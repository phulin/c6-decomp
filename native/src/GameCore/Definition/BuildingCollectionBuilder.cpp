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
    auto row = std::make_unique<Building>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAdjacentCapital(query->GetBool(1));
    row->SetAdjacentDistrict(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetAdjacentImprovement(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetAdjacentResource(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    row->SetIsAdjacentToMountain(query->GetBool(5));
    row->SetAdvisorType(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(6));
    row->SetIsAllowsHolyCity(query->GetBool(7));
    row->SetBuildingType(query->GetText(8));
    row->SetIsCapital(query->GetBool(9));
    row->SetCitizenSlots(query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(10)));
    row->SetCityAdjacentTerrain(query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(11));
    row->SetIsCoast(query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL ? Optional<bool>(nullptr) : Optional<bool>(query->GetBool(12)));
    row->SetCost(query->GetInt(13));
    row->SetDefenseModifier(query->GetInt(14));
    row->SetDescription(query->ColumnType(15) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(15));
    row->SetIsEnabledByReligion(query->GetBool(16));
    row->SetEntertainment(query->GetInt(17));
    row->SetGovernmentTierRequirement(query->ColumnType(18) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(18));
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
    row->SetOuterDefenseHitPoints(query->ColumnType(32) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(32)));
    row->SetOuterDefenseStrength(query->GetInt(33));
    row->SetPrereqCivic(query->ColumnType(34) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(34));
    row->SetPrereqDistrict(query->ColumnType(35) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(35));
    row->SetPrereqTech(query->ColumnType(36) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(36));
    row->SetPurchaseYield(query->ColumnType(37) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(37));
    row->SetQuote(query->ColumnType(38) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(38));
    row->SetQuoteAudio(query->ColumnType(39) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(39));
    row->SetRegionalRange(query->GetInt(40));
    row->SetIsRequiresAdjacentRiver(query->GetBool(41));
    row->SetIsRequiresPlacement(query->GetBool(42));
    row->SetIsRequiresReligion(query->GetBool(43));
    row->SetIsRequiresRiver(query->GetBool(44));
    row->SetTraitType(query->ColumnType(45) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(45));
    row->SetIsUnlocksGovernmentPolicy(query->ColumnType(46) == Database::ColumnTypes::COLTYPE_NULL ? Optional<bool>(nullptr) : Optional<bool>(query->GetBool(46)));
    return row.release();
}

} // namespace GameCore::Definition
