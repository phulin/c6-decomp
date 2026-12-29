#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
namespace GameCore::Definition {
inline const char * UnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Units";
}
}
namespace GameCore::Definition {
inline const char * UnitCollectionBuilder::GetBuilderSql() {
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
}
