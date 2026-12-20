#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeatureFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeaturePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidResourceCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidResourceImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidResourceResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldChangeImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritoryCollectionBuilder.hpp"
#include "GameCore/Definition/Kind.hpp"
#include "GameCore/Definition/KindCollectionBuilder.hpp"
#include "GameCore/Definition/LeaderCivilizationCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/LeaderCollectionBuilder.hpp"
#include "GameCore/Definition/LeaderInheritLeaderReferencePropertyBuilder.hpp"
#include "GameCore/Definition/LeaderPreferredAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/LeaderReligionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/LeaderTrait.hpp"
#include "GameCore/Definition/LeaderTraitCollectionBuilder.hpp"
#include "GameCore/Definition/LeaderTraitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Leader_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/LoyaltyLevelCollectionBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnitCollectionBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnitDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnitEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MapCollectionBuilder.hpp"
#include "GameCore/Definition/MapGreatPersonClassesReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MapTemperature.hpp"
#include "GameCore/Definition/MapTemperatureCollectionBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClassMapSizeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Map_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/MinorCivBonusCollectionBuilder.hpp"
#include "GameCore/Definition/MomentCollectionBuilder.hpp"
#include "GameCore/Definition/MomentCommemorationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MomentDataType.hpp"
#include "GameCore/Definition/MomentDataTypeCollectionBuilder.hpp"
#include "GameCore/Definition/MomentIllustration.hpp"
#include "GameCore/Definition/MomentIllustrationCollectionBuilder.hpp"
#include "GameCore/Definition/MomentIllustrationType.hpp"
#include "GameCore/Definition/MomentIllustrationTypeCollectionBuilder.hpp"
#include "GameCore/Definition/MomentMaximumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MomentMinimumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MomentObsoleteEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MonthCollectionBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingCollectionBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrictCollectionBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrictDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedDesertCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedDesertCivilizationNamedDesertReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedDesertCollectionBuilder.hpp"
#include "GameCore/Definition/NamedDesertDesertCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedLakeCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedLakeCivilizationNamedLakeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedLakeCollectionBuilder.hpp"
#include "GameCore/Definition/NamedLakeLakeCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedMountainCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedMountainCivilizationNamedMountainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedMountainCollectionBuilder.hpp"
#include "GameCore/Definition/NamedMountainMountainCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedOceanCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedOceanCivilizationNamedOceanReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedOceanCollectionBuilder.hpp"
#include "GameCore/Definition/NamedOceanOceanCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedRiverCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedRiverCivilizationNamedRiverReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedRiverCollectionBuilder.hpp"
#include "GameCore/Definition/NamedRiverRiverCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedSeaCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedSeaCivilizationNamedSeaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedSeaCollectionBuilder.hpp"
#include "GameCore/Definition/NamedSeaSeaCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedVolcanoCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedVolcanoCollectionBuilder.hpp"
#include "GameCore/Definition/NamedVolcanoVolcanoCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/NodeDefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/NotificationCollectionBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicyCollectionBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicyObsoletePolicyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicyPolicyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/PlotEvalConditionCollectionBuilder.hpp"
#include "GameCore/Definition/PolicyCollectionBuilder.hpp"
#include "GameCore/Definition/PolicyModifier.hpp"
#include "GameCore/Definition/PolicyModifierCollectionBuilder.hpp"
#include "GameCore/Definition/PolicyPolicyModifiersPropertyBuilder.hpp"
#include "GameCore/Definition/PolicyPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PolicyPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PolicySlotReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Policy_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/Policy_XP1MaximumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Policy_XP1MinimumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PrevailingWindCollectionBuilder.hpp"
#include "GameCore/Definition/ProjectAntecedantProjectCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectCollectionBuilder.hpp"
#include "GameCore/Definition/ProjectGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqProjectCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectRequiredBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectVisualBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectYieldConversionsCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_BuildingCostCollectionBuilder.hpp"
#include "GameCore/Definition/Project_BuildingCostConsumedBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_BuildingCostProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_GreatPersonPointCollectionBuilder.hpp"
#include "GameCore/Definition/Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_GreatPersonPointProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_MODECollectionBuilder.hpp"
#include "GameCore/Definition/Project_ResourceCostCollectionBuilder.hpp"
#include "GameCore/Definition/Project_ResourceCostProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/Project_XP2BuildingCostCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Project_XP2CreateBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP2EmergencyScoreCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP2RequiredBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/AgendaPreferredLeader.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Functions.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritory.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Leader_XP2.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/Map_GreatPersonClass.hpp"
#include "GameCore/Definition/Map_XP2.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/Month.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"
#include "GameCore/Definition/NamedDesert.hpp"
#include "GameCore/Definition/NamedDesertCivilization.hpp"
#include "GameCore/Definition/NamedLake.hpp"
#include "GameCore/Definition/NamedLakeCivilization.hpp"
#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Definition/NamedMountainCivilization.hpp"
#include "GameCore/Definition/NamedOcean.hpp"
#include "GameCore/Definition/NamedOceanCivilization.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedRiverCivilization.hpp"
#include "GameCore/Definition/NamedSea.hpp"
#include "GameCore/Definition/NamedSeaCivilization.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/NamedVolcanoCivilization.hpp"
#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Definition/ObsoletePolicy.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/PrevailingWind.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "GameCore/Definition/Project_MODE.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_ResourceCost.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

