#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DistrictCollectionBuilder.hpp"
#include "GameCore/Definition/District.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f51d0
const char * DistrictCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Districts";
}

// Linux XP2 RVA 0x21f51e0
const char * DistrictCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentToLand, AdvisorType, AirSlots, AllowsHolyCity, Appeal, Aqueduct, CanAttack, "
           "CaptureRemovesBuildings, CaptureRemovesCityDefenses, CaptureRemovesDistrict, CitizenSlots, "
           "CityCenter, CityStrengthModifier, Coast, Cost, CostProgressionModel, CostProgressionParam1, "
           "Description, DistrictType, Entertainment, FreeEmbark, HitPoints, Housing, InternalOnly, Maintenance,"
           " MaxPerPlayer, MilitaryDomain, Name, NoAdjacentCity, OnePerCity, PlunderAmount, PlunderType, "
           "PrereqCivic, PrereqTech, RequiresPlacement, RequiresPopulation, TradeEmbark, TraitType, TravelTime, "
           "ZOC FROM Districts ORDER BY rowid";
}

// Linux XP2 RVA 0x21f4bb0
District * DistrictCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<District>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAdjacentToLand(query->GetBool(1));
    row->SetAdvisorType(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetAirSlots(query->GetInt(3));
    row->SetIsAllowsHolyCity(query->GetBool(4));
    row->SetAppeal(query->GetInt(5));
    row->SetIsAqueduct(query->GetBool(6));
    row->SetIsCanAttack(query->GetBool(7));
    row->SetIsCaptureRemovesBuildings(query->GetBool(8));
    row->SetIsCaptureRemovesCityDefenses(query->GetBool(9));
    row->SetIsCaptureRemovesDistrict(query->GetBool(10));
    row->SetCitizenSlots(query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(11)));
    row->SetIsCityCenter(query->GetBool(12));
    row->SetCityStrengthModifier(query->GetInt(13));
    row->SetIsCoast(query->GetBool(14));
    row->SetCost(query->GetInt(15));
    row->SetCostProgressionModel(query->GetText(16));
    row->SetCostProgressionParam1(query->GetInt(17));
    row->SetDescription(query->ColumnType(18) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(18));
    row->SetDistrictType(query->GetText(19));
    row->SetEntertainment(query->GetInt(20));
    row->SetIsFreeEmbark(query->GetBool(21));
    row->SetHitPoints(query->ColumnType(22) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(22)));
    row->SetHousing(query->GetInt(23));
    row->SetIsInternalOnly(query->GetBool(24));
    row->SetMaintenance(query->GetInt(25));
    row->SetMaxPerPlayer(query->GetFloat(26));
    row->SetMilitaryDomain(query->GetText(27));
    row->SetName(query->GetText(28));
    row->SetIsNoAdjacentCity(query->GetBool(29));
    row->SetIsOnePerCity(query->GetBool(30));
    row->SetPlunderAmount(query->GetInt(31));
    row->SetPlunderType(query->GetText(32));
    row->SetPrereqCivic(query->ColumnType(33) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(33));
    row->SetPrereqTech(query->ColumnType(34) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(34));
    row->SetIsRequiresPlacement(query->GetBool(35));
    row->SetIsRequiresPopulation(query->GetBool(36));
    row->SetIsTradeEmbark(query->GetBool(37));
    row->SetTraitType(query->ColumnType(38) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(38));
    row->SetTravelTime(query->GetInt(39));
    row->SetIsZOC(query->ColumnType(40) == Database::ColumnTypes::COLTYPE_NULL ? Optional<bool>(nullptr) : Optional<bool>(query->GetBool(40)));
    return row.release();
}

} // namespace GameCore::Definition
