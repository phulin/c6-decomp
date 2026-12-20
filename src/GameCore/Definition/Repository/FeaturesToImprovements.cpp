#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_FloodplainCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_RemoveCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_RemoveFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature_RemoveYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "GameCore/Definition/Feature_UnitMovementCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Feature_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Flavor.hpp"
#include "GameCore/Definition/FlavorCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeedCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeedGameSpeedScalingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GameSpeedGameSpeedTurnCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GameSpeed_DurationCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeed_ScalingCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GameSpeed_TurnCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeed_TurnGameSpeedReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GoodyHutCollectionBuilder.hpp"
#include "GameCore/Definition/GoodyHutImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GoodyHutSubTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GoodyHutSubTypeGoodyHutCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GoodyHutSubType_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/GossipCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentBonusNameCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentGovernmentSlotsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentPolicyToUnlockReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentSlotCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentStartingGovernmentCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentTierCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentTierGovernmentsOfTierPropertyBuilder.hpp"
#include "GameCore/Definition/Government_SlotCountCollectionBuilder.hpp"
#include "GameCore/Definition/Government_SlotCountGovernmentReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Government_SlotCountSlotReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Government_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/GovernorCannotAssignCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorModifiers.hpp"
#include "GameCore/Definition/GovernorModifiersCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionConditionCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionGovernorCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionModifierCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionPrereq.hpp"
#include "GameCore/Definition/GovernorPromotionPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionPrereqGovernorPromotionsPropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionSet.hpp"
#include "GameCore/Definition/GovernorPromotionSetCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorReplaceBaseGovernorReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernorReplaceCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorReplaceReplacementGovernorReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernorSecretSocietyCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Governor_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/GreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/GreatPersonClassDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonClassExclusionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonClassPseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonClassUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualCollectionBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualGreatWorkCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWorkEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkGreatPersonReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkGreatWorkObjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkModifier.hpp"
#include "GameCore/Definition/GreatWorkModifierCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWorkObjectTypeBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkObjectTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWorkObjectTypePseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkSlotTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWorkYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "GameCore/Definition/GreatWork_ImprovementTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_MODECollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_ValidSubTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_ValidSubTypeObjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWork_ValidSubTypeSlotReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWork_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/HappinessCollectionBuilder.hpp"
#include "GameCore/Definition/Happiness_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/HeroClassCollectionBuilder.hpp"
#include "GameCore/Definition/HeroClassDiscoveryMinEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/HeroClassProgression.hpp"
#include "GameCore/Definition/HeroClassProgressionCollectionBuilder.hpp"
#include "GameCore/Definition/HeroClassProgressionHeroClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "GameCore/Definition/HeroClassUnitCommandCollectionBuilder.hpp"
#include "GameCore/Definition/HeroClassUnitCommandHeroClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/HeroClassUnitCommandUnitCommandReferencePropertyBuilder.hpp"
#include "GameCore/Definition/HeroClassUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementAdjacencyYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementBonusYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementCollectionBuilder.hpp"
#include "GameCore/Definition/ImprovementInvalidAdjacentFeaturePropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementTourismCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementValidAdjacentResourcesPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementValidAdjacentTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementValidBuildUnitsPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementValidFeaturesPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementValidResourcesPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/ImprovementYieldFromAppealReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_AdjacencyCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_AdjacencyYieldChangeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangeImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_MODECollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_TourismCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_TourismImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_TourismPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_TourismPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResourceCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrainCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnitCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClass.hpp"
#include "GameCore/Definition/Feature_Floodplain.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/Functions.hpp"
#include "GameCore/Definition/GameSpeed_Duration.hpp"
#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "GameCore/Definition/GameSpeed_Turn.hpp"
#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "GameCore/Definition/GoodyHutSubType_XP2.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/Government_XP2.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "GameCore/Definition/GovernorPromotionModifier.hpp"
#include "GameCore/Definition/GovernorReplace.hpp"
#include "GameCore/Definition/Governor_XP2.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWork_MODE.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Happiness_XP1.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Adjacency.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/StartingGovernment.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