void Repository::BuildImprovementsToProjects(DefinitionCollectionBuilder& builder) {
    builder.BuildCollection<Improvement_ValidFeatureCollectionBuilder>(m_Improvement_ValidFeatureDefinitions);
    builder.BuildCollection<Improvement_ValidResourceCollectionBuilder>(m_Improvement_ValidResourceDefinitions);
    builder.BuildCollection<Improvement_ValidTerrainCollectionBuilder>(m_Improvement_ValidTerrainDefinitions);
    builder.BuildCollection<Improvement_XP2CollectionBuilder>(m_Improvement_XP2Definitions);
    builder.BuildCollection<Improvement_YieldChangeCollectionBuilder>(m_Improvement_YieldChangeDefinitions);
    builder.BuildCollection<Improvement_YieldsOutsideTerritoryCollectionBuilder>(m_Improvement_YieldsOutsideTerritoryDefinitions);
    builder.BuildCollection<KindCollectionBuilder>(m_KindDefinitions);
    builder.BuildCollection<LeaderCollectionBuilder>(m_LeaderDefinitions);
    builder.BuildCollection<Leader_XP2CollectionBuilder>(m_Leader_XP2Definitions);
    builder.BuildCollection<LeaderTraitCollectionBuilder>(m_LeaderTraitDefinitions);
    builder.BuildCollection<LoyaltyLevelCollectionBuilder>(m_LoyaltyLevelDefinitions);
    builder.BuildCollection<MajorStartingUnitCollectionBuilder>(m_MajorStartingUnitDefinitions);
    builder.BuildCollection<MapCollectionBuilder>(m_MapDefinitions);
    builder.BuildCollection<Map_GreatPersonClassCollectionBuilder>(m_Map_GreatPersonClassDefinitions);
    builder.BuildCollection<Map_XP2CollectionBuilder>(m_Map_XP2Definitions);
    builder.BuildCollection<MapTemperatureCollectionBuilder>(m_MapTemperatureDefinitions);
    builder.BuildCollection<MinorCivBonusCollectionBuilder>(m_MinorCivBonusDefinitions);
    builder.BuildCollection<MomentCollectionBuilder>(m_MomentDefinitions);
    builder.BuildCollection<MomentDataTypeCollectionBuilder>(m_MomentDataTypeDefinitions);
    builder.BuildCollection<MomentIllustrationCollectionBuilder>(m_MomentIllustrationDefinitions);
    builder.BuildCollection<MomentIllustrationTypeCollectionBuilder>(m_MomentIllustrationTypeDefinitions);
    builder.BuildCollection<MonthCollectionBuilder>(m_MonthDefinitions);
    builder.BuildCollection<MutuallyExclusiveBuildingCollectionBuilder>(m_MutuallyExclusiveBuildingDefinitions);
    builder.BuildCollection<MutuallyExclusiveDistrictCollectionBuilder>(m_MutuallyExclusiveDistrictDefinitions);
    builder.BuildCollection<NamedDesertCollectionBuilder>(m_NamedDesertDefinitions);
    builder.BuildCollection<NamedDesertCivilizationCollectionBuilder>(m_NamedDesertCivilizationDefinitions);
    builder.BuildCollection<NamedLakeCollectionBuilder>(m_NamedLakeDefinitions);
    builder.BuildCollection<NamedLakeCivilizationCollectionBuilder>(m_NamedLakeCivilizationDefinitions);
    builder.BuildCollection<NamedMountainCollectionBuilder>(m_NamedMountainDefinitions);
    builder.BuildCollection<NamedMountainCivilizationCollectionBuilder>(m_NamedMountainCivilizationDefinitions);
    builder.BuildCollection<NamedOceanCollectionBuilder>(m_NamedOceanDefinitions);
    builder.BuildCollection<NamedOceanCivilizationCollectionBuilder>(m_NamedOceanCivilizationDefinitions);
    builder.BuildCollection<NamedRiverCollectionBuilder>(m_NamedRiverDefinitions);
    builder.BuildCollection<NamedRiverCivilizationCollectionBuilder>(m_NamedRiverCivilizationDefinitions);
    builder.BuildCollection<NamedSeaCollectionBuilder>(m_NamedSeaDefinitions);
    builder.BuildCollection<NamedSeaCivilizationCollectionBuilder>(m_NamedSeaCivilizationDefinitions);
    builder.BuildCollection<NamedVolcanoCollectionBuilder>(m_NamedVolcanoDefinitions);
    builder.BuildCollection<NamedVolcanoCivilizationCollectionBuilder>(m_NamedVolcanoCivilizationDefinitions);
    builder.BuildCollection<NodeDefinitionCollectionBuilder>(m_NodeDefinitionDefinitions);
    builder.BuildCollection<NotificationCollectionBuilder>(m_NotificationDefinitions);
    builder.BuildCollection<ObsoletePolicyCollectionBuilder>(m_ObsoletePolicyDefinitions);
    builder.BuildCollection<PlotEvalConditionCollectionBuilder>(m_PlotEvalConditionDefinitions);
    builder.BuildCollection<PolicyCollectionBuilder>(m_PolicyDefinitions);
    builder.BuildCollection<Policy_GovernmentExclusive_XP2CollectionBuilder>(m_Policy_GovernmentExclusive_XP2Definitions);
    builder.BuildCollection<Policy_XP1CollectionBuilder>(m_Policy_XP1Definitions);
    builder.BuildCollection<PolicyModifierCollectionBuilder>(m_PolicyModifierDefinitions);
    builder.BuildCollection<PrevailingWindCollectionBuilder>(m_PrevailingWindDefinitions);
    builder.BuildCollection<ProjectCollectionBuilder>(m_ProjectDefinitions);
    builder.BuildCollection<Project_BuildingCostCollectionBuilder>(m_Project_BuildingCostDefinitions);
    builder.BuildCollection<Project_GreatPersonPointCollectionBuilder>(m_Project_GreatPersonPointDefinitions);
    builder.BuildCollection<Project_MODECollectionBuilder>(m_Project_MODEDefinitions);
    builder.BuildCollection<Project_ResourceCostCollectionBuilder>(m_Project_ResourceCostDefinitions);
    builder.BuildCollection<Project_XP1CollectionBuilder>(m_Project_XP1Definitions);
    builder.BuildCollection<Project_XP2CollectionBuilder>(m_Project_XP2Definitions);
}

