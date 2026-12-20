#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqPrereqProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_YieldConversionCollectionBuilder.hpp"
#include "GameCore/Definition/Project_YieldConversionProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_YieldConversionYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProposalBlocker.hpp"
#include "GameCore/Definition/ProposalBlockerCollectionBuilder.hpp"
#include "GameCore/Definition/ProposalType.hpp"
#include "GameCore/Definition/ProposalTypeCollectionBuilder.hpp"
#include "GameCore/Definition/PseudoYieldCollectionBuilder.hpp"
#include "GameCore/Definition/QuestCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaAgendaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaCivicTag.hpp"
#include "GameCore/Definition/RandomAgendaCivicTagCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaEraTag.hpp"
#include "GameCore/Definition/RandomAgendaEraTagCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivicAgendaTagCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivicCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivicCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaForCivicVisibilityReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEraAgendaTagCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEraCollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEraEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaInEraVisibilityReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgendaLeaderCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgenda_XP2AgendaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomAgenda_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEventDamageCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventFrequencyCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventNaturalWonderReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventPillagedImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventTerrainCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEventYieldCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEvent_DamageCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_DamageRandomEventReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomEvent_DamagedUnitCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_FeatureCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_FrequencyCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacementCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_NotificationCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_PillagedBuildingCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_PillagedDistrictCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovementCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_TerrainCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_YieldCollectionBuilder.hpp"
#include "GameCore/Definition/RealismSettingCollectionBuilder.hpp"
#include "GameCore/Definition/ReligionCollectionBuilder.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/ResolutionAiChangeCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ResolutionCollectionBuilder.hpp"
#include "GameCore/Definition/ResolutionEffectCollectionBuilder.hpp"
#include "GameCore/Definition/ResolutionEffectsPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceCollectionBuilder.hpp"
#include "GameCore/Definition/ResourceCorporation.hpp"
#include "GameCore/Definition/ResourceCorporationCollectionBuilder.hpp"
#include "GameCore/Definition/ResourceHarvestsPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceImprovementAdjacentResourceCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceIndustryCollectionBuilder.hpp"
#include "GameCore/Definition/ResourcePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ResourcePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ResourceResourceProjectCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceStartBiasResourceCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceStrategicUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceTradeRouteYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/ResourceYieldChangeCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Resource_ConditionCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_ConditionResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_ConsumptionCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_ConsumptionResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_ConsumptionTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_Distribution.hpp"
#include "GameCore/Definition/Resource_DistributionCollectionBuilder.hpp"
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
#include "GameCore/Definition/Resource_ValidFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RouteCollectionBuilder.hpp"
#include "GameCore/Definition/RoutePrereqEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RouteValidBuildUnitsPropertyBuilder.hpp"
#include "GameCore/Definition/Route_ResourceCostCollectionBuilder.hpp"
#include "GameCore/Definition/Route_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_ResourceCostRouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_ValidBuildUnitCollectionBuilder.hpp"
#include "GameCore/Definition/Route_ValidBuildUnitRouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_ValidBuildUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Route_XP2PrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_XP2RouteReferencePropertyBuilder.hpp"
#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Definition/SavingTypeCollectionBuilder.hpp"
#include "GameCore/Definition/ScenarioSpecificCommand.hpp"
#include "GameCore/Definition/ScenarioSpecificCommandCollectionBuilder.hpp"
#include "GameCore/Definition/ScoringCategoryCollectionBuilder.hpp"
#include "GameCore/Definition/ScoringCategoryScoringLineItemCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ScoringLineItemCategoryReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ScoringLineItemCollectionBuilder.hpp"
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
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AgendaTag.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Functions.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definition/RandomAgenda.hpp"
#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "GameCore/Definition/RandomAgendaInEra.hpp"
#include "GameCore/Definition/RandomAgenda_XP2.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_Damage.hpp"
#include "GameCore/Definition/RandomEvent_DamagedUnit.hpp"
#include "GameCore/Definition/RandomEvent_Feature.hpp"
#include "GameCore/Definition/RandomEvent_Frequency.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacement.hpp"
#include "GameCore/Definition/RandomEvent_Notification.hpp"
#include "GameCore/Definition/RandomEvent_PillagedBuilding.hpp"
#include "GameCore/Definition/RandomEvent_PillagedDistrict.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"
#include "GameCore/Definition/RandomEvent_Terrain.hpp"
#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "GameCore/Definition/Resource_Condition.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/Route_ValidBuildUnit.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"
#include "GameCore/Definition/Season.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Game/TeamVictory.hpp"