void Repository::BuildFeaturesToImprovements(DefinitionCollectionBuilder& builder) {
    builder.BuildCollection<Feature_FloodplainCollectionBuilder>(m_Feature_FloodplainDefinitions);
    builder.BuildCollection<Feature_RemoveCollectionBuilder>(m_Feature_RemoveDefinitions);
    builder.BuildCollection<Feature_UnitMovementCollectionBuilder>(m_Feature_UnitMovementDefinitions);
    builder.BuildCollection<Feature_XP2CollectionBuilder>(m_Feature_XP2Definitions);
    builder.BuildCollection<Feature_YieldChangeCollectionBuilder>(m_Feature_YieldChangeDefinitions);
    builder.BuildCollection<FlavorCollectionBuilder>(m_FlavorDefinitions);
    builder.BuildCollection<GameSpeedCollectionBuilder>(m_GameSpeedDefinitions);
    builder.BuildCollection<GameSpeed_DurationCollectionBuilder>(m_GameSpeed_DurationDefinitions);
    builder.BuildCollection<GameSpeed_ScalingCollectionBuilder>(m_GameSpeed_ScalingDefinitions);
    builder.BuildCollection<GameSpeed_TurnCollectionBuilder>(m_GameSpeed_TurnDefinitions);
    builder.BuildCollection<GoodyHutCollectionBuilder>(m_GoodyHutDefinitions);
    builder.BuildCollection<GoodyHutSubTypeCollectionBuilder>(m_GoodyHutSubTypeDefinitions);
    builder.BuildCollection<GoodyHutSubType_XP2CollectionBuilder>(m_GoodyHutSubType_XP2Definitions);
    builder.BuildCollection<GossipCollectionBuilder>(m_GossipDefinitions);
    builder.BuildCollection<GovernmentCollectionBuilder>(m_GovernmentDefinitions);
    builder.BuildCollection<Government_SlotCountCollectionBuilder>(m_Government_SlotCountDefinitions);
    builder.BuildCollection<Government_XP2CollectionBuilder>(m_Government_XP2Definitions);
    builder.BuildCollection<GovernmentBonusNameCollectionBuilder>(m_GovernmentBonusNameDefinitions);
    builder.BuildCollection<GovernmentSlotCollectionBuilder>(m_GovernmentSlotDefinitions);
    builder.BuildCollection<GovernmentTierCollectionBuilder>(m_GovernmentTierDefinitions);
    builder.BuildCollection<GovernorCollectionBuilder>(m_GovernorDefinitions);
    builder.BuildCollection<Governor_XP2CollectionBuilder>(m_Governor_XP2Definitions);
    builder.BuildCollection<GovernorCannotAssignCollectionBuilder>(m_GovernorCannotAssignDefinitions);
    builder.BuildCollection<GovernorModifiersCollectionBuilder>(m_GovernorModifiersDefinitions);
    builder.BuildCollection<GovernorPromotionCollectionBuilder>(m_GovernorPromotionDefinitions);
    builder.BuildCollection<GovernorPromotionConditionCollectionBuilder>(m_GovernorPromotionConditionDefinitions);
    builder.BuildCollection<GovernorPromotionModifierCollectionBuilder>(m_GovernorPromotionModifierDefinitions);
    builder.BuildCollection<GovernorPromotionPrereqCollectionBuilder>(m_GovernorPromotionPrereqDefinitions);
    builder.BuildCollection<GovernorPromotionSetCollectionBuilder>(m_GovernorPromotionSetDefinitions);
    builder.BuildCollection<GovernorReplaceCollectionBuilder>(m_GovernorReplaceDefinitions);
    builder.BuildCollection<GreatPersonClassCollectionBuilder>(m_GreatPersonClassDefinitions);
    builder.BuildCollection<GreatPersonIndividualCollectionBuilder>(m_GreatPersonIndividualDefinitions);
    builder.BuildCollection<GreatWorkCollectionBuilder>(m_GreatWorkDefinitions);
    builder.BuildCollection<GreatWork_ImprovementTypeCollectionBuilder>(m_GreatWork_ImprovementTypeDefinitions);
    builder.BuildCollection<GreatWork_MODECollectionBuilder>(m_GreatWork_MODEDefinitions);
    builder.BuildCollection<GreatWork_ValidSubTypeCollectionBuilder>(m_GreatWork_ValidSubTypeDefinitions);
    builder.BuildCollection<GreatWork_YieldChangeCollectionBuilder>(m_GreatWork_YieldChangeDefinitions);
    builder.BuildCollection<GreatWorkModifierCollectionBuilder>(m_GreatWorkModifierDefinitions);
    builder.BuildCollection<GreatWorkObjectTypeCollectionBuilder>(m_GreatWorkObjectTypeDefinitions);
    builder.BuildCollection<GreatWorkSlotTypeCollectionBuilder>(m_GreatWorkSlotTypeDefinitions);
    builder.BuildCollection<HappinessCollectionBuilder>(m_HappinessDefinitions);
    builder.BuildCollection<Happiness_XP1CollectionBuilder>(m_Happiness_XP1Definitions);
    builder.BuildCollection<HeroClassCollectionBuilder>(m_HeroClassDefinitions);
    builder.BuildCollection<HeroClassProgressionCollectionBuilder>(m_HeroClassProgressionDefinitions);
    builder.BuildCollection<HeroClassUnitCommandCollectionBuilder>(m_HeroClassUnitCommandDefinitions);
    builder.BuildCollection<ImprovementCollectionBuilder>(m_ImprovementDefinitions);
    builder.BuildCollection<Improvement_AdjacencyCollectionBuilder>(m_Improvement_AdjacencyDefinitions);
    builder.BuildCollection<Improvement_BonusYieldChangeCollectionBuilder>(m_Improvement_BonusYieldChangeDefinitions);
    builder.BuildCollection<Improvement_InvalidAdjacentFeatureCollectionBuilder>(m_Improvement_InvalidAdjacentFeatureDefinitions);
    builder.BuildCollection<Improvement_MODECollectionBuilder>(m_Improvement_MODEDefinitions);
    builder.BuildCollection<Improvement_TourismCollectionBuilder>(m_Improvement_TourismDefinitions);
    builder.BuildCollection<Improvement_ValidAdjacentResourceCollectionBuilder>(m_Improvement_ValidAdjacentResourceDefinitions);
    builder.BuildCollection<Improvement_ValidAdjacentTerrainCollectionBuilder>(m_Improvement_ValidAdjacentTerrainDefinitions);
    builder.BuildCollection<Improvement_ValidBuildUnitCollectionBuilder>(m_Improvement_ValidBuildUnitDefinitions);
}