void Repository::ResolveImprovementsToProjects(DefinitionCollectionBuilder& builder) {
    builder.ResolveProperties<Improvement_ValidFeatureCollectionBuilder>(m_Improvement_ValidFeatureDefinitions);
    builder.ResolveProperties<Improvement_ValidResourceCollectionBuilder>(m_Improvement_ValidResourceDefinitions);
    builder.ResolveProperties<Improvement_ValidTerrainCollectionBuilder>(m_Improvement_ValidTerrainDefinitions);
    builder.ResolveProperties<Improvement_XP2CollectionBuilder>(m_Improvement_XP2Definitions);
    builder.ResolveProperties<Improvement_YieldChangeCollectionBuilder>(m_Improvement_YieldChangeDefinitions);
    builder.ResolveProperties<Improvement_YieldsOutsideTerritoryCollectionBuilder>(m_Improvement_YieldsOutsideTerritoryDefinitions);
    builder.ResolveProperties<KindCollectionBuilder>(m_KindDefinitions);
    builder.ResolveProperties<LeaderCollectionBuilder>(m_LeaderDefinitions);
    builder.ResolveProperties<Leader_XP2CollectionBuilder>(m_Leader_XP2Definitions);
    builder.ResolveProperties<LeaderTraitCollectionBuilder>(m_LeaderTraitDefinitions);
    builder.ResolveProperties<LoyaltyLevelCollectionBuilder>(m_LoyaltyLevelDefinitions);
    builder.ResolveProperties<MajorStartingUnitCollectionBuilder>(m_MajorStartingUnitDefinitions);
    builder.ResolveProperties<MapCollectionBuilder>(m_MapDefinitions);
    builder.ResolveProperties<Map_GreatPersonClassCollectionBuilder>(m_Map_GreatPersonClassDefinitions);
    builder.ResolveProperties<Map_XP2CollectionBuilder>(m_Map_XP2Definitions);
    builder.ResolveProperties<MapTemperatureCollectionBuilder>(m_MapTemperatureDefinitions);
    builder.ResolveProperties<MinorCivBonusCollectionBuilder>(m_MinorCivBonusDefinitions);
    builder.ResolveProperties<MomentCollectionBuilder>(m_MomentDefinitions);
    builder.ResolveProperties<MomentDataTypeCollectionBuilder>(m_MomentDataTypeDefinitions);
    builder.ResolveProperties<MomentIllustrationCollectionBuilder>(m_MomentIllustrationDefinitions);
    builder.ResolveProperties<MomentIllustrationTypeCollectionBuilder>(m_MomentIllustrationTypeDefinitions);
    builder.ResolveProperties<MonthCollectionBuilder>(m_MonthDefinitions);
    builder.ResolveProperties<MutuallyExclusiveBuildingCollectionBuilder>(m_MutuallyExclusiveBuildingDefinitions);
    builder.ResolveProperties<MutuallyExclusiveDistrictCollectionBuilder>(m_MutuallyExclusiveDistrictDefinitions);
    builder.ResolveProperties<NamedDesertCollectionBuilder>(m_NamedDesertDefinitions);
    builder.ResolveProperties<NamedDesertCivilizationCollectionBuilder>(m_NamedDesertCivilizationDefinitions);
    builder.ResolveProperties<NamedLakeCollectionBuilder>(m_NamedLakeDefinitions);
    builder.ResolveProperties<NamedLakeCivilizationCollectionBuilder>(m_NamedLakeCivilizationDefinitions);
    builder.ResolveProperties<NamedMountainCollectionBuilder>(m_NamedMountainDefinitions);
    builder.ResolveProperties<NamedMountainCivilizationCollectionBuilder>(m_NamedMountainCivilizationDefinitions);
    builder.ResolveProperties<NamedOceanCollectionBuilder>(m_NamedOceanDefinitions);
    builder.ResolveProperties<NamedOceanCivilizationCollectionBuilder>(m_NamedOceanCivilizationDefinitions);
    builder.ResolveProperties<NamedRiverCollectionBuilder>(m_NamedRiverDefinitions);
    builder.ResolveProperties<NamedRiverCivilizationCollectionBuilder>(m_NamedRiverCivilizationDefinitions);
    builder.ResolveProperties<NamedSeaCollectionBuilder>(m_NamedSeaDefinitions);
    builder.ResolveProperties<NamedSeaCivilizationCollectionBuilder>(m_NamedSeaCivilizationDefinitions);
    builder.ResolveProperties<NamedVolcanoCollectionBuilder>(m_NamedVolcanoDefinitions);
    builder.ResolveProperties<NamedVolcanoCivilizationCollectionBuilder>(m_NamedVolcanoCivilizationDefinitions);
    builder.ResolveProperties<NodeDefinitionCollectionBuilder>(m_NodeDefinitionDefinitions);
    builder.ResolveProperties<NotificationCollectionBuilder>(m_NotificationDefinitions);
    builder.ResolveProperties<ObsoletePolicyCollectionBuilder>(m_ObsoletePolicyDefinitions);
    builder.ResolveProperties<PlotEvalConditionCollectionBuilder>(m_PlotEvalConditionDefinitions);
    builder.ResolveProperties<PolicyCollectionBuilder>(m_PolicyDefinitions);
    builder.ResolveProperties<Policy_GovernmentExclusive_XP2CollectionBuilder>(m_Policy_GovernmentExclusive_XP2Definitions);
    builder.ResolveProperties<Policy_XP1CollectionBuilder>(m_Policy_XP1Definitions);
    builder.ResolveProperties<PolicyModifierCollectionBuilder>(m_PolicyModifierDefinitions);
    builder.ResolveProperties<PrevailingWindCollectionBuilder>(m_PrevailingWindDefinitions);
    builder.ResolveProperties<ProjectCollectionBuilder>(m_ProjectDefinitions);
    builder.ResolveProperties<Project_BuildingCostCollectionBuilder>(m_Project_BuildingCostDefinitions);
    builder.ResolveProperties<Project_GreatPersonPointCollectionBuilder>(m_Project_GreatPersonPointDefinitions);
    builder.ResolveProperties<Project_MODECollectionBuilder>(m_Project_MODEDefinitions);
    builder.ResolveProperties<Project_ResourceCostCollectionBuilder>(m_Project_ResourceCostDefinitions);
    builder.ResolveProperties<Project_XP1CollectionBuilder>(m_Project_XP1Definitions);
    builder.ResolveProperties<Project_XP2CollectionBuilder>(m_Project_XP2Definitions);
}

