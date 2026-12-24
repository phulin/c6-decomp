#include "GameCore/Definition/Functions.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "GameCore/Definition/AgendaPreferredLeader.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.inl"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"
#include "GameCore/Definition/Improvement_ValidFeatureCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeatureFeatureReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidFeaturePrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_ValidResourceCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidResourceImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidResourceResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_ValidTerrainTerrainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Improvement_YieldChangeCollectionBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldChangeImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritory.hpp"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritoryCollectionBuilder.hpp"
#include "GameCore/Definition/Kind.hpp"
#include "GameCore/Definition/KindCollectionBuilder.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/LeaderCivilizationCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/LeaderCollectionBuilder.hpp"
#include "GameCore/Definition/LeaderInheritLeaderReferencePropertyBuilder.hpp"
#include "GameCore/Definition/LeaderPreferredAgendaCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/LeaderReligionCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/LeaderTrait.hpp"
#include "GameCore/Definition/LeaderTraitCollectionBuilder.hpp"
#include "GameCore/Definition/LeaderTraitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Leader_XP2.hpp"
#include "GameCore/Definition/Leader_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definition/LoyaltyLevelCollectionBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"
#include "GameCore/Definition/MajorStartingUnitCollectionBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnitDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnitEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MajorStartingUnitUnitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/MapCollectionBuilder.hpp"
#include "GameCore/Definition/MapGreatPersonClassesReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MapTemperature.hpp"
#include "GameCore/Definition/MapTemperatureCollectionBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClass.hpp"
#include "GameCore/Definition/Map_GreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClassMapSizeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Map_XP2.hpp"
#include "GameCore/Definition/Map_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/MinorCivBonusCollectionBuilder.hpp"
#include "GameCore/Definition/Moment.hpp"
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
#include "GameCore/Definition/Month.hpp"
#include "GameCore/Definition/MonthCollectionBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingCollectionBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrictCollectionBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrictDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedDesert.hpp"
#include "GameCore/Definition/NamedDesertCivilization.hpp"
#include "GameCore/Definition/NamedDesertCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedDesertCivilizationNamedDesertReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedDesertCollectionBuilder.hpp"
#include "GameCore/Definition/NamedDesertDesertCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedLake.hpp"
#include "GameCore/Definition/NamedLakeCivilization.hpp"
#include "GameCore/Definition/NamedLakeCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedLakeCivilizationNamedLakeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedLakeCollectionBuilder.hpp"
#include "GameCore/Definition/NamedLakeLakeCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Definition/NamedMountainCivilization.hpp"
#include "GameCore/Definition/NamedMountainCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedMountainCivilizationNamedMountainReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedMountainCollectionBuilder.hpp"
#include "GameCore/Definition/NamedMountainMountainCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedOcean.hpp"
#include "GameCore/Definition/NamedOceanCivilization.hpp"
#include "GameCore/Definition/NamedOceanCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedOceanCivilizationNamedOceanReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedOceanCollectionBuilder.hpp"
#include "GameCore/Definition/NamedOceanOceanCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/NamedRiverCivilization.hpp"
#include "GameCore/Definition/NamedRiverCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedRiverCivilizationNamedRiverReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedRiverCollectionBuilder.hpp"
#include "GameCore/Definition/NamedRiverRiverCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedSea.hpp"
#include "GameCore/Definition/NamedSeaCivilization.hpp"
#include "GameCore/Definition/NamedSeaCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedSeaCivilizationNamedSeaReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedSeaCollectionBuilder.hpp"
#include "GameCore/Definition/NamedSeaSeaCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/NamedVolcanoCivilization.hpp"
#include "GameCore/Definition/NamedVolcanoCivilizationCollectionBuilder.hpp"
#include "GameCore/Definition/NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder.hpp"
#include "GameCore/Definition/NamedVolcanoCollectionBuilder.hpp"
#include "GameCore/Definition/NamedVolcanoVolcanoCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/NodeDefinitionCollectionBuilder.hpp"
#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Definition/NotificationCollectionBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicy.hpp"
#include "GameCore/Definition/ObsoletePolicyCollectionBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicyObsoletePolicyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicyPolicyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"
#include "GameCore/Definition/PlotEvalConditionCollectionBuilder.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/PolicyCollectionBuilder.hpp"
#include "GameCore/Definition/PolicyModifier.hpp"
#include "GameCore/Definition/PolicyModifierCollectionBuilder.hpp"
#include "GameCore/Definition/PolicyPolicyModifiersPropertyBuilder.hpp"
#include "GameCore/Definition/PolicyPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PolicyPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PolicySlotReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/Policy_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/Policy_XP1MaximumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Policy_XP1MinimumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/PrevailingWind.hpp"
#include "GameCore/Definition/PrevailingWindCollectionBuilder.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/ProjectAntecedantProjectCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectCollectionBuilder.hpp"
#include "GameCore/Definition/ProjectGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/ProjectPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqProjectCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectRequiredBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectVisualBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ProjectYieldConversionsCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "GameCore/Definition/Project_BuildingCostCollectionBuilder.hpp"
#include "GameCore/Definition/Project_BuildingCostConsumedBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_BuildingCostProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "GameCore/Definition/Project_GreatPersonPointCollectionBuilder.hpp"
#include "GameCore/Definition/Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_GreatPersonPointProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_MODE.hpp"
#include "GameCore/Definition/Project_MODECollectionBuilder.hpp"
#include "GameCore/Definition/Project_ResourceCost.hpp"
#include "GameCore/Definition/Project_ResourceCostCollectionBuilder.hpp"
#include "GameCore/Definition/Project_ResourceCostProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Definition/Project_XP1CollectionBuilder.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Definition/Project_XP2BuildingCostCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Project_XP2CreateBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP2EmergencyScoreCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_XP2RequiredBuildingReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.inl"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200b10
void ResolveReferences_Improvement_ValidFeatureFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidFeatureCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    Improvement_ValidFeatureFeatureReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200b20
void ResolveReferences_Improvement_ValidFeaturePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidFeatureCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200b30
void ResolveReferences_Improvement_ValidFeaturePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidFeatureCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Improvement_ValidFeaturePrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200c60
void ResolveReferences_Improvement_ValidResourceImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidResourceCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_ValidResourceImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200c70
void ResolveReferences_Improvement_ValidResourceResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidResourceCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Improvement_ValidResourceResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200ec0
void ResolveReferences_Improvement_ValidTerrainImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_ValidTerrainImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200ed0
void ResolveReferences_Improvement_ValidTerrainPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200ee0
void ResolveReferences_Improvement_ValidTerrainPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200ef0
void ResolveReferences_Improvement_ValidTerrainTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    Improvement_ValidTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201170
void ResolveReferences_Improvement_YieldChangeImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_YieldChangeCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_YieldChangeImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201180
void ResolveReferences_Improvement_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Improvement_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201660
void ResolveReferences_LeaderCivilizationCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    LeaderCivilizationCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201670
void ResolveReferences_LeaderInheritLeaderReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::LeaderCollection & targets) {
    LeaderInheritLeaderReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201680
void ResolveReferences_LeaderPreferredAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::AgendaPreferredLeaderCollection & targets) {
    LeaderPreferredAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201690
void ResolveReferences_LeaderReligionCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::ReligionCollection & targets) {
    LeaderReligionCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22016a0
void ResolveReferences_LeaderTraitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::LeaderCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    LeaderTraitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201e20
void ResolveReferences_MajorStartingUnitDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MajorStartingUnitCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    MajorStartingUnitDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201e30
void ResolveReferences_MajorStartingUnitEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MajorStartingUnitCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MajorStartingUnitEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2201e40
void ResolveReferences_MajorStartingUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MajorStartingUnitCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    MajorStartingUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22021e0
void ResolveReferences_MapGreatPersonClassesReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MapCollection & rows, const GameCore::Definition::Map_GreatPersonClassCollection & targets) {
    MapGreatPersonClassesReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2202590
void ResolveReferences_Map_GreatPersonClassGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Map_GreatPersonClassCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    Map_GreatPersonClassGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22025a0
void ResolveReferences_Map_GreatPersonClassMapSizeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Map_GreatPersonClassCollection & rows, const GameCore::Definition::MapCollection & targets) {
    Map_GreatPersonClassMapSizeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2202ff0
void ResolveReferences_MomentCommemorationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::CommemorationTypeCollection & targets) {
    MomentCommemorationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203000
void ResolveReferences_MomentMaximumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MomentMaximumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203010
void ResolveReferences_MomentMinimumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MomentMinimumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203020
void ResolveReferences_MomentObsoleteEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MomentObsoleteEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203600
void ResolveReferences_MutuallyExclusiveBuildingBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveBuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203610
void ResolveReferences_MutuallyExclusiveBuildingMutuallyExclusiveBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveBuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203720
void ResolveReferences_MutuallyExclusiveDistrictDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveDistrictCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    MutuallyExclusiveDistrictDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203730
void ResolveReferences_MutuallyExclusiveDistrictMutuallyExclusiveDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveDistrictCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203870
void ResolveReferences_NamedDesertDesertCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedDesertCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedDesertDesertCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203980
void ResolveReferences_NamedDesertCivilizationNamedDesertReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedDesertCivilizationCollection & rows, const GameCore::Definition::NamedDesertCollection & targets) {
    NamedDesertCivilizationNamedDesertReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203ac0
void ResolveReferences_NamedLakeLakeCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedLakeCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedLakeLakeCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203bd0
void ResolveReferences_NamedLakeCivilizationNamedLakeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedLakeCivilizationCollection & rows, const GameCore::Definition::NamedLakeCollection & targets) {
    NamedLakeCivilizationNamedLakeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203d10
void ResolveReferences_NamedMountainMountainCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedMountainCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedMountainMountainCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203e20
void ResolveReferences_NamedMountainCivilizationNamedMountainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedMountainCivilizationCollection & rows, const GameCore::Definition::NamedMountainCollection & targets) {
    NamedMountainCivilizationNamedMountainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203f60
void ResolveReferences_NamedOceanOceanCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedOceanCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedOceanOceanCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204070
void ResolveReferences_NamedOceanCivilizationNamedOceanReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedOceanCivilizationCollection & rows, const GameCore::Definition::NamedOceanCollection & targets) {
    NamedOceanCivilizationNamedOceanReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22041b0
void ResolveReferences_NamedRiverRiverCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedRiverCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedRiverRiverCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22042c0
void ResolveReferences_NamedRiverCivilizationNamedRiverReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedRiverCivilizationCollection & rows, const GameCore::Definition::NamedRiverCollection & targets) {
    NamedRiverCivilizationNamedRiverReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204400
void ResolveReferences_NamedSeaSeaCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedSeaCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedSeaSeaCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204510
void ResolveReferences_NamedSeaCivilizationNamedSeaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedSeaCivilizationCollection & rows, const GameCore::Definition::NamedSeaCollection & targets) {
    NamedSeaCivilizationNamedSeaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204650
void ResolveReferences_NamedVolcanoVolcanoCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedVolcanoCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedVolcanoVolcanoCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204760
void ResolveReferences_NamedVolcanoCivilizationNamedVolcanoReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedVolcanoCivilizationCollection & rows, const GameCore::Definition::NamedVolcanoCollection & targets) {
    NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205080
void ResolveReferences_ObsoletePolicyObsoletePolicyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ObsoletePolicyCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    ObsoletePolicyObsoletePolicyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205090
void ResolveReferences_ObsoletePolicyPolicyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ObsoletePolicyCollection & rows, const GameCore::Definition::PolicyCollection & targets) {
    ObsoletePolicyPolicyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22050a0
void ResolveReferences_ObsoletePolicyRequiresAvailableGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ObsoletePolicyCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22056f0
void ResolveReferences_PolicyPolicyModifiers(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::PolicyModifierCollection & targets) {
    PolicyPolicyModifiersPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205700
void ResolveReferences_PolicyPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    PolicyPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205710
void ResolveReferences_PolicyPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    PolicyPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205720
void ResolveReferences_PolicySlotReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::PolicyCollection & rows, const GameCore::Definition::GovernmentSlotCollection & targets) {
    PolicySlotReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205c50
void ResolveReferences_Policy_XP1MaximumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Policy_XP1Collection & rows, const GameCore::Definition::EraCollection & targets) {
    Policy_XP1MaximumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2205c60
void ResolveReferences_Policy_XP1MinimumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Policy_XP1Collection & rows, const GameCore::Definition::EraCollection & targets) {
    Policy_XP1MinimumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206660
void ResolveReferences_ProjectAntecedantProjectCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::ProjectPrereqCollection & targets) {
    ProjectAntecedantProjectCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206670
void ResolveReferences_ProjectGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::Project_GreatPersonPointCollection & targets) {
    ProjectGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206680
void ResolveReferences_ProjectPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    ProjectPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206690
void ResolveReferences_ProjectPrereqDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    ProjectPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066a0
void ResolveReferences_ProjectPrereqProjectCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::ProjectPrereqCollection & targets) {
    ProjectPrereqProjectCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066b0
void ResolveReferences_ProjectPrereqResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    ProjectPrereqResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066c0
void ResolveReferences_ProjectPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    ProjectPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066d0
void ResolveReferences_ProjectRequiredBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    ProjectRequiredBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066e0
void ResolveReferences_ProjectVisualBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    ProjectVisualBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066f0
void ResolveReferences_ProjectYieldConversionsCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::Project_YieldConversionCollection & targets) {
    ProjectYieldConversionsCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206980
void ResolveReferences_Project_BuildingCostConsumedBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_BuildingCostCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Project_BuildingCostConsumedBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206990
void ResolveReferences_Project_BuildingCostProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_BuildingCostCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_BuildingCostProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206b40
void ResolveReferences_Project_GreatPersonPointGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_GreatPersonPointCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    Project_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206b50
void ResolveReferences_Project_GreatPersonPointProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_GreatPersonPointCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_GreatPersonPointProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206ee0
void ResolveReferences_Project_ResourceCostProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_ResourceCostCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_ResourceCostProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206ef0
void ResolveReferences_Project_ResourceCostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_ResourceCostCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Project_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22073c0
void ResolveReferences_Project_XP2BuildingCostCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::Project_BuildingCostCollection & targets) {
    Project_XP2BuildingCostCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22073d0
void ResolveReferences_Project_XP2CreateBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Project_XP2CreateBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22073e0
void ResolveReferences_Project_XP2EmergencyScoreCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::EmergencyScoreSourceCollection & targets) {
    Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22073f0
void ResolveReferences_Project_XP2RequiredBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Project_XP2RequiredBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
