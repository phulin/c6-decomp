#include "Simulation/Modifiers/AmountEffects.hpp"
#include "Simulation/Modifiers/EffectFactory.hpp"

#include "GameCore/City/Combat.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameEffects/Effects/Growth.hpp"
#include "GameEffects/Effects/Production.hpp"
#include "GameEffects/Effects/Resources.hpp"

namespace Simulation::Modifiers {

void RegisterAmountEffects(ModifierRegistry& registry, GameEffects::Instance& game) {
    if (registry.rows.empty()) return;
    // Preserve the relative startup order in _GLOBAL__sub_I__GameEffects_XP2_All.cpp.
    RegisterEffect<GameEffects::Effects::AdjustCityHitPoints>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustAllDistrictProductionModifier>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustBuildingHousing>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityAmenitiesFromReligion>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityGrowth>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityHousingFromGreatPeople>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityHousingFromGreatWorks>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityInnerDefense>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityOuterDefense>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityRangedStrike>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustImprovementHousing>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPolicyAmenity>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPolicyHousing>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustRiverWonderProduction>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustWaterHousing>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustWonderProduction>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustAllUnitProductionModifier>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityAirDefenseBonus>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityCombatBonus>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityHousingPerDistrict>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityResourceHarvestBonus>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustImprovementAmenity>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustTraitAmenity>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityEntertainment>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityExtraAccumulate>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityFriendlyCombatBonus>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustGrievanceDecay>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustGrievanceGeneration>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustNaturalWonderAmenity>(registry, game);
    RegisterEffect<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>(registry, game);
    RegisterEffect<GameEffects::Effects::PlayerAdjustFavorFromDelegations>(registry, game);
    RegisterEffect<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>(registry, game);
}

} // namespace Simulation::Modifiers
