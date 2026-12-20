#include "GameCore/Definition/Functions.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AgendaTag.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.inl"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/ProjectPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqPrereqProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/Project_YieldConversionCollectionBuilder.hpp"
#include "GameCore/Definition/Project_YieldConversionProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_YieldConversionYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProposalBlocker.hpp"
#include "GameCore/Definition/ProposalBlockerCollectionBuilder.hpp"
#include "GameCore/Definition/ProposalType.hpp"
#include "GameCore/Definition/ProposalTypeCollectionBuilder.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/PseudoYieldCollectionBuilder.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definition/QuestCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgenda.hpp"
#include "GameCore/Definition/RandomAgendaAgendaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaCivicTag.hpp"
#include "GameCore/Definition/RandomAgendaCivicTagCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaEraTag.hpp"
#include "GameCore/Definition/RandomAgendaEraTagCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "GameCore/Definition/RandomAgendaForCivicAgendaTagCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivicCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivicCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivicVisibilityReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEra.hpp"
#include "GameCore/Definition/RandomAgendaInEraAgendaTagCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEraCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEraEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEraVisibilityReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaLeaderCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgenda_XP2.hpp"
#include "GameCore/Definition/RandomAgenda_XP2AgendaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgenda_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEventCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEventDamageCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventFrequencyCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventNaturalWonderReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventPillagedImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventTerrainCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventYieldCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Damage.hpp"
#include "GameCore/Definition/RandomEvent_DamageCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_DamageRandomEventReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomEvent_DamagedUnit.hpp"
#include "GameCore/Definition/RandomEvent_DamagedUnitCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Feature.hpp"
#include "GameCore/Definition/RandomEvent_FeatureCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Frequency.hpp"
#include "GameCore/Definition/RandomEvent_FrequencyCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacement.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacementCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Notification.hpp"
#include "GameCore/Definition/RandomEvent_NotificationCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_PillagedBuilding.hpp"
#include "GameCore/Definition/RandomEvent_PillagedBuildingCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_PillagedDistrict.hpp"
#include "GameCore/Definition/RandomEvent_PillagedDistrictCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovementCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Terrain.hpp"
#include "GameCore/Definition/RandomEvent_TerrainCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "GameCore/Definition/RandomEvent_YieldCollectionBuilder.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Definition/RealismSettingCollectionBuilder.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/ReligionCollectionBuilder.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/ResolutionAiChangeCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ResolutionCollectionBuilder.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "GameCore/Definition/ResolutionEffectCollectionBuilder.hpp"
#include "GameCore/Definition/ResolutionEffectsPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/ResourceCollectionBuilder.hpp"
#include "GameCore/Definition/ResourceCorporation.hpp"
#include "GameCore/Definition/ResourceCorporationCollectionBuilder.hpp"
#include "GameCore/Definition/ResourceHarvestsPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceImprovementAdjacentResourceCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "GameCore/Definition/ResourceIndustryCollectionBuilder.hpp"
#include "GameCore/Definition/ResourcePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ResourcePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ResourceResourceProjectCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceStartBiasResourceCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceStrategicUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceTradeRouteYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceYieldChangeCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Resource_Condition.hpp"
#include "GameCore/Definition/Resource_ConditionCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_ConditionResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/Definition/Resource_ConsumptionCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_ConsumptionResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_ConsumptionTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_Distribution.hpp"
#include "GameCore/Definition/Resource_DistributionCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Resource_HarvestCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_HarvestPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_HarvestYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_SeaLuxury.hpp"
#include "GameCore/Definition/Resource_SeaLuxuryCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_SeaStrategic.hpp"
#include "GameCore/Definition/Resource_SeaStrategicCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_TradeRouteYield.hpp"
#include "GameCore/Definition/Resource_TradeRouteYieldCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_TradeRouteYieldYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "GameCore/Definition/Resource_ValidFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/Resource_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/RouteCollectionBuilder.hpp"
#include "GameCore/Definition/RoutePrereqEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RouteValidBuildUnitsPropertyBuilder.hpp"
#include "GameCore/Definition/Route_ResourceCost.hpp"
#include "GameCore/Definition/Route_ResourceCostCollectionBuilder.hpp"
#include "GameCore/Definition/Route_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_ResourceCostRouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"
#include "GameCore/Definition/Route_ValidBuildUnitCollectionBuilder.hpp"
#include "GameCore/Definition/Route_ValidBuildUnitRouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_ValidBuildUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_XP2.hpp"
#include "GameCore/Definition/Route_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Route_XP2PrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_XP2RouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Definition/SavingTypeCollectionBuilder.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.inl"
#include "GameCore/Definition/ScenarioSpecificCommand.hpp"
#include "GameCore/Definition/ScenarioSpecificCommandCollectionBuilder.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"
#include "GameCore/Definition/ScoringCategoryCollectionBuilder.hpp"
#include "GameCore/Definition/ScoringCategoryScoringLineItemCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ScoringLineItem.hpp"
#include "GameCore/Definition/ScoringLineItemCategoryReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ScoringLineItemCollectionBuilder.hpp"
#include "GameCore/Definition/Season.hpp"
#include "GameCore/Definition/SeasonCollectionBuilder.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/SecretSocietyCollectionBuilder.hpp"
#include "GameCore/Definition/SecretSocietyGovernorReferencePropertyBuilder.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Definition/SettlementPreferenceCollectionBuilder.hpp"
#include "GameCore/Definition/StartBiasFeature.hpp"
#include "GameCore/Definition/StartBiasFeatureCivilizationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/StartBiasFeatureFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasResource.hpp"
#include "GameCore/Definition/StartBiasResourceCivilizationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasResourceCollectionBuilder.hpp"
#include "GameCore/Definition/StartBiasResourceResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasRiver.hpp"
#include "GameCore/Definition/StartBiasRiverCivilizationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/StartBiasRiverCollectionBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206820
void ResolveReferences_ProjectPrereqPrereqProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectPrereqCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    ProjectPrereqPrereqProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206830
void ResolveReferences_ProjectPrereqProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectPrereqCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    ProjectPrereqProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2207520
void ResolveReferences_Project_YieldConversionProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_YieldConversionCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_YieldConversionProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2207530
void ResolveReferences_Project_YieldConversionYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_YieldConversionCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Project_YieldConversionYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2207e90
void ResolveReferences_RandomAgendaAgendaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    RandomAgendaAgendaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2207ea0
void ResolveReferences_RandomAgendaLeaderCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaCollection & rows, const GameCore::Definition::LeaderCollection & targets) {
    RandomAgendaLeaderCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208200
void ResolveReferences_RandomAgendaForCivicAgendaTagCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaForCivicCollection & rows, const GameCore::Definition::AgendaTagCollection & targets) {
    RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208210
void ResolveReferences_RandomAgendaForCivicCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaForCivicCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    RandomAgendaForCivicCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208220
void ResolveReferences_RandomAgendaForCivicVisibilityReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaForCivicCollection & rows, const GameCore::Definition::VisibilityCollection & targets) {
    RandomAgendaForCivicVisibilityReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208380
void ResolveReferences_RandomAgendaInEraAgendaTagCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaInEraCollection & rows, const GameCore::Definition::AgendaTagCollection & targets) {
    RandomAgendaInEraAgendaTagCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208390
void ResolveReferences_RandomAgendaInEraEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaInEraCollection & rows, const GameCore::Definition::EraCollection & targets) {
    RandomAgendaInEraEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22083a0
void ResolveReferences_RandomAgendaInEraVisibilityReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaInEraCollection & rows, const GameCore::Definition::VisibilityCollection & targets) {
    RandomAgendaInEraVisibilityReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208500
void ResolveReferences_RandomAgenda_XP2AgendaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgenda_XP2Collection & rows, const GameCore::Definition::AgendaCollection & targets) {
    RandomAgenda_XP2AgendaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208510
void ResolveReferences_RandomAgenda_XP2RandomAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgenda_XP2Collection & rows, const GameCore::Definition::RandomAgendaCollection & targets) {
    RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c40
void ResolveReferences_RandomEventDamageCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_DamageCollection & targets) {
    RandomEventDamageCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c50
void ResolveReferences_RandomEventFrequencyCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_FrequencyCollection & targets) {
    RandomEventFrequencyCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c60
void ResolveReferences_RandomEventNaturalWonderReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    RandomEventNaturalWonderReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c70
void ResolveReferences_RandomEventPillagedImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_PillagedImprovementCollection & targets) {
    RandomEventPillagedImprovementCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c80
void ResolveReferences_RandomEventTerrainCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_TerrainCollection & targets) {
    RandomEventTerrainCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c90
void ResolveReferences_RandomEventYieldCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_YieldCollection & targets) {
    RandomEventYieldCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208fa0
void ResolveReferences_RandomEvent_DamageRandomEventReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEvent_DamageCollection & rows, const GameCore::Definition::RandomEventCollection & targets) {
    RandomEvent_DamageRandomEventReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22118d0
void ResolveReferences_ResolutionAiChangeCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResolutionCollection & rows, const GameCore::Definition::CongressAiChangeCollection & targets) {
    ResolutionAiChangeCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22118e0
void ResolveReferences_ResolutionEffects(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResolutionCollection & rows, const GameCore::Definition::ResolutionEffectCollection & targets) {
    ResolutionEffectsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22118f0
void ResolveReferences_ResourceHarvests(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Resource_HarvestCollection & targets) {
    ResourceHarvestsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211900
void ResolveReferences_ResourceImprovementAdjacentResourceCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Improvement_ValidAdjacentResourceCollection & targets) {
    ResourceImprovementAdjacentResourceCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211910
void ResolveReferences_ResourceImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Improvement_ValidResourceCollection & targets) {
    ResourceImprovementCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211920
void ResolveReferences_ResourcePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    ResourcePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211930
void ResolveReferences_ResourcePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    ResourcePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211940
void ResolveReferences_ResourceResourceProjectCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    ResourceResourceProjectCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211950
void ResolveReferences_ResourceStartBiasResourceCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::StartBiasResourceCollection & targets) {
    ResourceStartBiasResourceCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211960
void ResolveReferences_ResourceStrategicUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    ResourceStrategicUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211970
void ResolveReferences_ResourceTradeRouteYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Resource_TradeRouteYieldCollection & targets) {
    ResourceTradeRouteYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211980
void ResolveReferences_ResourceValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    ResourceValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211990
void ResolveReferences_ResourceYieldChangeCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & rows, const GameCore::Definition::Resource_YieldChangeCollection & targets) {
    ResourceYieldChangeCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119a0
void ResolveReferences_Resource_ConditionResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_ConditionCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Resource_ConditionResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119b0
void ResolveReferences_Resource_ConsumptionResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_ConsumptionCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Resource_ConsumptionResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119c0
void ResolveReferences_Resource_ConsumptionTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_ConsumptionCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Resource_ConsumptionTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119d0
void ResolveReferences_Resource_HarvestPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_HarvestCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Resource_HarvestPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119e0
void ResolveReferences_Resource_HarvestYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_HarvestCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Resource_HarvestYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119f0
void ResolveReferences_Resource_TradeRouteYieldYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_TradeRouteYieldCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Resource_TradeRouteYieldYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a00
void ResolveReferences_Resource_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Resource_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a10
void ResolveReferences_RoutePrereqEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RouteCollection & rows, const GameCore::Definition::EraCollection & targets) {
    RoutePrereqEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a20
void ResolveReferences_RouteValidBuildUnits(::Database::IDatabaseConnection1 * db, GameCore::Definition::RouteCollection & rows, const GameCore::Definition::Route_ValidBuildUnitCollection & targets) {
    RouteValidBuildUnitsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a30
void ResolveReferences_Route_ResourceCostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ResourceCostCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Route_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a40
void ResolveReferences_Route_ResourceCostRouteReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ResourceCostCollection & rows, const GameCore::Definition::RouteCollection & targets) {
    Route_ResourceCostRouteReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a50
void ResolveReferences_Route_ValidBuildUnitRouteReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ValidBuildUnitCollection & rows, const GameCore::Definition::RouteCollection & targets) {
    Route_ValidBuildUnitRouteReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a60
void ResolveReferences_Route_ValidBuildUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_ValidBuildUnitCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    Route_ValidBuildUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a70
void ResolveReferences_Route_XP2PrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_XP2Collection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Route_XP2PrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a80
void ResolveReferences_Route_XP2RouteReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_XP2Collection & rows, const GameCore::Definition::RouteCollection & targets) {
    Route_XP2RouteReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a90
void ResolveReferences_ScoringCategoryScoringLineItemCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ScoringCategoryCollection & rows, const GameCore::Definition::ScoringLineItemCollection & targets) {
    ScoringCategoryScoringLineItemCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211aa0
void ResolveReferences_ScoringLineItemCategoryReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ScoringLineItemCollection & rows, const GameCore::Definition::ScoringCategoryCollection & targets) {
    ScoringLineItemCategoryReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ab0
void ResolveReferences_SecretSocietyGovernorReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::SecretSocietyCollection & rows, const GameCore::Definition::GovernorCollection & targets) {
    SecretSocietyGovernorReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ac0
void ResolveReferences_StartBiasFeatureCivilizationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasFeatureCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    StartBiasFeatureCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ad0
void ResolveReferences_StartBiasFeatureFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasFeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    StartBiasFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ae0
void ResolveReferences_StartBiasResourceCivilizationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasResourceCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    StartBiasResourceCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211af0
void ResolveReferences_StartBiasResourceResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasResourceCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    StartBiasResourceResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211b00
void ResolveReferences_StartBiasRiverCivilizationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasRiverCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    StartBiasRiverCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