namespace GameCore::Definition {

void Repository::BuildProjectsToStartBias(DefinitionCollectionBuilder& builder) {
    builder.BuildCollection<Project_YieldConversionCollectionBuilder>(m_Project_YieldConversionDefinitions);
    builder.BuildCollection<ProjectPrereqCollectionBuilder>(m_ProjectPrereqDefinitions);
    builder.BuildCollection<ProposalBlockerCollectionBuilder>(m_ProposalBlockerDefinitions);
    builder.BuildCollection<ProposalTypeCollectionBuilder>(m_ProposalTypeDefinitions);
    builder.BuildCollection<PseudoYieldCollectionBuilder>(m_PseudoYieldDefinitions);
    builder.BuildCollection<QuestCollectionBuilder>(m_QuestDefinitions);
    builder.BuildCollection<RandomAgendaCollectionBuilder>(m_RandomAgendaDefinitions);
    builder.BuildCollection<RandomAgenda_XP2CollectionBuilder>(m_RandomAgenda_XP2Definitions);
    builder.BuildCollection<RandomAgendaCivicTagCollectionBuilder>(m_RandomAgendaCivicTagDefinitions);
    builder.BuildCollection<RandomAgendaEraTagCollectionBuilder>(m_RandomAgendaEraTagDefinitions);
    builder.BuildCollection<RandomAgendaForCivicCollectionBuilder>(m_RandomAgendaForCivicDefinitions);
    builder.BuildCollection<RandomAgendaInEraCollectionBuilder>(m_RandomAgendaInEraDefinitions);
    builder.BuildCollection<RandomEventCollectionBuilder>(m_RandomEventDefinitions);
    builder.BuildCollection<RandomEvent_DamageCollectionBuilder>(m_RandomEvent_DamageDefinitions);
    builder.BuildCollection<RandomEvent_DamagedUnitCollectionBuilder>(m_RandomEvent_DamagedUnitDefinitions);
    builder.BuildCollection<RandomEvent_FeatureCollectionBuilder>(m_RandomEvent_FeatureDefinitions);
    builder.BuildCollection<RandomEvent_FrequencyCollectionBuilder>(m_RandomEvent_FrequencyDefinitions);
    builder.BuildCollection<RandomEvent_ImprovementPlacementCollectionBuilder>(m_RandomEvent_ImprovementPlacementDefinitions);
    builder.BuildCollection<RandomEvent_NotificationCollectionBuilder>(m_RandomEvent_NotificationDefinitions);
    builder.BuildCollection<RandomEvent_PillagedBuildingCollectionBuilder>(m_RandomEvent_PillagedBuildingDefinitions);
    builder.BuildCollection<RandomEvent_PillagedDistrictCollectionBuilder>(m_RandomEvent_PillagedDistrictDefinitions);
    builder.BuildCollection<RandomEvent_PillagedImprovementCollectionBuilder>(m_RandomEvent_PillagedImprovementDefinitions);
    builder.BuildCollection<RandomEvent_TerrainCollectionBuilder>(m_RandomEvent_TerrainDefinitions);
    builder.BuildCollection<RandomEvent_YieldCollectionBuilder>(m_RandomEvent_YieldDefinitions);
    builder.BuildCollection<RealismSettingCollectionBuilder>(m_RealismSettingDefinitions);
    builder.BuildCollection<ReligionCollectionBuilder>(m_ReligionDefinitions);
    builder.BuildCollection<ResolutionCollectionBuilder>(m_ResolutionDefinitions);
    builder.BuildCollection<ResolutionEffectCollectionBuilder>(m_ResolutionEffectDefinitions);
    builder.BuildCollection<ResourceCollectionBuilder>(m_ResourceDefinitions);
    builder.BuildCollection<Resource_ConditionCollectionBuilder>(m_Resource_ConditionDefinitions);
    builder.BuildCollection<Resource_ConsumptionCollectionBuilder>(m_Resource_ConsumptionDefinitions);
    builder.BuildCollection<Resource_DistributionCollectionBuilder>(m_Resource_DistributionDefinitions);
    builder.BuildCollection<Resource_HarvestCollectionBuilder>(m_Resource_HarvestDefinitions);
    builder.BuildCollection<Resource_SeaLuxuryCollectionBuilder>(m_Resource_SeaLuxuryDefinitions);
    builder.BuildCollection<Resource_SeaStrategicCollectionBuilder>(m_Resource_SeaStrategicDefinitions);
    builder.BuildCollection<Resource_TradeRouteYieldCollectionBuilder>(m_Resource_TradeRouteYieldDefinitions);
    builder.BuildCollection<Resource_ValidFeatureCollectionBuilder>(m_Resource_ValidFeatureDefinitions);
    builder.BuildCollection<Resource_YieldChangeCollectionBuilder>(m_Resource_YieldChangeDefinitions);
    builder.BuildCollection<ResourceCorporationCollectionBuilder>(m_ResourceCorporationDefinitions);
    builder.BuildCollection<ResourceIndustryCollectionBuilder>(m_ResourceIndustryDefinitions);
    builder.BuildCollection<RouteCollectionBuilder>(m_RouteDefinitions);
    builder.BuildCollection<Route_ResourceCostCollectionBuilder>(m_Route_ResourceCostDefinitions);
    builder.BuildCollection<Route_ValidBuildUnitCollectionBuilder>(m_Route_ValidBuildUnitDefinitions);
    builder.BuildCollection<Route_XP2CollectionBuilder>(m_Route_XP2Definitions);
    builder.BuildCollection<SavingTypeCollectionBuilder>(m_SavingTypeDefinitions);
    builder.BuildCollection<ScenarioSpecificCommandCollectionBuilder>(m_ScenarioSpecificCommandDefinitions);
    builder.BuildCollection<ScoringCategoryCollectionBuilder>(m_ScoringCategoryDefinitions);
    builder.BuildCollection<ScoringLineItemCollectionBuilder>(m_ScoringLineItemDefinitions);
    builder.BuildCollection<SeasonCollectionBuilder>(m_SeasonDefinitions);
    builder.BuildCollection<SecretSocietyCollectionBuilder>(m_SecretSocietyDefinitions);
    builder.BuildCollection<SettlementPreferenceCollectionBuilder>(m_SettlementPreferenceDefinitions);
    builder.BuildCollection<StartBiasFeatureCollectionBuilder>(m_StartBiasFeatureDefinitions);
    builder.BuildCollection<StartBiasResourceCollectionBuilder>(m_StartBiasResourceDefinitions);
    builder.BuildCollection<StartBiasRiverCollectionBuilder>(m_StartBiasRiverDefinitions);
}

void Repository::ResolveProjectsToStartBias(DefinitionCollectionBuilder& builder) {
    builder.ResolveProperties<Project_YieldConversionCollectionBuilder>(m_Project_YieldConversionDefinitions);
    builder.ResolveProperties<ProjectPrereqCollectionBuilder>(m_ProjectPrereqDefinitions);
    builder.ResolveProperties<ProposalBlockerCollectionBuilder>(m_ProposalBlockerDefinitions);
    builder.ResolveProperties<ProposalTypeCollectionBuilder>(m_ProposalTypeDefinitions);
    builder.ResolveProperties<PseudoYieldCollectionBuilder>(m_PseudoYieldDefinitions);
    builder.ResolveProperties<QuestCollectionBuilder>(m_QuestDefinitions);
    builder.ResolveProperties<RandomAgendaCollectionBuilder>(m_RandomAgendaDefinitions);
    builder.ResolveProperties<RandomAgenda_XP2CollectionBuilder>(m_RandomAgenda_XP2Definitions);
    builder.ResolveProperties<RandomAgendaCivicTagCollectionBuilder>(m_RandomAgendaCivicTagDefinitions);
    builder.ResolveProperties<RandomAgendaEraTagCollectionBuilder>(m_RandomAgendaEraTagDefinitions);
    builder.ResolveProperties<RandomAgendaForCivicCollectionBuilder>(m_RandomAgendaForCivicDefinitions);
    builder.ResolveProperties<RandomAgendaInEraCollectionBuilder>(m_RandomAgendaInEraDefinitions);
    builder.ResolveProperties<RandomEventCollectionBuilder>(m_RandomEventDefinitions);
    builder.ResolveProperties<RandomEvent_DamageCollectionBuilder>(m_RandomEvent_DamageDefinitions);
    builder.ResolveProperties<RandomEvent_DamagedUnitCollectionBuilder>(m_RandomEvent_DamagedUnitDefinitions);
    builder.ResolveProperties<RandomEvent_FeatureCollectionBuilder>(m_RandomEvent_FeatureDefinitions);
    builder.ResolveProperties<RandomEvent_FrequencyCollectionBuilder>(m_RandomEvent_FrequencyDefinitions);
    builder.ResolveProperties<RandomEvent_ImprovementPlacementCollectionBuilder>(m_RandomEvent_ImprovementPlacementDefinitions);
    builder.ResolveProperties<RandomEvent_NotificationCollectionBuilder>(m_RandomEvent_NotificationDefinitions);
    builder.ResolveProperties<RandomEvent_PillagedBuildingCollectionBuilder>(m_RandomEvent_PillagedBuildingDefinitions);
    builder.ResolveProperties<RandomEvent_PillagedDistrictCollectionBuilder>(m_RandomEvent_PillagedDistrictDefinitions);
    builder.ResolveProperties<RandomEvent_PillagedImprovementCollectionBuilder>(m_RandomEvent_PillagedImprovementDefinitions);
    builder.ResolveProperties<RandomEvent_TerrainCollectionBuilder>(m_RandomEvent_TerrainDefinitions);
    builder.ResolveProperties<RandomEvent_YieldCollectionBuilder>(m_RandomEvent_YieldDefinitions);
    builder.ResolveProperties<RealismSettingCollectionBuilder>(m_RealismSettingDefinitions);
    builder.ResolveProperties<ReligionCollectionBuilder>(m_ReligionDefinitions);
    builder.ResolveProperties<ResolutionCollectionBuilder>(m_ResolutionDefinitions);
    builder.ResolveProperties<ResolutionEffectCollectionBuilder>(m_ResolutionEffectDefinitions);
    builder.ResolveProperties<ResourceCollectionBuilder>(m_ResourceDefinitions);
    builder.ResolveProperties<Resource_ConditionCollectionBuilder>(m_Resource_ConditionDefinitions);
    builder.ResolveProperties<Resource_ConsumptionCollectionBuilder>(m_Resource_ConsumptionDefinitions);
    builder.ResolveProperties<Resource_DistributionCollectionBuilder>(m_Resource_DistributionDefinitions);
    builder.ResolveProperties<Resource_HarvestCollectionBuilder>(m_Resource_HarvestDefinitions);
    builder.ResolveProperties<Resource_SeaLuxuryCollectionBuilder>(m_Resource_SeaLuxuryDefinitions);
    builder.ResolveProperties<Resource_SeaStrategicCollectionBuilder>(m_Resource_SeaStrategicDefinitions);
    builder.ResolveProperties<Resource_TradeRouteYieldCollectionBuilder>(m_Resource_TradeRouteYieldDefinitions);
    builder.ResolveProperties<Resource_ValidFeatureCollectionBuilder>(m_Resource_ValidFeatureDefinitions);
    builder.ResolveProperties<Resource_YieldChangeCollectionBuilder>(m_Resource_YieldChangeDefinitions);
    builder.ResolveProperties<ResourceCorporationCollectionBuilder>(m_ResourceCorporationDefinitions);
    builder.ResolveProperties<ResourceIndustryCollectionBuilder>(m_ResourceIndustryDefinitions);
    builder.ResolveProperties<RouteCollectionBuilder>(m_RouteDefinitions);
    builder.ResolveProperties<Route_ResourceCostCollectionBuilder>(m_Route_ResourceCostDefinitions);
    builder.ResolveProperties<Route_ValidBuildUnitCollectionBuilder>(m_Route_ValidBuildUnitDefinitions);
    builder.ResolveProperties<Route_XP2CollectionBuilder>(m_Route_XP2Definitions);
    builder.ResolveProperties<SavingTypeCollectionBuilder>(m_SavingTypeDefinitions);
    builder.ResolveProperties<ScenarioSpecificCommandCollectionBuilder>(m_ScenarioSpecificCommandDefinitions);
    builder.ResolveProperties<ScoringCategoryCollectionBuilder>(m_ScoringCategoryDefinitions);
    builder.ResolveProperties<ScoringLineItemCollectionBuilder>(m_ScoringLineItemDefinitions);
    builder.ResolveProperties<SeasonCollectionBuilder>(m_SeasonDefinitions);
    builder.ResolveProperties<SecretSocietyCollectionBuilder>(m_SecretSocietyDefinitions);
    builder.ResolveProperties<SettlementPreferenceCollectionBuilder>(m_SettlementPreferenceDefinitions);
    builder.ResolveProperties<StartBiasFeatureCollectionBuilder>(m_StartBiasFeatureDefinitions);
    builder.ResolveProperties<StartBiasResourceCollectionBuilder>(m_StartBiasResourceDefinitions);
    builder.ResolveProperties<StartBiasRiverCollectionBuilder>(m_StartBiasRiverDefinitions);
}

// Linux XP2 RVA 0x2207520
void ResolveReferences_Project_YieldConversionProjectReference(Database::IDatabaseConnection1* db,
        Project_YieldConversionCollection& rows, const ProjectCollection& targets) {
    Project_YieldConversionProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2207530
void ResolveReferences_Project_YieldConversionYieldReference(Database::IDatabaseConnection1* db,
        Project_YieldConversionCollection& rows, const YieldCollection& targets) {
    Project_YieldConversionYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206820
void ResolveReferences_ProjectPrereqPrereqProjectReference(Database::IDatabaseConnection1* db,
        ProjectPrereqCollection& rows, const ProjectCollection& targets) {
    ProjectPrereqPrereqProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206830
void ResolveReferences_ProjectPrereqProjectReference(Database::IDatabaseConnection1* db,
        ProjectPrereqCollection& rows, const ProjectCollection& targets) {
    ProjectPrereqProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2207e90
void ResolveReferences_RandomAgendaAgendaReference(Database::IDatabaseConnection1* db,
        RandomAgendaCollection& rows, const AgendaCollection& targets) {
    RandomAgendaAgendaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2207ea0
void ResolveReferences_RandomAgendaLeaderCollection(Database::IDatabaseConnection1* db,
        RandomAgendaCollection& rows, const LeaderCollection& targets) {
    RandomAgendaLeaderCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208500
void ResolveReferences_RandomAgenda_XP2AgendaReference(Database::IDatabaseConnection1* db,
        RandomAgenda_XP2Collection& rows, const AgendaCollection& targets) {
    RandomAgenda_XP2AgendaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208510
void ResolveReferences_RandomAgenda_XP2RandomAgendaCollection(Database::IDatabaseConnection1* db,
        RandomAgenda_XP2Collection& rows, const RandomAgendaCollection& targets) {
    RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208200
void ResolveReferences_RandomAgendaForCivicAgendaTagCollection(Database::IDatabaseConnection1* db,
        RandomAgendaForCivicCollection& rows, const AgendaTagCollection& targets) {
    RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208210
void ResolveReferences_RandomAgendaForCivicCivicReference(Database::IDatabaseConnection1* db,
        RandomAgendaForCivicCollection& rows, const CivicCollection& targets) {
    RandomAgendaForCivicCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208220
void ResolveReferences_RandomAgendaForCivicVisibilityReference(Database::IDatabaseConnection1* db,
        RandomAgendaForCivicCollection& rows, const VisibilityCollection& targets) {
    RandomAgendaForCivicVisibilityReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208380
void ResolveReferences_RandomAgendaInEraAgendaTagCollection(Database::IDatabaseConnection1* db,
        RandomAgendaInEraCollection& rows, const AgendaTagCollection& targets) {
    RandomAgendaInEraAgendaTagCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208390
void ResolveReferences_RandomAgendaInEraEraReference(Database::IDatabaseConnection1* db,
        RandomAgendaInEraCollection& rows, const EraCollection& targets) {
    RandomAgendaInEraEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22083a0
void ResolveReferences_RandomAgendaInEraVisibilityReference(Database::IDatabaseConnection1* db,
        RandomAgendaInEraCollection& rows, const VisibilityCollection& targets) {
    RandomAgendaInEraVisibilityReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c40
void ResolveReferences_RandomEventDamageCollection(Database::IDatabaseConnection1* db,
        RandomEventCollection& rows, const RandomEvent_DamageCollection& targets) {
    RandomEventDamageCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c50
void ResolveReferences_RandomEventFrequencyCollection(Database::IDatabaseConnection1* db,
        RandomEventCollection& rows, const RandomEvent_FrequencyCollection& targets) {
    RandomEventFrequencyCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c60
void ResolveReferences_RandomEventNaturalWonderReference(Database::IDatabaseConnection1* db,
        RandomEventCollection& rows, const FeatureCollection& targets) {
    RandomEventNaturalWonderReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c70
void ResolveReferences_RandomEventPillagedImprovementCollection(Database::IDatabaseConnection1* db,
        RandomEventCollection& rows, const RandomEvent_PillagedImprovementCollection& targets) {
    RandomEventPillagedImprovementCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c80
void ResolveReferences_RandomEventTerrainCollection(Database::IDatabaseConnection1* db,
        RandomEventCollection& rows, const RandomEvent_TerrainCollection& targets) {
    RandomEventTerrainCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c90
void ResolveReferences_RandomEventYieldCollection(Database::IDatabaseConnection1* db,
        RandomEventCollection& rows, const RandomEvent_YieldCollection& targets) {
    RandomEventYieldCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208fa0
void ResolveReferences_RandomEvent_DamageRandomEventReference(Database::IDatabaseConnection1* db,
        RandomEvent_DamageCollection& rows, const RandomEventCollection& targets) {
    RandomEvent_DamageRandomEventReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22118d0
void ResolveReferences_ResolutionAiChangeCollectionReference(Database::IDatabaseConnection1* db,
        ResolutionCollection& rows, const CongressAiChangeCollection& targets) {
    ResolutionAiChangeCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22118e0
void ResolveReferences_ResolutionEffects(Database::IDatabaseConnection1* db,
        ResolutionCollection& rows, const ResolutionEffectCollection& targets) {
    ResolutionEffectsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22118f0
void ResolveReferences_ResourceHarvests(Database::IDatabaseConnection1* db,
        ResourceCollection& rows, const Resource_HarvestCollection& targets) {
    ResourceHarvestsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211900
void ResolveReferences_ResourceImprovementAdjacentResourceCollection(Database::IDatabaseConnection1* db,
        ResourceCollection& rows, const Improvement_ValidAdjacentResourceCollection& targets) {
    ResourceImprovementAdjacentResourceCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211910
void ResolveReferences_ResourceImprovementCollection(Database::IDatabaseConnection1* db,
        ResourceCollection& rows, const Improvement_ValidResourceCollection& targets) {
    ResourceImprovementCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211920
void ResolveReferences_ResourcePrereqCivicReference(Database::IDatabaseConnection1* db,
        ResourceCollection& rows, const CivicCollection& targets) {
    ResourcePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211930
void ResolveReferences_ResourcePrereqTechReference(Database::IDatabaseConnection1* db,
        ResourceCollection& rows, const TechnologyCollection& targets) {
    ResourcePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211940
void ResolveReferences_ResourceResourceProjectCollection(Database::IDatabaseConnection1* db,
        ResourceCollection& rows, const ProjectCollection& targets) {
    ResourceResourceProjectCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211950
void ResolveReferences_ResourceStartBiasResourceCollection(Database::IDatabaseConnection1* db,
        ResourceCollection& rows, const StartBiasResourceCollection& targets) {
    ResourceStartBiasResourceCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211960
void ResolveReferences_ResourceStrategicUnitCollection(Database::IDatabaseConnection1* db,
        ResourceCollection& rows, const UnitCollection& targets) {
    ResourceStrategicUnitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211970
void ResolveReferences_ResourceTradeRouteYieldChanges(Database::IDatabaseConnection1* db,
        ResourceCollection& rows, const Resource_TradeRouteYieldCollection& targets) {
    ResourceTradeRouteYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211980
void ResolveReferences_ResourceValidTerrains(Database::IDatabaseConnection1* db,
        ResourceCollection& rows, const TerrainCollection& targets) {
    ResourceValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211990
void ResolveReferences_ResourceYieldChangeCollection(Database::IDatabaseConnection1* db,
        ResourceCollection& rows, const Resource_YieldChangeCollection& targets) {
    ResourceYieldChangeCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119a0
void ResolveReferences_Resource_ConditionResourceReference(Database::IDatabaseConnection1* db,
        Resource_ConditionCollection& rows, const ResourceCollection& targets) {
    Resource_ConditionResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119b0
void ResolveReferences_Resource_ConsumptionResourceReference(Database::IDatabaseConnection1* db,
        Resource_ConsumptionCollection& rows, const ResourceCollection& targets) {
    Resource_ConsumptionResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119c0
void ResolveReferences_Resource_ConsumptionTechnologyReference(Database::IDatabaseConnection1* db,
        Resource_ConsumptionCollection& rows, const TechnologyCollection& targets) {
    Resource_ConsumptionTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119d0
void ResolveReferences_Resource_HarvestPrereqTechReference(Database::IDatabaseConnection1* db,
        Resource_HarvestCollection& rows, const TechnologyCollection& targets) {
    Resource_HarvestPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119e0
void ResolveReferences_Resource_HarvestYieldReference(Database::IDatabaseConnection1* db,
        Resource_HarvestCollection& rows, const YieldCollection& targets) {
    Resource_HarvestYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22119f0
void ResolveReferences_Resource_TradeRouteYieldYieldReference(Database::IDatabaseConnection1* db,
        Resource_TradeRouteYieldCollection& rows, const YieldCollection& targets) {
    Resource_TradeRouteYieldYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a00
void ResolveReferences_Resource_YieldChangeYieldReference(Database::IDatabaseConnection1* db,
        Resource_YieldChangeCollection& rows, const YieldCollection& targets) {
    Resource_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a10
void ResolveReferences_RoutePrereqEraReference(Database::IDatabaseConnection1* db,
        RouteCollection& rows, const EraCollection& targets) {
    RoutePrereqEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a20
void ResolveReferences_RouteValidBuildUnits(Database::IDatabaseConnection1* db,
        RouteCollection& rows, const Route_ValidBuildUnitCollection& targets) {
    RouteValidBuildUnitsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a30
void ResolveReferences_Route_ResourceCostResourceReference(Database::IDatabaseConnection1* db,
        Route_ResourceCostCollection& rows, const ResourceCollection& targets) {
    Route_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a40
void ResolveReferences_Route_ResourceCostRouteReference(Database::IDatabaseConnection1* db,
        Route_ResourceCostCollection& rows, const RouteCollection& targets) {
    Route_ResourceCostRouteReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a50
void ResolveReferences_Route_ValidBuildUnitRouteReference(Database::IDatabaseConnection1* db,
        Route_ValidBuildUnitCollection& rows, const RouteCollection& targets) {
    Route_ValidBuildUnitRouteReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a60
void ResolveReferences_Route_ValidBuildUnitUnitReference(Database::IDatabaseConnection1* db,
        Route_ValidBuildUnitCollection& rows, const UnitCollection& targets) {
    Route_ValidBuildUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a70
void ResolveReferences_Route_XP2PrereqTechReference(Database::IDatabaseConnection1* db,
        Route_XP2Collection& rows, const TechnologyCollection& targets) {
    Route_XP2PrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a80
void ResolveReferences_Route_XP2RouteReference(Database::IDatabaseConnection1* db,
        Route_XP2Collection& rows, const RouteCollection& targets) {
    Route_XP2RouteReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211a90
void ResolveReferences_ScoringCategoryScoringLineItemCollection(Database::IDatabaseConnection1* db,
        ScoringCategoryCollection& rows, const ScoringLineItemCollection& targets) {
    ScoringCategoryScoringLineItemCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211aa0
void ResolveReferences_ScoringLineItemCategoryReference(Database::IDatabaseConnection1* db,
        ScoringLineItemCollection& rows, const ScoringCategoryCollection& targets) {
    ScoringLineItemCategoryReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ab0
void ResolveReferences_SecretSocietyGovernorReference(Database::IDatabaseConnection1* db,
        SecretSocietyCollection& rows, const GovernorCollection& targets) {
    SecretSocietyGovernorReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ac0
void ResolveReferences_StartBiasFeatureCivilizationReference(Database::IDatabaseConnection1* db,
        StartBiasFeatureCollection& rows, const CivilizationCollection& targets) {
    StartBiasFeatureCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ad0
void ResolveReferences_StartBiasFeatureFeatureReference(Database::IDatabaseConnection1* db,
        StartBiasFeatureCollection& rows, const FeatureCollection& targets) {
    StartBiasFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ae0
void ResolveReferences_StartBiasResourceCivilizationReference(Database::IDatabaseConnection1* db,
        StartBiasResourceCollection& rows, const CivilizationCollection& targets) {
    StartBiasResourceCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211af0
void ResolveReferences_StartBiasResourceResourceReference(Database::IDatabaseConnection1* db,
        StartBiasResourceCollection& rows, const ResourceCollection& targets) {
    StartBiasResourceResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211b00
void ResolveReferences_StartBiasRiverCivilizationReference(Database::IDatabaseConnection1* db,
        StartBiasRiverCollection& rows, const CivilizationCollection& targets) {
    StartBiasRiverCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