void Repository::ResolveFeaturesToImprovements(DefinitionCollectionBuilder& builder) {
    builder.ResolveProperties<Feature_FloodplainCollectionBuilder>(m_Feature_FloodplainDefinitions);
    builder.ResolveProperties<Feature_RemoveCollectionBuilder>(m_Feature_RemoveDefinitions);
    builder.ResolveProperties<Feature_UnitMovementCollectionBuilder>(m_Feature_UnitMovementDefinitions);
    builder.ResolveProperties<Feature_XP2CollectionBuilder>(m_Feature_XP2Definitions);
    builder.ResolveProperties<Feature_YieldChangeCollectionBuilder>(m_Feature_YieldChangeDefinitions);
    builder.ResolveProperties<FlavorCollectionBuilder>(m_FlavorDefinitions);
    builder.ResolveProperties<GameSpeedCollectionBuilder>(m_GameSpeedDefinitions);
    builder.ResolveProperties<GameSpeed_DurationCollectionBuilder>(m_GameSpeed_DurationDefinitions);
    builder.ResolveProperties<GameSpeed_ScalingCollectionBuilder>(m_GameSpeed_ScalingDefinitions);
    builder.ResolveProperties<GameSpeed_TurnCollectionBuilder>(m_GameSpeed_TurnDefinitions);
    builder.ResolveProperties<GoodyHutCollectionBuilder>(m_GoodyHutDefinitions);
    builder.ResolveProperties<GoodyHutSubTypeCollectionBuilder>(m_GoodyHutSubTypeDefinitions);
    builder.ResolveProperties<GoodyHutSubType_XP2CollectionBuilder>(m_GoodyHutSubType_XP2Definitions);
    builder.ResolveProperties<GossipCollectionBuilder>(m_GossipDefinitions);
    builder.ResolveProperties<GovernmentCollectionBuilder>(m_GovernmentDefinitions);
    builder.ResolveProperties<Government_SlotCountCollectionBuilder>(m_Government_SlotCountDefinitions);
    builder.ResolveProperties<Government_XP2CollectionBuilder>(m_Government_XP2Definitions);
    builder.ResolveProperties<GovernmentBonusNameCollectionBuilder>(m_GovernmentBonusNameDefinitions);
    builder.ResolveProperties<GovernmentSlotCollectionBuilder>(m_GovernmentSlotDefinitions);
    builder.ResolveProperties<GovernmentTierCollectionBuilder>(m_GovernmentTierDefinitions);
    builder.ResolveProperties<GovernorCollectionBuilder>(m_GovernorDefinitions);
    builder.ResolveProperties<Governor_XP2CollectionBuilder>(m_Governor_XP2Definitions);
    builder.ResolveProperties<GovernorCannotAssignCollectionBuilder>(m_GovernorCannotAssignDefinitions);
    builder.ResolveProperties<GovernorModifiersCollectionBuilder>(m_GovernorModifiersDefinitions);
    builder.ResolveProperties<GovernorPromotionCollectionBuilder>(m_GovernorPromotionDefinitions);
    builder.ResolveProperties<GovernorPromotionConditionCollectionBuilder>(m_GovernorPromotionConditionDefinitions);
    builder.ResolveProperties<GovernorPromotionModifierCollectionBuilder>(m_GovernorPromotionModifierDefinitions);
    builder.ResolveProperties<GovernorPromotionPrereqCollectionBuilder>(m_GovernorPromotionPrereqDefinitions);
    builder.ResolveProperties<GovernorPromotionSetCollectionBuilder>(m_GovernorPromotionSetDefinitions);
    builder.ResolveProperties<GovernorReplaceCollectionBuilder>(m_GovernorReplaceDefinitions);
    builder.ResolveProperties<GreatPersonClassCollectionBuilder>(m_GreatPersonClassDefinitions);
    builder.ResolveProperties<GreatPersonIndividualCollectionBuilder>(m_GreatPersonIndividualDefinitions);
    builder.ResolveProperties<GreatWorkCollectionBuilder>(m_GreatWorkDefinitions);
    builder.ResolveProperties<GreatWork_ImprovementTypeCollectionBuilder>(m_GreatWork_ImprovementTypeDefinitions);
    builder.ResolveProperties<GreatWork_MODECollectionBuilder>(m_GreatWork_MODEDefinitions);
    builder.ResolveProperties<GreatWork_ValidSubTypeCollectionBuilder>(m_GreatWork_ValidSubTypeDefinitions);
    builder.ResolveProperties<GreatWork_YieldChangeCollectionBuilder>(m_GreatWork_YieldChangeDefinitions);
    builder.ResolveProperties<GreatWorkModifierCollectionBuilder>(m_GreatWorkModifierDefinitions);
    builder.ResolveProperties<GreatWorkObjectTypeCollectionBuilder>(m_GreatWorkObjectTypeDefinitions);
    builder.ResolveProperties<GreatWorkSlotTypeCollectionBuilder>(m_GreatWorkSlotTypeDefinitions);
    builder.ResolveProperties<HappinessCollectionBuilder>(m_HappinessDefinitions);
    builder.ResolveProperties<Happiness_XP1CollectionBuilder>(m_Happiness_XP1Definitions);
    builder.ResolveProperties<HeroClassCollectionBuilder>(m_HeroClassDefinitions);
    builder.ResolveProperties<HeroClassProgressionCollectionBuilder>(m_HeroClassProgressionDefinitions);
    builder.ResolveProperties<HeroClassUnitCommandCollectionBuilder>(m_HeroClassUnitCommandDefinitions);
    builder.ResolveProperties<ImprovementCollectionBuilder>(m_ImprovementDefinitions);
    builder.ResolveProperties<Improvement_AdjacencyCollectionBuilder>(m_Improvement_AdjacencyDefinitions);
    builder.ResolveProperties<Improvement_BonusYieldChangeCollectionBuilder>(m_Improvement_BonusYieldChangeDefinitions);
    builder.ResolveProperties<Improvement_InvalidAdjacentFeatureCollectionBuilder>(m_Improvement_InvalidAdjacentFeatureDefinitions);
    builder.ResolveProperties<Improvement_MODECollectionBuilder>(m_Improvement_MODEDefinitions);
    builder.ResolveProperties<Improvement_TourismCollectionBuilder>(m_Improvement_TourismDefinitions);
    builder.ResolveProperties<Improvement_ValidAdjacentResourceCollectionBuilder>(m_Improvement_ValidAdjacentResourceDefinitions);
    builder.ResolveProperties<Improvement_ValidAdjacentTerrainCollectionBuilder>(m_Improvement_ValidAdjacentTerrainDefinitions);
    builder.ResolveProperties<Improvement_ValidBuildUnitCollectionBuilder>(m_Improvement_ValidBuildUnitDefinitions);
}