// Linux XP2 RVA 0x2200b10
void ResolveReferences_Improvement_ValidFeatureFeatureReference(Database::IDatabaseConnection1* db,
        Improvement_ValidFeatureCollection& rows, const FeatureCollection& targets) {
    Improvement_ValidFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200b20
void ResolveReferences_Improvement_ValidFeaturePrereqCivicReference(Database::IDatabaseConnection1* db,
        Improvement_ValidFeatureCollection& rows, const CivicCollection& targets) {
    Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200b30
void ResolveReferences_Improvement_ValidFeaturePrereqTechReference(Database::IDatabaseConnection1* db,
        Improvement_ValidFeatureCollection& rows, const TechnologyCollection& targets) {
    Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200c60
void ResolveReferences_Improvement_ValidResourceImprovementReference(Database::IDatabaseConnection1* db,
        Improvement_ValidResourceCollection& rows, const ImprovementCollection& targets) {
    Improvement_ValidResourceImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200c70
void ResolveReferences_Improvement_ValidResourceResourceReference(Database::IDatabaseConnection1* db,
        Improvement_ValidResourceCollection& rows, const ResourceCollection& targets) {
    Improvement_ValidResourceResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200ec0
void ResolveReferences_Improvement_ValidTerrainImprovementReference(Database::IDatabaseConnection1* db,
        Improvement_ValidTerrainCollection& rows, const ImprovementCollection& targets) {
    Improvement_ValidTerrainImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200ed0
void ResolveReferences_Improvement_ValidTerrainPrereqCivicReference(Database::IDatabaseConnection1* db,
        Improvement_ValidTerrainCollection& rows, const CivicCollection& targets) {
    Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200ee0
void ResolveReferences_Improvement_ValidTerrainPrereqTechReference(Database::IDatabaseConnection1* db,
        Improvement_ValidTerrainCollection& rows, const TechnologyCollection& targets) {
    Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200ef0
void ResolveReferences_Improvement_ValidTerrainTerrainReference(Database::IDatabaseConnection1* db,
        Improvement_ValidTerrainCollection& rows, const TerrainCollection& targets) {
    Improvement_ValidTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201170
void ResolveReferences_Improvement_YieldChangeImprovementReference(Database::IDatabaseConnection1* db,
        Improvement_YieldChangeCollection& rows, const ImprovementCollection& targets) {
    Improvement_YieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201180
void ResolveReferences_Improvement_YieldChangeYieldReference(Database::IDatabaseConnection1* db,
        Improvement_YieldChangeCollection& rows, const YieldCollection& targets) {
    Improvement_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201660
void ResolveReferences_LeaderCivilizationCollection(Database::IDatabaseConnection1* db,
        LeaderCollection& rows, const CivilizationCollection& targets) {
    LeaderCivilizationCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201670
void ResolveReferences_LeaderInheritLeaderReference(Database::IDatabaseConnection1* db,
        LeaderCollection& rows, const LeaderCollection& targets) {
    LeaderInheritLeaderReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201680
void ResolveReferences_LeaderPreferredAgendaCollection(Database::IDatabaseConnection1* db,
        LeaderCollection& rows, const AgendaPreferredLeaderCollection& targets) {
    LeaderPreferredAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201690
void ResolveReferences_LeaderReligionCollection(Database::IDatabaseConnection1* db,
        LeaderCollection& rows, const ReligionCollection& targets) {
    LeaderReligionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22016a0
void ResolveReferences_LeaderTraitCollection(Database::IDatabaseConnection1* db,
        LeaderCollection& rows, const TraitCollection& targets) {
    LeaderTraitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201e20
void ResolveReferences_MajorStartingUnitDifficultyReference(Database::IDatabaseConnection1* db,
        MajorStartingUnitCollection& rows, const DifficultyCollection& targets) {
    MajorStartingUnitDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201e30
void ResolveReferences_MajorStartingUnitEraReference(Database::IDatabaseConnection1* db,
        MajorStartingUnitCollection& rows, const EraCollection& targets) {
    MajorStartingUnitEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201e40
void ResolveReferences_MajorStartingUnitUnitReference(Database::IDatabaseConnection1* db,
        MajorStartingUnitCollection& rows, const UnitCollection& targets) {
    MajorStartingUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22021e0
void ResolveReferences_MapGreatPersonClassesReference(Database::IDatabaseConnection1* db,
        MapCollection& rows, const Map_GreatPersonClassCollection& targets) {
    MapGreatPersonClassesReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2202590
void ResolveReferences_Map_GreatPersonClassGreatPersonClassReference(Database::IDatabaseConnection1* db,
        Map_GreatPersonClassCollection& rows, const GreatPersonClassCollection& targets) {
    Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22025a0
void ResolveReferences_Map_GreatPersonClassMapSizeReference(Database::IDatabaseConnection1* db,
        Map_GreatPersonClassCollection& rows, const MapCollection& targets) {
    Map_GreatPersonClassMapSizeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2202ff0
void ResolveReferences_MomentCommemorationReference(Database::IDatabaseConnection1* db,
        MomentCollection& rows, const CommemorationTypeCollection& targets) {
    MomentCommemorationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203000
void ResolveReferences_MomentMaximumGameEraReference(Database::IDatabaseConnection1* db,
        MomentCollection& rows, const EraCollection& targets) {
    MomentMaximumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203010
void ResolveReferences_MomentMinimumGameEraReference(Database::IDatabaseConnection1* db,
        MomentCollection& rows, const EraCollection& targets) {
    MomentMinimumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203020
void ResolveReferences_MomentObsoleteEraReference(Database::IDatabaseConnection1* db,
        MomentCollection& rows, const EraCollection& targets) {
    MomentObsoleteEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203600
void ResolveReferences_MutuallyExclusiveBuildingBuildingReference(Database::IDatabaseConnection1* db,
        MutuallyExclusiveBuildingCollection& rows, const BuildingCollection& targets) {
    MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203610
void ResolveReferences_MutuallyExclusiveBuildingMutuallyExclusiveBuildingReference(Database::IDatabaseConnection1* db,
        MutuallyExclusiveBuildingCollection& rows, const BuildingCollection& targets) {
    MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203720
void ResolveReferences_MutuallyExclusiveDistrictDistrictReference(Database::IDatabaseConnection1* db,
        MutuallyExclusiveDistrictCollection& rows, const DistrictCollection& targets) {
    MutuallyExclusiveDistrictDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203730
void ResolveReferences_MutuallyExclusiveDistrictMutuallyExclusiveDistrictReference(Database::IDatabaseConnection1* db,
        MutuallyExclusiveDistrictCollection& rows, const DistrictCollection& targets) {
    MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203870
void ResolveReferences_NamedDesertDesertCivilizations(Database::IDatabaseConnection1* db,
        NamedDesertCollection& rows, const CivilizationCollection& targets) {
    NamedDesertDesertCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203980
void ResolveReferences_NamedDesertCivilizationNamedDesertReference(Database::IDatabaseConnection1* db,
        NamedDesertCivilizationCollection& rows, const NamedDesertCollection& targets) {
    NamedDesertCivilizationNamedDesertReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203ac0
void ResolveReferences_NamedLakeLakeCivilizations(Database::IDatabaseConnection1* db,
        NamedLakeCollection& rows, const CivilizationCollection& targets) {
    NamedLakeLakeCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203bd0
void ResolveReferences_NamedLakeCivilizationNamedLakeReference(Database::IDatabaseConnection1* db,
        NamedLakeCivilizationCollection& rows, const NamedLakeCollection& targets) {
    NamedLakeCivilizationNamedLakeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203d10
void ResolveReferences_NamedMountainMountainCivilizations(Database::IDatabaseConnection1* db,
        NamedMountainCollection& rows, const CivilizationCollection& targets) {
    NamedMountainMountainCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203e20
void ResolveReferences_NamedMountainCivilizationNamedMountainReference(Database::IDatabaseConnection1* db,
        NamedMountainCivilizationCollection& rows, const NamedMountainCollection& targets) {
    NamedMountainCivilizationNamedMountainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203f60
void ResolveReferences_NamedOceanOceanCivilizations(Database::IDatabaseConnection1* db,
        NamedOceanCollection& rows, const CivilizationCollection& targets) {
    NamedOceanOceanCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204070
void ResolveReferences_NamedOceanCivilizationNamedOceanReference(Database::IDatabaseConnection1* db,
        NamedOceanCivilizationCollection& rows, const NamedOceanCollection& targets) {
    NamedOceanCivilizationNamedOceanReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22041b0
void ResolveReferences_NamedRiverRiverCivilizations(Database::IDatabaseConnection1* db,
        NamedRiverCollection& rows, const CivilizationCollection& targets) {
    NamedRiverRiverCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22042c0
void ResolveReferences_NamedRiverCivilizationNamedRiverReference(Database::IDatabaseConnection1* db,
        NamedRiverCivilizationCollection& rows, const NamedRiverCollection& targets) {
    NamedRiverCivilizationNamedRiverReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204400
void ResolveReferences_NamedSeaSeaCivilizations(Database::IDatabaseConnection1* db,
        NamedSeaCollection& rows, const CivilizationCollection& targets) {
    NamedSeaSeaCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204510
void ResolveReferences_NamedSeaCivilizationNamedSeaReference(Database::IDatabaseConnection1* db,
        NamedSeaCivilizationCollection& rows, const NamedSeaCollection& targets) {
    NamedSeaCivilizationNamedSeaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204650
void ResolveReferences_NamedVolcanoVolcanoCivilizations(Database::IDatabaseConnection1* db,
        NamedVolcanoCollection& rows, const CivilizationCollection& targets) {
    NamedVolcanoVolcanoCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204760
void ResolveReferences_NamedVolcanoCivilizationNamedVolcanoReference(Database::IDatabaseConnection1* db,
        NamedVolcanoCivilizationCollection& rows, const NamedVolcanoCollection& targets) {
    NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205080
void ResolveReferences_ObsoletePolicyObsoletePolicyReference(Database::IDatabaseConnection1* db,
        ObsoletePolicyCollection& rows, const PolicyCollection& targets) {
    ObsoletePolicyObsoletePolicyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205090
void ResolveReferences_ObsoletePolicyPolicyReference(Database::IDatabaseConnection1* db,
        ObsoletePolicyCollection& rows, const PolicyCollection& targets) {
    ObsoletePolicyPolicyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22050a0
void ResolveReferences_ObsoletePolicyRequiresAvailableGreatPersonClassReference(Database::IDatabaseConnection1* db,
        ObsoletePolicyCollection& rows, const GreatPersonClassCollection& targets) {
    ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22056f0
void ResolveReferences_PolicyPolicyModifiers(Database::IDatabaseConnection1* db,
        PolicyCollection& rows, const PolicyModifierCollection& targets) {
    PolicyPolicyModifiersPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205700
void ResolveReferences_PolicyPrereqCivicReference(Database::IDatabaseConnection1* db,
        PolicyCollection& rows, const CivicCollection& targets) {
    PolicyPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205710
void ResolveReferences_PolicyPrereqTechReference(Database::IDatabaseConnection1* db,
        PolicyCollection& rows, const TechnologyCollection& targets) {
    PolicyPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205720
void ResolveReferences_PolicySlotReference(Database::IDatabaseConnection1* db,
        PolicyCollection& rows, const GovernmentSlotCollection& targets) {
    PolicySlotReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205c50
void ResolveReferences_Policy_XP1MaximumGameEraReference(Database::IDatabaseConnection1* db,
        Policy_XP1Collection& rows, const EraCollection& targets) {
    Policy_XP1MaximumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205c60
void ResolveReferences_Policy_XP1MinimumGameEraReference(Database::IDatabaseConnection1* db,
        Policy_XP1Collection& rows, const EraCollection& targets) {
    Policy_XP1MinimumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206660
void ResolveReferences_ProjectAntecedantProjectCollectionReference(Database::IDatabaseConnection1* db,
        ProjectCollection& rows, const ProjectPrereqCollection& targets) {
    ProjectAntecedantProjectCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206670
void ResolveReferences_ProjectGreatPersonPointsReference(Database::IDatabaseConnection1* db,
        ProjectCollection& rows, const Project_GreatPersonPointCollection& targets) {
    ProjectGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206680
void ResolveReferences_ProjectPrereqCivicReference(Database::IDatabaseConnection1* db,
        ProjectCollection& rows, const CivicCollection& targets) {
    ProjectPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206690
void ResolveReferences_ProjectPrereqDistrictReference(Database::IDatabaseConnection1* db,
        ProjectCollection& rows, const DistrictCollection& targets) {
    ProjectPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066a0
void ResolveReferences_ProjectPrereqProjectCollectionReference(Database::IDatabaseConnection1* db,
        ProjectCollection& rows, const ProjectPrereqCollection& targets) {
    ProjectPrereqProjectCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066b0
void ResolveReferences_ProjectPrereqResourceReference(Database::IDatabaseConnection1* db,
        ProjectCollection& rows, const ResourceCollection& targets) {
    ProjectPrereqResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066c0
void ResolveReferences_ProjectPrereqTechReference(Database::IDatabaseConnection1* db,
        ProjectCollection& rows, const TechnologyCollection& targets) {
    ProjectPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066d0
void ResolveReferences_ProjectRequiredBuildingReference(Database::IDatabaseConnection1* db,
        ProjectCollection& rows, const BuildingCollection& targets) {
    ProjectRequiredBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066e0
void ResolveReferences_ProjectVisualBuildingReference(Database::IDatabaseConnection1* db,
        ProjectCollection& rows, const BuildingCollection& targets) {
    ProjectVisualBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066f0
void ResolveReferences_ProjectYieldConversionsCollectionReference(Database::IDatabaseConnection1* db,
        ProjectCollection& rows, const Project_YieldConversionCollection& targets) {
    ProjectYieldConversionsCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206980
void ResolveReferences_Project_BuildingCostConsumedBuildingReference(Database::IDatabaseConnection1* db,
        Project_BuildingCostCollection& rows, const BuildingCollection& targets) {
    Project_BuildingCostConsumedBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206990
void ResolveReferences_Project_BuildingCostProjectReference(Database::IDatabaseConnection1* db,
        Project_BuildingCostCollection& rows, const ProjectCollection& targets) {
    Project_BuildingCostProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206b40
void ResolveReferences_Project_GreatPersonPointGreatPersonClassReference(Database::IDatabaseConnection1* db,
        Project_GreatPersonPointCollection& rows, const GreatPersonClassCollection& targets) {
    Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206b50
void ResolveReferences_Project_GreatPersonPointProjectReference(Database::IDatabaseConnection1* db,
        Project_GreatPersonPointCollection& rows, const ProjectCollection& targets) {
    Project_GreatPersonPointProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206ee0
void ResolveReferences_Project_ResourceCostProjectReference(Database::IDatabaseConnection1* db,
        Project_ResourceCostCollection& rows, const ProjectCollection& targets) {
    Project_ResourceCostProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206ef0
void ResolveReferences_Project_ResourceCostResourceReference(Database::IDatabaseConnection1* db,
        Project_ResourceCostCollection& rows, const ResourceCollection& targets) {
    Project_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22073c0
void ResolveReferences_Project_XP2BuildingCostCollectionReference(Database::IDatabaseConnection1* db,
        Project_XP2Collection& rows, const Project_BuildingCostCollection& targets) {
    Project_XP2BuildingCostCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22073d0
void ResolveReferences_Project_XP2CreateBuildingReference(Database::IDatabaseConnection1* db,
        Project_XP2Collection& rows, const BuildingCollection& targets) {
    Project_XP2CreateBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22073e0
void ResolveReferences_Project_XP2EmergencyScoreCollectionReference(Database::IDatabaseConnection1* db,
        Project_XP2Collection& rows, const EmergencyScoreSourceCollection& targets) {
    Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22073f0
void ResolveReferences_Project_XP2RequiredBuildingReference(Database::IDatabaseConnection1* db,
        Project_XP2Collection& rows, const BuildingCollection& targets) {
    Project_XP2RequiredBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
