#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitCollectionBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c180
const char * UnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Units";
}

// Linux XP2 RVA 0x221c190
const char * UnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, AirSlots, AllowBarbarians, AntiAirCombat, BaseMoves, BaseSightRange, "
           "Bombard, BuildCharges, CanCapture, CanEarnExperience, CanRetreatWhenCaptured, CanTargetAir, "
           "CanTrain, Combat, Cost, CostProgressionModel, CostProgressionParam1, Description, DisasterCharges, "
           "Domain, EnabledByReligion, EvangelizeBelief, ExtractsArtifacts, Flavor, FormationClass, FoundCity, "
           "FoundReligion, IgnoreMoves, ImmediatelyName, InitialLevel, LaunchInquisition, LeaderType, "
           "Maintenance, MakeTradeRoute, MandatoryObsoleteCivic, MandatoryObsoleteTech, MustPurchase, Name, "
           "NumRandomChoices, ObsoleteCivic, ObsoleteTech, ParkCharges, PopulationCost, PrereqCivic, "
           "PrereqDistrict, PrereqPopulation, PrereqTech, PromotionClass, PseudoYieldType, PurchaseYield, Range,"
           " RangedCombat, ReligionEvictPercent, ReligiousHealCharges, ReligiousStrength, RequiresInquisition, "
           "SpreadCharges, Spy, Stackable, StrategicResource, TeamVisibility, TrackReligion, TraitType, "
           "UnitType, UseMaxMeleeTrainedStrength, WMDCapable, ZoneOfControl FROM Units ORDER BY rowid";
}

// Linux XP2 RVA 0x221b780
Unit * UnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Unit>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAdvisorType(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetAirSlots(query->GetInt(2));
    row->SetIsAllowBarbarians(query->GetBool(3));
    row->SetAntiAirCombat(query->GetInt(4));
    row->SetBaseMoves(query->GetInt(5));
    row->SetBaseSightRange(query->GetInt(6));
    row->SetBombard(query->GetInt(7));
    row->SetBuildCharges(query->GetInt(8));
    row->SetIsCanCapture(query->GetBool(9));
    row->SetIsCanEarnExperience(query->GetBool(10));
    row->SetIsCanRetreatWhenCaptured(query->GetBool(11));
    row->SetIsCanTargetAir(query->GetBool(12));
    row->SetIsCanTrain(query->GetBool(13));
    row->SetCombat(query->GetInt(14));
    row->SetCost(query->GetInt(15));
    row->SetCostProgressionModel(query->GetText(16));
    row->SetCostProgressionParam1(query->GetInt(17));
    row->SetDescription(query->ColumnType(18) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(18));
    row->SetDisasterCharges(query->GetInt(19));
    row->SetDomain(query->GetText(20));
    row->SetIsEnabledByReligion(query->GetBool(21));
    row->SetIsEvangelizeBelief(query->GetBool(22));
    row->SetIsExtractsArtifacts(query->GetBool(23));
    row->SetFlavor(query->ColumnType(24) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(24));
    row->SetFormationClass(query->GetText(25));
    row->SetIsFoundCity(query->GetBool(26));
    row->SetIsFoundReligion(query->GetBool(27));
    row->SetIsIgnoreMoves(query->GetBool(28));
    row->SetIsImmediatelyName(query->GetBool(29));
    row->SetInitialLevel(query->GetInt(30));
    row->SetIsLaunchInquisition(query->GetBool(31));
    row->SetLeaderType(query->ColumnType(32) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(32));
    row->SetMaintenance(query->GetInt(33));
    row->SetIsMakeTradeRoute(query->GetBool(34));
    row->SetMandatoryObsoleteCivic(query->ColumnType(35) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(35));
    row->SetMandatoryObsoleteTech(query->ColumnType(36) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(36));
    row->SetIsMustPurchase(query->GetBool(37));
    row->SetName(query->GetText(38));
    row->SetNumRandomChoices(query->GetInt(39));
    row->SetObsoleteCivic(query->ColumnType(40) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(40));
    row->SetObsoleteTech(query->ColumnType(41) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(41));
    row->SetParkCharges(query->GetInt(42));
    row->SetPopulationCost(query->ColumnType(43) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(43)));
    row->SetPrereqCivic(query->ColumnType(44) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(44));
    row->SetPrereqDistrict(query->ColumnType(45) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(45));
    row->SetPrereqPopulation(query->ColumnType(46) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(46)));
    row->SetPrereqTech(query->ColumnType(47) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(47));
    row->SetPromotionClass(query->ColumnType(48) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(48));
    row->SetPseudoYieldType(query->ColumnType(49) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(49));
    row->SetPurchaseYield(query->ColumnType(50) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(50));
    row->SetRange(query->GetInt(51));
    row->SetRangedCombat(query->GetInt(52));
    row->SetReligionEvictPercent(query->GetInt(53));
    row->SetReligiousHealCharges(query->GetInt(54));
    row->SetReligiousStrength(query->GetInt(55));
    row->SetIsRequiresInquisition(query->GetBool(56));
    row->SetSpreadCharges(query->GetInt(57));
    row->SetIsSpy(query->GetBool(58));
    row->SetIsStackable(query->GetBool(59));
    row->SetStrategicResource(query->ColumnType(60) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(60));
    row->SetIsTeamVisibility(query->GetBool(61));
    row->SetIsTrackReligion(query->GetBool(62));
    row->SetTraitType(query->ColumnType(63) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(63));
    row->SetUnitType(query->GetText(64));
    row->SetIsUseMaxMeleeTrainedStrength(query->GetBool(65));
    row->SetIsWMDCapable(query->GetBool(66));
    row->SetIsZoneOfControl(query->GetBool(67));
    return row.release();
}

} // namespace GameCore::Definition