// Linux XP2 RVA 0x21f9550
void ResolveReferences_Feature_RemoveFeatureReference(Database::IDatabaseConnection1* db,
        Feature_RemoveCollection& rows, const FeatureCollection& targets) {
    Feature_RemoveFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9560
void ResolveReferences_Feature_RemoveYieldReference(Database::IDatabaseConnection1* db,
        Feature_RemoveCollection& rows, const YieldCollection& targets) {
    Feature_RemoveYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9960
void ResolveReferences_Feature_YieldChangeYieldReference(Database::IDatabaseConnection1* db,
        Feature_YieldChangeCollection& rows, const YieldCollection& targets) {
    Feature_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9d00
void ResolveReferences_GameSpeedGameSpeedScalingCollection(Database::IDatabaseConnection1* db,
        GameSpeedCollection& rows, const GameSpeed_ScalingCollection& targets) {
    GameSpeedGameSpeedScalingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9d10
void ResolveReferences_GameSpeedGameSpeedTurnCollection(Database::IDatabaseConnection1* db,
        GameSpeedCollection& rows, const GameSpeed_TurnCollection& targets) {
    GameSpeedGameSpeedTurnCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9fc0
void ResolveReferences_GameSpeed_ScalingGameSpeedDurationCollection(Database::IDatabaseConnection1* db,
        GameSpeed_ScalingCollection& rows, const GameSpeed_DurationCollection& targets) {
    GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fa0d0
void ResolveReferences_GameSpeed_TurnGameSpeedReference(Database::IDatabaseConnection1* db,
        GameSpeed_TurnCollection& rows, const GameSpeedCollection& targets) {
    GameSpeed_TurnGameSpeedReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fa240
void ResolveReferences_GoodyHutImprovementReference(Database::IDatabaseConnection1* db,
        GoodyHutCollection& rows, const ImprovementCollection& targets) {
    GoodyHutImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fa250
void ResolveReferences_GoodyHutSubTypeGoodyHutCollection(Database::IDatabaseConnection1* db,
        GoodyHutCollection& rows, const GoodyHutSubTypeCollection& targets) {
    GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fae10
void ResolveReferences_GovernmentGovernmentSlotsReference(Database::IDatabaseConnection1* db,
        GovernmentCollection& rows, const Government_SlotCountCollection& targets) {
    GovernmentGovernmentSlotsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fae20
void ResolveReferences_GovernmentPolicyToUnlockReference(Database::IDatabaseConnection1* db,
        GovernmentCollection& rows, const PolicyCollection& targets) {
    GovernmentPolicyToUnlockReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fae30
void ResolveReferences_GovernmentPrereqCivicReference(Database::IDatabaseConnection1* db,
        GovernmentCollection& rows, const CivicCollection& targets) {
    GovernmentPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fae40
void ResolveReferences_GovernmentStartingGovernmentCollection(Database::IDatabaseConnection1* db,
        GovernmentCollection& rows, const StartingGovernmentCollection& targets) {
    GovernmentStartingGovernmentCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fb2c0
void ResolveReferences_Government_SlotCountGovernmentReference(Database::IDatabaseConnection1* db,
        Government_SlotCountCollection& rows, const GovernmentCollection& targets) {
    Government_SlotCountGovernmentReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fb2d0
void ResolveReferences_Government_SlotCountSlotReference(Database::IDatabaseConnection1* db,
        Government_SlotCountCollection& rows, const GovernmentSlotCollection& targets) {
    Government_SlotCountSlotReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fb170
void ResolveReferences_GovernmentTierGovernmentsOfTier(Database::IDatabaseConnection1* db,
        GovernmentTierCollection& rows, const GovernmentCollection& targets) {
    GovernmentTierGovernmentsOfTierPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fb720
void ResolveReferences_GovernorPromotionCollection(Database::IDatabaseConnection1* db,
        GovernorCollection& rows, const GovernorPromotionCollection& targets) {
    GovernorPromotionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fb730
void ResolveReferences_GovernorSecretSocietyCollection(Database::IDatabaseConnection1* db,
        GovernorCollection& rows, const SecretSocietyCollection& targets) {
    GovernorSecretSocietyCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fbb00
void ResolveReferences_GovernorPromotionGovernorCollection(Database::IDatabaseConnection1* db,
        GovernorPromotionCollection& rows, const GovernorCollection& targets) {
    GovernorPromotionGovernorCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fbb10
void ResolveReferences_GovernorPromotionPrereqGovernorPromotions(Database::IDatabaseConnection1* db,
        GovernorPromotionCollection& rows, const GovernorPromotionCollection& targets) {
    GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fbcc0
void ResolveReferences_GovernorPromotionConditionEarliestGameEraReference(Database::IDatabaseConnection1* db,
        GovernorPromotionConditionCollection& rows, const EraCollection& targets) {
    GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fbdd0
void ResolveReferences_GovernorPromotionModifierGovernorPromotionReference(Database::IDatabaseConnection1* db,
        GovernorPromotionModifierCollection& rows, const GovernorPromotionCollection& targets) {
    GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc0e0
void ResolveReferences_GovernorReplaceBaseGovernorReference(Database::IDatabaseConnection1* db,
        GovernorReplaceCollection& rows, const GovernorCollection& targets) {
    GovernorReplaceBaseGovernorReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc0f0
void ResolveReferences_GovernorReplaceReplacementGovernorReference(Database::IDatabaseConnection1* db,
        GovernorReplaceCollection& rows, const GovernorCollection& targets) {
    GovernorReplaceReplacementGovernorReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc590
void ResolveReferences_GreatPersonClassDistrictReference(Database::IDatabaseConnection1* db,
        GreatPersonClassCollection& rows, const DistrictCollection& targets) {
    GreatPersonClassDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc5a0
void ResolveReferences_GreatPersonClassExclusionReference(Database::IDatabaseConnection1* db,
        GreatPersonClassCollection& rows, const ExcludedGreatPersonClassCollection& targets) {
    GreatPersonClassExclusionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc5b0
void ResolveReferences_GreatPersonClassPseudoYieldReference(Database::IDatabaseConnection1* db,
        GreatPersonClassCollection& rows, const PseudoYieldCollection& targets) {
    GreatPersonClassPseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc5c0
void ResolveReferences_GreatPersonClassUnitReference(Database::IDatabaseConnection1* db,
        GreatPersonClassCollection& rows, const UnitCollection& targets) {
    GreatPersonClassUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd3d0
void ResolveReferences_GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReference(Database::IDatabaseConnection1* db,
        GreatPersonIndividualCollection& rows, const GreatWorkObjectTypeCollection& targets) {
    GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd3e0
void ResolveReferences_GreatPersonIndividualActionRequiresCompletedDistrictReference(Database::IDatabaseConnection1* db,
        GreatPersonIndividualCollection& rows, const DistrictCollection& targets) {
    GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd3f0
void ResolveReferences_GreatPersonIndividualActionRequiresMissingBuildingTypeReference(Database::IDatabaseConnection1* db,
        GreatPersonIndividualCollection& rows, const BuildingCollection& targets) {
    GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd400
void ResolveReferences_GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReference(Database::IDatabaseConnection1* db,
        GreatPersonIndividualCollection& rows, const FeatureCollection& targets) {
    GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd410
void ResolveReferences_GreatPersonIndividualEraReference(Database::IDatabaseConnection1* db,
        GreatPersonIndividualCollection& rows, const EraCollection& targets) {
    GreatPersonIndividualEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd420
void ResolveReferences_GreatPersonIndividualGreatPersonClassReference(Database::IDatabaseConnection1* db,
        GreatPersonIndividualCollection& rows, const GreatPersonClassCollection& targets) {
    GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd430
void ResolveReferences_GreatPersonIndividualGreatWorkCollection(Database::IDatabaseConnection1* db,
        GreatPersonIndividualCollection& rows, const GreatWorkCollection& targets) {
    GreatPersonIndividualGreatWorkCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd910
void ResolveReferences_GreatWorkBuildingCollection(Database::IDatabaseConnection1* db,
        GreatWorkCollection& rows, const BuildingCollection& targets) {
    GreatWorkBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd920
void ResolveReferences_GreatWorkEraReference(Database::IDatabaseConnection1* db,
        GreatWorkCollection& rows, const EraCollection& targets) {
    GreatWorkEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd930
void ResolveReferences_GreatWorkGreatPersonReference(Database::IDatabaseConnection1* db,
        GreatWorkCollection& rows, const GreatPersonIndividualCollection& targets) {
    GreatWorkGreatPersonReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd940
void ResolveReferences_GreatWorkGreatWorkObjectReference(Database::IDatabaseConnection1* db,
        GreatWorkCollection& rows, const GreatWorkObjectTypeCollection& targets) {
    GreatWorkGreatWorkObjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd950
void ResolveReferences_GreatWorkYieldChanges(Database::IDatabaseConnection1* db,
        GreatWorkCollection& rows, const GreatWork_YieldChangeCollection& targets) {
    GreatWorkYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fe260
void ResolveReferences_GreatWork_ValidSubTypeObjectReference(Database::IDatabaseConnection1* db,
        GreatWork_ValidSubTypeCollection& rows, const GreatWorkObjectTypeCollection& targets) {
    GreatWork_ValidSubTypeObjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fe270
void ResolveReferences_GreatWork_ValidSubTypeSlotReference(Database::IDatabaseConnection1* db,
        GreatWork_ValidSubTypeCollection& rows, const GreatWorkSlotTypeCollection& targets) {
    GreatWork_ValidSubTypeSlotReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fe3a0
void ResolveReferences_GreatWork_YieldChangeYieldReference(Database::IDatabaseConnection1* db,
        GreatWork_YieldChangeCollection& rows, const YieldCollection& targets) {
    GreatWork_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fdc20
void ResolveReferences_GreatWorkObjectTypeBuildingCollection(Database::IDatabaseConnection1* db,
        GreatWorkObjectTypeCollection& rows, const BuildingCollection& targets) {
    GreatWorkObjectTypeBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fdc30
void ResolveReferences_GreatWorkObjectTypePseudoYieldReference(Database::IDatabaseConnection1* db,
        GreatWorkObjectTypeCollection& rows, const PseudoYieldCollection& targets) {
    GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21febf0
void ResolveReferences_HeroClassDiscoveryMinEraReference(Database::IDatabaseConnection1* db,
        HeroClassCollection& rows, const EraCollection& targets) {
    HeroClassDiscoveryMinEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fec00
void ResolveReferences_HeroClassUnitReference(Database::IDatabaseConnection1* db,
        HeroClassCollection& rows, const UnitCollection& targets) {
    HeroClassUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fee80
void ResolveReferences_HeroClassProgressionHeroClassReference(Database::IDatabaseConnection1* db,
        HeroClassProgressionCollection& rows, const HeroClassCollection& targets) {
    HeroClassProgressionHeroClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ff040
void ResolveReferences_HeroClassUnitCommandHeroClassReference(Database::IDatabaseConnection1* db,
        HeroClassUnitCommandCollection& rows, const HeroClassCollection& targets) {
    HeroClassUnitCommandHeroClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ff050
void ResolveReferences_HeroClassUnitCommandUnitCommandReference(Database::IDatabaseConnection1* db,
        HeroClassUnitCommandCollection& rows, const UnitCommandCollection& targets) {
    HeroClassUnitCommandUnitCommandReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffb70
void ResolveReferences_ImprovementAdjacencyYieldChanges(Database::IDatabaseConnection1* db,
        ImprovementCollection& rows, const Improvement_AdjacencyCollection& targets) {
    ImprovementAdjacencyYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffb80
void ResolveReferences_ImprovementBonusYieldChanges(Database::IDatabaseConnection1* db,
        ImprovementCollection& rows, const Improvement_BonusYieldChangeCollection& targets) {
    ImprovementBonusYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffb90
void ResolveReferences_ImprovementInvalidAdjacentFeature(Database::IDatabaseConnection1* db,
        ImprovementCollection& rows, const Improvement_InvalidAdjacentFeatureCollection& targets) {
    ImprovementInvalidAdjacentFeaturePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffba0
void ResolveReferences_ImprovementPrereqCivicReference(Database::IDatabaseConnection1* db,
        ImprovementCollection& rows, const CivicCollection& targets) {
    ImprovementPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffbb0
void ResolveReferences_ImprovementPrereqTechReference(Database::IDatabaseConnection1* db,
        ImprovementCollection& rows, const TechnologyCollection& targets) {
    ImprovementPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffbc0
void ResolveReferences_ImprovementTourismCollection(Database::IDatabaseConnection1* db,
        ImprovementCollection& rows, const Improvement_TourismCollection& targets) {
    ImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffbd0
void ResolveReferences_ImprovementTraitReference(Database::IDatabaseConnection1* db,
        ImprovementCollection& rows, const TraitCollection& targets) {
    ImprovementTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffbe0
void ResolveReferences_ImprovementValidAdjacentResources(Database::IDatabaseConnection1* db,
        ImprovementCollection& rows, const Improvement_ValidAdjacentResourceCollection& targets) {
    ImprovementValidAdjacentResourcesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffbf0
void ResolveReferences_ImprovementValidAdjacentTerrains(Database::IDatabaseConnection1* db,
        ImprovementCollection& rows, const Improvement_ValidAdjacentTerrainCollection& targets) {
    ImprovementValidAdjacentTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc00
void ResolveReferences_ImprovementValidBuildUnits(Database::IDatabaseConnection1* db,
        ImprovementCollection& rows, const Improvement_ValidBuildUnitCollection& targets) {
    ImprovementValidBuildUnitsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc10
void ResolveReferences_ImprovementValidFeatures(Database::IDatabaseConnection1* db,
        ImprovementCollection& rows, const FeatureCollection& targets) {
    ImprovementValidFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc20
void ResolveReferences_ImprovementValidResources(Database::IDatabaseConnection1* db,
        ImprovementCollection& rows, const Improvement_ValidResourceCollection& targets) {
    ImprovementValidResourcesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc30
void ResolveReferences_ImprovementValidTerrains(Database::IDatabaseConnection1* db,
        ImprovementCollection& rows, const TerrainCollection& targets) {
    ImprovementValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc40
void ResolveReferences_ImprovementYieldChanges(Database::IDatabaseConnection1* db,
        ImprovementCollection& rows, const Improvement_YieldChangeCollection& targets) {
    ImprovementYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc50
void ResolveReferences_ImprovementYieldFromAppealReference(Database::IDatabaseConnection1* db,
        ImprovementCollection& rows, const YieldCollection& targets) {
    ImprovementYieldFromAppealReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffd60
void ResolveReferences_Improvement_AdjacencyYieldChangeReference(Database::IDatabaseConnection1* db,
        Improvement_AdjacencyCollection& rows, const Adjacency_YieldChangeCollection& targets) {
    Improvement_AdjacencyYieldChangeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffff0
void ResolveReferences_Improvement_BonusYieldChangeImprovementReference(Database::IDatabaseConnection1* db,
        Improvement_BonusYieldChangeCollection& rows, const ImprovementCollection& targets) {
    Improvement_BonusYieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200000
void ResolveReferences_Improvement_BonusYieldChangePrereqCivicReference(Database::IDatabaseConnection1* db,
        Improvement_BonusYieldChangeCollection& rows, const CivicCollection& targets) {
    Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200010
void ResolveReferences_Improvement_BonusYieldChangePrereqTechReference(Database::IDatabaseConnection1* db,
        Improvement_BonusYieldChangeCollection& rows, const TechnologyCollection& targets) {
    Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200020
void ResolveReferences_Improvement_BonusYieldChangeYieldReference(Database::IDatabaseConnection1* db,
        Improvement_BonusYieldChangeCollection& rows, const YieldCollection& targets) {
    Improvement_BonusYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200130
void ResolveReferences_Improvement_InvalidAdjacentFeatureFeatureReference(Database::IDatabaseConnection1* db,
        Improvement_InvalidAdjacentFeatureCollection& rows, const FeatureCollection& targets) {
    Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200140
void ResolveReferences_Improvement_InvalidAdjacentFeatureImprovementReference(Database::IDatabaseConnection1* db,
        Improvement_InvalidAdjacentFeatureCollection& rows, const ImprovementCollection& targets) {
    Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200510
void ResolveReferences_Improvement_TourismImprovementReference(Database::IDatabaseConnection1* db,
        Improvement_TourismCollection& rows, const ImprovementCollection& targets) {
    Improvement_TourismImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200520
void ResolveReferences_Improvement_TourismPrereqCivicReference(Database::IDatabaseConnection1* db,
        Improvement_TourismCollection& rows, const CivicCollection& targets) {
    Improvement_TourismPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200530
void ResolveReferences_Improvement_TourismPrereqTechReference(Database::IDatabaseConnection1* db,
        Improvement_TourismCollection& rows, const TechnologyCollection& targets) {
    Improvement_TourismPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200640
void ResolveReferences_Improvement_ValidAdjacentResourceImprovementReference(Database::IDatabaseConnection1* db,
        Improvement_ValidAdjacentResourceCollection& rows, const ImprovementCollection& targets) {
    Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200650
void ResolveReferences_Improvement_ValidAdjacentResourceResourceReference(Database::IDatabaseConnection1* db,
        Improvement_ValidAdjacentResourceCollection& rows, const ResourceCollection& targets) {
    Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200760
void ResolveReferences_Improvement_ValidAdjacentTerrainImprovementReference(Database::IDatabaseConnection1* db,
        Improvement_ValidAdjacentTerrainCollection& rows, const ImprovementCollection& targets) {
    Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200770
void ResolveReferences_Improvement_ValidAdjacentTerrainTerrainReference(Database::IDatabaseConnection1* db,
        Improvement_ValidAdjacentTerrainCollection& rows, const TerrainCollection& targets) {
    Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22008c0
void ResolveReferences_Improvement_ValidBuildUnitUnitReference(Database::IDatabaseConnection1* db,
        Improvement_ValidBuildUnitCollection& rows, const UnitCollection& targets) {
    Improvement_ValidBuildUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
