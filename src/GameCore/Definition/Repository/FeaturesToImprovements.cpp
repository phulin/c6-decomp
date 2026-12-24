#include "GameCore/Definition/Functions.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/ExcludedGreatPersonClass.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Feature_Floodplain.hpp"
#include "GameCore/Definition/Feature_FloodplainCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"
#include "GameCore/Definition/Feature_RemoveCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_RemoveFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature_RemoveYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "GameCore/Definition/Feature_UnitMovementCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definition/Feature_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/Feature_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Feature_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Flavor.hpp"
#include "GameCore/Definition/FlavorCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Definition/GameSpeedCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeedGameSpeedScalingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GameSpeedGameSpeedTurnCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GameSpeed_Duration.hpp"
#include "GameCore/Definition/GameSpeed_DurationCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "GameCore/Definition/GameSpeed_ScalingCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GameSpeed_Turn.hpp"
#include "GameCore/Definition/GameSpeed_TurnCollectionBuilder.hpp"
#include "GameCore/Definition/GameSpeed_TurnGameSpeedReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Definition/GoodyHutCollectionBuilder.hpp"
#include "GameCore/Definition/GoodyHutImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "GameCore/Definition/GoodyHutSubTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GoodyHutSubTypeGoodyHutCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GoodyHutSubType_XP2.hpp"
#include "GameCore/Definition/GoodyHutSubType_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/GossipCollectionBuilder.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Definition/GovernmentBonusNameCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentGovernmentSlotsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentPolicyToUnlockReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/GovernmentSlotCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentStartingGovernmentCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/GovernmentTierCollectionBuilder.hpp"
#include "GameCore/Definition/GovernmentTierGovernmentsOfTierPropertyBuilder.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Definition/Government_SlotCountCollectionBuilder.hpp"
#include "GameCore/Definition/Government_SlotCountGovernmentReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Government_SlotCountSlotReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Government_XP2.hpp"
#include "GameCore/Definition/Government_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorCannotAssignCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorModifiers.hpp"
#include "GameCore/Definition/GovernorModifiersCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GovernorPromotionCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "GameCore/Definition/GovernorPromotionConditionCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionGovernorCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionModifier.hpp"
#include "GameCore/Definition/GovernorPromotionModifierCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionPrereq.hpp"
#include "GameCore/Definition/GovernorPromotionPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionPrereqGovernorPromotionsPropertyBuilder.hpp"
#include "GameCore/Definition/GovernorPromotionSet.hpp"
#include "GameCore/Definition/GovernorPromotionSetCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorReplace.hpp"
#include "GameCore/Definition/GovernorReplaceBaseGovernorReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernorReplaceCollectionBuilder.hpp"
#include "GameCore/Definition/GovernorReplaceReplacementGovernorReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernorSecretSocietyCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Governor_XP2.hpp"
#include "GameCore/Definition/Governor_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/GreatPersonClassDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonClassExclusionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonClassPseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonClassUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualCollectionBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatPersonIndividualGreatWorkCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWorkEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkGreatPersonReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkGreatWorkObjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkModifier.hpp"
#include "GameCore/Definition/GreatWorkModifierCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkObjectTypeBuildingCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkObjectTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWorkObjectTypePseudoYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/GreatWorkSlotTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWorkYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "GameCore/Definition/GreatWork_ImprovementTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_MODE.hpp"
#include "GameCore/Definition/GreatWork_MODECollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "GameCore/Definition/GreatWork_ValidSubTypeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_ValidSubTypeObjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWork_ValidSubTypeSlotReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "GameCore/Definition/GreatWork_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/GreatWork_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/HappinessCollectionBuilder.hpp"
#include "GameCore/Definition/Happiness_XP1.hpp"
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
#include "GameCore/Definition/Improvement.hpp"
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
#include "GameCore/Definition/Improvement_Adjacency.hpp"
#include "GameCore/Definition/Improvement_AdjacencyCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_AdjacencyYieldChangeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangeImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_BonusYieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_MODECollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Improvement_TourismCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_TourismImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_TourismPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_TourismPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResourceCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrainCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnitCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.inl"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/StartingGovernment.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9550
void ResolveReferences_Feature_RemoveFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_RemoveCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    Feature_RemoveFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9560
void ResolveReferences_Feature_RemoveYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_RemoveCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Feature_RemoveYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9960
void ResolveReferences_Feature_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Feature_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9d00
void ResolveReferences_GameSpeedGameSpeedScalingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GameSpeedCollection & rows, const GameCore::Definition::GameSpeed_ScalingCollection & targets) {
    GameSpeedGameSpeedScalingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9d10
void ResolveReferences_GameSpeedGameSpeedTurnCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GameSpeedCollection & rows, const GameCore::Definition::GameSpeed_TurnCollection & targets) {
    GameSpeedGameSpeedTurnCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9fc0
void ResolveReferences_GameSpeed_ScalingGameSpeedDurationCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GameSpeed_ScalingCollection & rows, const GameCore::Definition::GameSpeed_DurationCollection & targets) {
    GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fa0d0
void ResolveReferences_GameSpeed_TurnGameSpeedReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GameSpeed_TurnCollection & rows, const GameCore::Definition::GameSpeedCollection & targets) {
    GameSpeed_TurnGameSpeedReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fa240
void ResolveReferences_GoodyHutImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GoodyHutCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    GoodyHutImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fa250
void ResolveReferences_GoodyHutSubTypeGoodyHutCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GoodyHutCollection & rows, const GameCore::Definition::GoodyHutSubTypeCollection & targets) {
    GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fae10
void ResolveReferences_GovernmentGovernmentSlotsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & rows, const GameCore::Definition::Government_SlotCountCollection & targets) {
    GovernmentGovernmentSlotsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fae20
void ResolveReferences_GovernmentPolicyToUnlockReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    GovernmentPolicyToUnlockReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fae30
void ResolveReferences_GovernmentPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    GovernmentPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fae40
void ResolveReferences_GovernmentStartingGovernmentCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentCollection & rows, const GameCore::Definition::StartingGovernmentCollection & targets) {
    GovernmentStartingGovernmentCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fb170
void ResolveReferences_GovernmentTierGovernmentsOfTier(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentTierCollection & rows, const GameCore::Definition::GovernmentCollection & targets) {
    GovernmentTierGovernmentsOfTierPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fb2c0
void ResolveReferences_Government_SlotCountGovernmentReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Government_SlotCountCollection & rows, const GameCore::Definition::GovernmentCollection & targets) {
    Government_SlotCountGovernmentReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fb2d0
void ResolveReferences_Government_SlotCountSlotReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Government_SlotCountCollection & rows, const GameCore::Definition::GovernmentSlotCollection & targets) {
    Government_SlotCountSlotReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fb720
void ResolveReferences_GovernorPromotionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorCollection & rows, const GameCore::Definition::GovernorPromotionCollection & targets) {
    GovernorPromotionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fb730
void ResolveReferences_GovernorSecretSocietyCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorCollection & rows, const GameCore::Definition::SecretSocietyCollection & targets) {
    GovernorSecretSocietyCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fbb00
void ResolveReferences_GovernorPromotionGovernorCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorPromotionCollection & rows, const GameCore::Definition::GovernorCollection & targets) {
    GovernorPromotionGovernorCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fbb10
void ResolveReferences_GovernorPromotionPrereqGovernorPromotions(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorPromotionCollection & rows, const GameCore::Definition::GovernorPromotionCollection & targets) {
    GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fbcc0
void ResolveReferences_GovernorPromotionConditionEarliestGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorPromotionConditionCollection & rows, const GameCore::Definition::EraCollection & targets) {
    GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fbdd0
void ResolveReferences_GovernorPromotionModifierGovernorPromotionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorPromotionModifierCollection & rows, const GameCore::Definition::GovernorPromotionCollection & targets) {
    GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc0e0
void ResolveReferences_GovernorReplaceBaseGovernorReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorReplaceCollection & rows, const GameCore::Definition::GovernorCollection & targets) {
    GovernorReplaceBaseGovernorReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc0f0
void ResolveReferences_GovernorReplaceReplacementGovernorReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorReplaceCollection & rows, const GameCore::Definition::GovernorCollection & targets) {
    GovernorReplaceReplacementGovernorReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc590
void ResolveReferences_GreatPersonClassDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    GreatPersonClassDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc5a0
void ResolveReferences_GreatPersonClassExclusionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & rows, const GameCore::Definition::ExcludedGreatPersonClassCollection & targets) {
    GreatPersonClassExclusionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc5b0
void ResolveReferences_GreatPersonClassPseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & rows, const GameCore::Definition::PseudoYieldCollection & targets) {
    GreatPersonClassPseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc5c0
void ResolveReferences_GreatPersonClassUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonClassCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    GreatPersonClassUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd3d0
void ResolveReferences_GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::GreatWorkObjectTypeCollection & targets) {
    GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd3e0
void ResolveReferences_GreatPersonIndividualActionRequiresCompletedDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd3f0
void ResolveReferences_GreatPersonIndividualActionRequiresMissingBuildingTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd400
void ResolveReferences_GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd410
void ResolveReferences_GreatPersonIndividualEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::EraCollection & targets) {
    GreatPersonIndividualEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd420
void ResolveReferences_GreatPersonIndividualGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd430
void ResolveReferences_GreatPersonIndividualGreatWorkCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & rows, const GameCore::Definition::GreatWorkCollection & targets) {
    GreatPersonIndividualGreatWorkCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd910
void ResolveReferences_GreatWorkBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    GreatWorkBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd920
void ResolveReferences_GreatWorkEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & rows, const GameCore::Definition::EraCollection & targets) {
    GreatWorkEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd930
void ResolveReferences_GreatWorkGreatPersonReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & rows, const GameCore::Definition::GreatPersonIndividualCollection & targets) {
    GreatWorkGreatPersonReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd940
void ResolveReferences_GreatWorkGreatWorkObjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & rows, const GameCore::Definition::GreatWorkObjectTypeCollection & targets) {
    GreatWorkGreatWorkObjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fd950
void ResolveReferences_GreatWorkYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & rows, const GameCore::Definition::GreatWork_YieldChangeCollection & targets) {
    GreatWorkYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fdc20
void ResolveReferences_GreatWorkObjectTypeBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkObjectTypeCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    GreatWorkObjectTypeBuildingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fdc30
void ResolveReferences_GreatWorkObjectTypePseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkObjectTypeCollection & rows, const GameCore::Definition::PseudoYieldCollection & targets) {
    GreatWorkObjectTypePseudoYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fe260
void ResolveReferences_GreatWork_ValidSubTypeObjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWork_ValidSubTypeCollection & rows, const GameCore::Definition::GreatWorkObjectTypeCollection & targets) {
    GreatWork_ValidSubTypeObjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fe270
void ResolveReferences_GreatWork_ValidSubTypeSlotReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWork_ValidSubTypeCollection & rows, const GameCore::Definition::GreatWorkSlotTypeCollection & targets) {
    GreatWork_ValidSubTypeSlotReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fe3a0
void ResolveReferences_GreatWork_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWork_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    GreatWork_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21febf0
void ResolveReferences_HeroClassDiscoveryMinEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassCollection & rows, const GameCore::Definition::EraCollection & targets) {
    HeroClassDiscoveryMinEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fec00
void ResolveReferences_HeroClassUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    HeroClassUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fee80
void ResolveReferences_HeroClassProgressionHeroClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassProgressionCollection & rows, const GameCore::Definition::HeroClassCollection & targets) {
    HeroClassProgressionHeroClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ff040
void ResolveReferences_HeroClassUnitCommandHeroClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassUnitCommandCollection & rows, const GameCore::Definition::HeroClassCollection & targets) {
    HeroClassUnitCommandHeroClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ff050
void ResolveReferences_HeroClassUnitCommandUnitCommandReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassUnitCommandCollection & rows, const GameCore::Definition::UnitCommandCollection & targets) {
    HeroClassUnitCommandUnitCommandReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffb70
void ResolveReferences_ImprovementAdjacencyYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_AdjacencyCollection & targets) {
    ImprovementAdjacencyYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffb80
void ResolveReferences_ImprovementBonusYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_BonusYieldChangeCollection & targets) {
    ImprovementBonusYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffb90
void ResolveReferences_ImprovementInvalidAdjacentFeature(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection & targets) {
    ImprovementInvalidAdjacentFeaturePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffba0
void ResolveReferences_ImprovementPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    ImprovementPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffbb0
void ResolveReferences_ImprovementPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    ImprovementPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffbc0
void ResolveReferences_ImprovementTourismCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_TourismCollection & targets) {
    ImprovementTourismCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffbd0
void ResolveReferences_ImprovementTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    ImprovementTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffbe0
void ResolveReferences_ImprovementValidAdjacentResources(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_ValidAdjacentResourceCollection & targets) {
    ImprovementValidAdjacentResourcesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffbf0
void ResolveReferences_ImprovementValidAdjacentTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & targets) {
    ImprovementValidAdjacentTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc00
void ResolveReferences_ImprovementValidBuildUnits(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_ValidBuildUnitCollection & targets) {
    ImprovementValidBuildUnitsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc10
void ResolveReferences_ImprovementValidFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    ImprovementValidFeaturesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc20
void ResolveReferences_ImprovementValidResources(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_ValidResourceCollection & targets) {
    ImprovementValidResourcesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc30
void ResolveReferences_ImprovementValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    ImprovementValidTerrainsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc40
void ResolveReferences_ImprovementYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::Improvement_YieldChangeCollection & targets) {
    ImprovementYieldChangesPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffc50
void ResolveReferences_ImprovementYieldFromAppealReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ImprovementCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    ImprovementYieldFromAppealReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffd60
void ResolveReferences_Improvement_AdjacencyYieldChangeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_AdjacencyCollection & rows, const GameCore::Definition::Adjacency_YieldChangeCollection & targets) {
    Improvement_AdjacencyYieldChangeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ffff0
void ResolveReferences_Improvement_BonusYieldChangeImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_BonusYieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200000
void ResolveReferences_Improvement_BonusYieldChangePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200010
void ResolveReferences_Improvement_BonusYieldChangePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200020
void ResolveReferences_Improvement_BonusYieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_BonusYieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Improvement_BonusYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200130
void ResolveReferences_Improvement_InvalidAdjacentFeatureFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200140
void ResolveReferences_Improvement_InvalidAdjacentFeatureImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_InvalidAdjacentFeatureCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200510
void ResolveReferences_Improvement_TourismImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_TourismCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_TourismImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200520
void ResolveReferences_Improvement_TourismPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_TourismCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Improvement_TourismPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200530
void ResolveReferences_Improvement_TourismPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_TourismCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Improvement_TourismPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200640
void ResolveReferences_Improvement_ValidAdjacentResourceImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentResourceCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200650
void ResolveReferences_Improvement_ValidAdjacentResourceResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentResourceCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200760
void ResolveReferences_Improvement_ValidAdjacentTerrainImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200770
void ResolveReferences_Improvement_ValidAdjacentTerrainTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22008c0
void ResolveReferences_Improvement_ValidBuildUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidBuildUnitCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    Improvement_ValidBuildUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
