#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Defeat.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentBonusName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PlotEvalCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SettlementPreference.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RockbandResult_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_War.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/DiscussionEmergency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceText.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.parts/NamedRiver.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.parts/NamedVolcano.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionEras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbilityPermanent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RockbandResult_XP2.parts/Unit_RockbandResult_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/VictoryRequirements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMDEffects.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/Agenda.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.parts/AiEvent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.parts/AiScoutUse.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.parts/AllowedMove.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.parts/Belief.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.parts/CivilizationLevel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.parts/CoastalLowland.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.parts/Difficulty.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.parts/GameSpeed.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.parts/Gossip.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.parts/GreatWorkSlotType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.parts/Happiness.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.parts/LoyaltyLevel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.parts/Map.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/Moment.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.parts/NamedRiver.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.parts/NamedVolcano.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PlotEvalCondition.parts/PlotEvalCondition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.parts/RealismSetting.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SettlementPreference.parts/SettlementPreference.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.parts/TargetType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.parts/TurnSegment.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.parts/UnitCommand.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RockbandResult_XP2.parts/Unit_RockbandResult_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/GameCore/Types/Functions.inl"

namespace GameCore::Types {

// Linux XP2 RVA 0x2951490
uint GetHash(GameCore::UnitTypes type) {
    return GetTypeHashT(Definitions::GetUnitDefinitions(), type);
}

// Linux XP2 RVA 0x29514b0
GameCore::UnitTypes GetIndex(GameCore::UnitTypes type) {
    return GetTypeIndexT(Definitions::GetUnitDefinitions(), type);
}

// Linux XP2 RVA 0x29514d0
const char * GetName(GameCore::UnitTypes type) {
    return GetTypeNameT(Definitions::GetUnitDefinitions(), type);
}

// Linux XP2 RVA 0x29514f0
const char * GetDisplayName(GameCore::UnitTypes type) {
    return GetTypeDisplayNameT(Definitions::GetUnitDefinitions(), type);
}

// Linux XP2 RVA 0x2951510
uint GetHash(GameCore::UnitAbilityTypes type) {
    return GetTypeHashT(Definitions::GetUnitAbilityDefinitions(), type);
}

// Linux XP2 RVA 0x2951530
GameCore::UnitAbilityTypes GetIndex(GameCore::UnitAbilityTypes type) {
    return GetTypeIndexT(Definitions::GetUnitAbilityDefinitions(), type);
}

// Linux XP2 RVA 0x2951550
const char * GetName(GameCore::UnitAbilityTypes type) {
    return GetTypeNameT(Definitions::GetUnitAbilityDefinitions(), type);
}

// Linux XP2 RVA 0x2951570
const char * GetDisplayName(GameCore::UnitAbilityTypes type) {
    return GetTypeDisplayNameT(Definitions::GetUnitAbilityDefinitions(), type);
}

// Linux XP2 RVA 0x2951590
uint GetHash(GameCore::BuildingTypes type) {
    return GetTypeHashT(Definitions::GetBuildingDefinitions(), type);
}

// Linux XP2 RVA 0x29515b0
GameCore::BuildingTypes GetIndex(GameCore::BuildingTypes type) {
    return GetTypeIndexT(Definitions::GetBuildingDefinitions(), type);
}

// Linux XP2 RVA 0x29515d0
const char * GetName(GameCore::BuildingTypes type) {
    return GetTypeNameT(Definitions::GetBuildingDefinitions(), type);
}

// Linux XP2 RVA 0x29515f0
const char * GetDisplayName(GameCore::BuildingTypes type) {
    return GetTypeDisplayNameT(Definitions::GetBuildingDefinitions(), type);
}

// Linux XP2 RVA 0x2951610
uint GetHash(GameCore::CivilizationTypes type) {
    return GetTypeHashT(Definitions::GetCivilizationDefinitions(), type);
}

// Linux XP2 RVA 0x2951630
GameCore::CivilizationTypes GetIndex(GameCore::CivilizationTypes type) {
    return GetTypeIndexT(Definitions::GetCivilizationDefinitions(), type);
}

// Linux XP2 RVA 0x2951650
const char * GetName(GameCore::CivilizationTypes type) {
    return GetTypeNameT(Definitions::GetCivilizationDefinitions(), type);
}

// Linux XP2 RVA 0x2951670
const char * GetDisplayName(GameCore::CivilizationTypes type) {
    return GetTypeDisplayNameT(Definitions::GetCivilizationDefinitions(), type);
}

// Linux XP2 RVA 0x2951690
uint GetHash(GameCore::CivilizationLevelTypes type) {
    return GetTypeHashT(Definitions::GetCivilizationLevelDefinitions(), type);
}

// Linux XP2 RVA 0x29516b0
GameCore::CivilizationLevelTypes GetIndex(GameCore::CivilizationLevelTypes type) {
    return GetTypeIndexT(Definitions::GetCivilizationLevelDefinitions(), type);
}

// Linux XP2 RVA 0x29516d0
const char * GetName(GameCore::CivilizationLevelTypes type) {
    return GetTypeNameT(Definitions::GetCivilizationLevelDefinitions(), type);
}

// Linux XP2 RVA 0x29516f0
const char * GetDisplayName(GameCore::CivilizationLevelTypes type) {
    return GetTypeNameT(Definitions::GetCivilizationLevelDefinitions(), type);
}

// Linux XP2 RVA 0x2951710
uint GetHash(GameCore::LeaderTypes type) {
    return GetTypeHashT(Definitions::GetLeaderDefinitions(), type);
}

// Linux XP2 RVA 0x2951730
GameCore::LeaderTypes GetIndex(GameCore::LeaderTypes type) {
    return GetTypeIndexT(Definitions::GetLeaderDefinitions(), type);
}

// Linux XP2 RVA 0x2951750
const char * GetName(GameCore::LeaderTypes type) {
    return GetTypeNameT(Definitions::GetLeaderDefinitions(), type);
}

// Linux XP2 RVA 0x2951770
const char * GetDisplayName(GameCore::LeaderTypes type) {
    return GetTypeDisplayNameT(Definitions::GetLeaderDefinitions(), type);
}

// Linux XP2 RVA 0x2951790
uint GetHash(GameCore::ImprovementTypes type) {
    return GetTypeHashT(Definitions::GetImprovementDefinitions(), type);
}

// Linux XP2 RVA 0x29517b0
GameCore::ImprovementTypes GetIndex(GameCore::ImprovementTypes type) {
    return GetTypeIndexT(Definitions::GetImprovementDefinitions(), type);
}

// Linux XP2 RVA 0x29517d0
const char * GetName(GameCore::ImprovementTypes type) {
    return GetTypeNameT(Definitions::GetImprovementDefinitions(), type);
}

// Linux XP2 RVA 0x29517f0
const char * GetDisplayName(GameCore::ImprovementTypes type) {
    return GetTypeDisplayNameT(Definitions::GetImprovementDefinitions(), type);
}

// Linux XP2 RVA 0x2951810
uint GetHash(GameCore::FeatureTypes type) {
    return GetTypeHashT(Definitions::GetFeatureDefinitions(), type);
}

// Linux XP2 RVA 0x2951830
GameCore::FeatureTypes GetIndex(GameCore::FeatureTypes type) {
    return GetTypeIndexT(Definitions::GetFeatureDefinitions(), type);
}

// Linux XP2 RVA 0x2951850
const char * GetName(GameCore::FeatureTypes type) {
    return GetTypeNameT(Definitions::GetFeatureDefinitions(), type);
}

// Linux XP2 RVA 0x2951870
const char * GetDisplayName(GameCore::FeatureTypes type) {
    return GetTypeDisplayNameT(Definitions::GetFeatureDefinitions(), type);
}

// Linux XP2 RVA 0x2951890
uint GetHash(GameCore::ResourceTypes type) {
    return GetTypeHashT(Definitions::GetResourceDefinitions(), type);
}

// Linux XP2 RVA 0x29518b0
GameCore::ResourceTypes GetIndex(GameCore::ResourceTypes type) {
    return GetTypeIndexT(Definitions::GetResourceDefinitions(), type);
}

// Linux XP2 RVA 0x29518d0
const char * GetName(GameCore::ResourceTypes type) {
    return GetTypeNameT(Definitions::GetResourceDefinitions(), type);
}

// Linux XP2 RVA 0x29518f0
const char * GetDisplayName(GameCore::ResourceTypes type) {
    return GetTypeDisplayNameT(Definitions::GetResourceDefinitions(), type);
}

// Linux XP2 RVA 0x2951910
uint GetHash(GameCore::YieldTypes type) {
    return GetTypeHashT(Definitions::GetYieldDefinitions(), type);
}

// Linux XP2 RVA 0x2951930
GameCore::YieldTypes GetIndex(GameCore::YieldTypes type) {
    return GetTypeIndexT(Definitions::GetYieldDefinitions(), type);
}

// Linux XP2 RVA 0x2951950
const char * GetName(GameCore::YieldTypes type) {
    return GetTypeNameT(Definitions::GetYieldDefinitions(), type);
}

// Linux XP2 RVA 0x2951970
const char * GetDisplayName(GameCore::YieldTypes type) {
    return GetTypeDisplayNameT(Definitions::GetYieldDefinitions(), type);
}

// Linux XP2 RVA 0x2951990
uint GetHash(GameCore::PolicyTypes type) {
    return GetTypeHashT(Definitions::GetPolicyDefinitions(), type);
}

// Linux XP2 RVA 0x29519b0
GameCore::PolicyTypes GetIndex(GameCore::PolicyTypes type) {
    return GetTypeIndexT(Definitions::GetPolicyDefinitions(), type);
}

// Linux XP2 RVA 0x29519d0
const char * GetName(GameCore::PolicyTypes type) {
    return GetTypeNameT(Definitions::GetPolicyDefinitions(), type);
}

// Linux XP2 RVA 0x29519f0
const char * GetDisplayName(GameCore::PolicyTypes type) {
    return GetTypeDisplayNameT(Definitions::GetPolicyDefinitions(), type);
}

// Linux XP2 RVA 0x2951a10
uint GetHash(GameCore::DistrictTypes type) {
    return GetTypeHashT(Definitions::GetDistrictDefinitions(), type);
}

// Linux XP2 RVA 0x2951a30
GameCore::DistrictTypes GetIndex(GameCore::DistrictTypes type) {
    return GetTypeIndexT(Definitions::GetDistrictDefinitions(), type);
}

// Linux XP2 RVA 0x2951a50
const char * GetName(GameCore::DistrictTypes type) {
    return GetTypeNameT(Definitions::GetDistrictDefinitions(), type);
}

// Linux XP2 RVA 0x2951a70
const char * GetDisplayName(GameCore::DistrictTypes type) {
    return GetTypeDisplayNameT(Definitions::GetDistrictDefinitions(), type);
}

// Linux XP2 RVA 0x2951a90
uint GetHash(GameCore::TerrainTypes type) {
    return GetTypeHashT(Definitions::GetTerrainDefinitions(), type);
}

// Linux XP2 RVA 0x2951ab0
GameCore::TerrainTypes GetIndex(GameCore::TerrainTypes type) {
    return GetTypeIndexT(Definitions::GetTerrainDefinitions(), type);
}

// Linux XP2 RVA 0x2951ad0
const char * GetName(GameCore::TerrainTypes type) {
    return GetTypeNameT(Definitions::GetTerrainDefinitions(), type);
}

// Linux XP2 RVA 0x2951af0
const char * GetDisplayName(GameCore::TerrainTypes type) {
    return GetTypeDisplayNameT(Definitions::GetTerrainDefinitions(), type);
}

// Linux XP2 RVA 0x2951b10
uint GetHash(GameCore::TerrainClassTypes type) {
    return GetTypeHashT(Definitions::GetTerrainClassDefinitions(), type);
}

// Linux XP2 RVA 0x2951b30
GameCore::TerrainClassTypes GetIndex(GameCore::TerrainClassTypes type) {
    return GetTypeIndexT(Definitions::GetTerrainClassDefinitions(), type);
}

// Linux XP2 RVA 0x2951b50
const char * GetName(GameCore::TerrainClassTypes type) {
    return GetTypeNameT(Definitions::GetTerrainClassDefinitions(), type);
}

// Linux XP2 RVA 0x2951b70
const char * GetDisplayName(GameCore::TerrainClassTypes type) {
    return GetTypeDisplayNameT(Definitions::GetTerrainClassDefinitions(), type);
}

// Linux XP2 RVA 0x2951b90
uint GetHash(GameCore::EraTypes type) {
    return GetTypeHashT(Definitions::GetEraDefinitions(), type);
}

// Linux XP2 RVA 0x2951bb0
GameCore::EraTypes GetIndex(GameCore::EraTypes type) {
    return GetTypeIndexT(Definitions::GetEraDefinitions(), type);
}

// Linux XP2 RVA 0x2951bd0
const char * GetName(GameCore::EraTypes type) {
    return GetTypeNameT(Definitions::GetEraDefinitions(), type);
}

// Linux XP2 RVA 0x2951bf0
const char * GetDisplayName(GameCore::EraTypes type) {
    return GetTypeDisplayNameT(Definitions::GetEraDefinitions(), type);
}

// Linux XP2 RVA 0x2951c10
uint GetHash(GameCore::MapSizeTypes type) {
    return GetTypeHashT(Definitions::GetMapDefinitions(), type);
}

// Linux XP2 RVA 0x2951c30
GameCore::MapSizeTypes GetIndex(GameCore::MapSizeTypes type) {
    return GetTypeIndexT(Definitions::GetMapDefinitions(), type);
}

// Linux XP2 RVA 0x2951c50
const char * GetName(GameCore::MapSizeTypes type) {
    return GetTypeNameT(Definitions::GetMapDefinitions(), type);
}

// Linux XP2 RVA 0x2951c70
const char * GetDisplayName(GameCore::MapSizeTypes type) {
    return GetTypeDisplayNameT(Definitions::GetMapDefinitions(), type);
}

// Linux XP2 RVA 0x2951c90
uint GetHash(GameCore::ContinentTypes type) {
    return GetTypeHashT(Definitions::GetContinentDefinitions(), type);
}

// Linux XP2 RVA 0x2951cb0
GameCore::ContinentTypes GetIndex(GameCore::ContinentTypes type) {
    return GetTypeIndexT(Definitions::GetContinentDefinitions(), type);
}

// Linux XP2 RVA 0x2951cd0
const char * GetName(GameCore::ContinentTypes type) {
    return GetTypeNameT(Definitions::GetContinentDefinitions(), type);
}

// Linux XP2 RVA 0x2951cf0
const char * GetDisplayName(GameCore::ContinentTypes type) {
    return GetTypeDisplayDescriptionT(Definitions::GetContinentDefinitions(), type);
}

// Linux XP2 RVA 0x2951d10
uint GetHash(GameCore::GovernmentTypes type) {
    return GetTypeHashT(Definitions::GetGovernmentDefinitions(), type);
}

// Linux XP2 RVA 0x2951d30
GameCore::GovernmentTypes GetIndex(GameCore::GovernmentTypes type) {
    return GetTypeIndexT(Definitions::GetGovernmentDefinitions(), type);
}

// Linux XP2 RVA 0x2951d50
const char * GetName(GameCore::GovernmentTypes type) {
    return GetTypeNameT(Definitions::GetGovernmentDefinitions(), type);
}

// Linux XP2 RVA 0x2951d70
const char * GetDisplayName(GameCore::GovernmentTypes type) {
    return GetTypeDisplayNameT(Definitions::GetGovernmentDefinitions(), type);
}

// Linux XP2 RVA 0x2951d90
uint GetHash(GameCore::CivicTypes type) {
    return GetTypeHashT(Definitions::GetCivicDefinitions(), type);
}

// Linux XP2 RVA 0x2951db0
GameCore::CivicTypes GetIndex(GameCore::CivicTypes type) {
    return GetTypeIndexT(Definitions::GetCivicDefinitions(), type);
}

// Linux XP2 RVA 0x2951dd0
const char * GetName(GameCore::CivicTypes type) {
    return GetTypeNameT(Definitions::GetCivicDefinitions(), type);
}

// Linux XP2 RVA 0x2951df0
const char * GetDisplayName(GameCore::CivicTypes type) {
    return GetTypeDisplayNameT(Definitions::GetCivicDefinitions(), type);
}

// Linux XP2 RVA 0x2951e10
uint GetHash(GameCore::GameSpeedTypes type) {
    return GetTypeHashT(Definitions::GetGameSpeedDefinitions(), type);
}

// Linux XP2 RVA 0x2951e30
GameCore::GameSpeedTypes GetIndex(GameCore::GameSpeedTypes type) {
    return GetTypeIndexT(Definitions::GetGameSpeedDefinitions(), type);
}

// Linux XP2 RVA 0x2951e50
const char * GetName(GameCore::GameSpeedTypes type) {
    return GetTypeNameT(Definitions::GetGameSpeedDefinitions(), type);
}

// Linux XP2 RVA 0x2951e70
const char * GetDisplayName(GameCore::GameSpeedTypes type) {
    return GetTypeDisplayNameT(Definitions::GetGameSpeedDefinitions(), type);
}

// Linux XP2 RVA 0x2951e90
uint GetHash(GameCore::RouteTypes type) {
    return GetTypeHashT(Definitions::GetRouteDefinitions(), type);
}

// Linux XP2 RVA 0x2951eb0
GameCore::RouteTypes GetIndex(GameCore::RouteTypes type) {
    return GetTypeIndexT(Definitions::GetRouteDefinitions(), type);
}

// Linux XP2 RVA 0x2951ed0
const char * GetName(GameCore::RouteTypes type) {
    return GetTypeNameT(Definitions::GetRouteDefinitions(), type);
}

// Linux XP2 RVA 0x2951ef0
const char * GetDisplayName(GameCore::RouteTypes type) {
    return GetTypeDisplayNameT(Definitions::GetRouteDefinitions(), type);
}

// Linux XP2 RVA 0x2951f10
uint GetHash(GameCore::UnitPromotionTypes type) {
    return GetTypeHashT(Definitions::GetUnitPromotionDefinitions(), type);
}

// Linux XP2 RVA 0x2951f30
GameCore::UnitPromotionTypes GetIndex(GameCore::UnitPromotionTypes type) {
    return GetTypeIndexT(Definitions::GetUnitPromotionDefinitions(), type);
}

// Linux XP2 RVA 0x2951f50
const char * GetName(GameCore::UnitPromotionTypes type) {
    return GetTypeNameT(Definitions::GetUnitPromotionDefinitions(), type);
}

// Linux XP2 RVA 0x2951f70
const char * GetDisplayName(GameCore::UnitPromotionTypes type) {
    return GetTypeDisplayNameT(Definitions::GetUnitPromotionDefinitions(), type);
}

// Linux XP2 RVA 0x2951f90
uint GetHash(GameCore::GossipTypes type) {
    return GetTypeHashT(Definitions::GetGossipDefinitions(), type);
}

// Linux XP2 RVA 0x2951fb0
GameCore::GossipTypes GetIndex(GameCore::GossipTypes type) {
    return GetTypeIndexT(Definitions::GetGossipDefinitions(), type);
}

// Linux XP2 RVA 0x2951fd0
const char * GetName(GameCore::GossipTypes type) {
    return GetTypeNameT(Definitions::GetGossipDefinitions(), type);
}

// Linux XP2 RVA 0x2951ff0
const char * GetDisplayName(GameCore::GossipTypes type) {
    return GetTypeDisplayDescriptionT(Definitions::GetGossipDefinitions(), type);
}

// Linux XP2 RVA 0x2952010
uint GetHash(GameCore::MomentTypes type) {
    return GetTypeHashT(Definitions::GetMomentDefinitions(), type);
}

// Linux XP2 RVA 0x2952030
GameCore::MomentTypes GetIndex(GameCore::MomentTypes type) {
    return GetTypeIndexT(Definitions::GetMomentDefinitions(), type);
}

// Linux XP2 RVA 0x2952050
const char * GetName(GameCore::MomentTypes type) {
    return GetTypeNameT(Definitions::GetMomentDefinitions(), type);
}

// Linux XP2 RVA 0x2952070
const char * GetDisplayName(GameCore::MomentTypes type) {
    return GetTypeDisplayNameT(Definitions::GetMomentDefinitions(), type);
}

// Linux XP2 RVA 0x2956490
template std::uint32_t GetTypeHashT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::WMD>&, WMDTypes);
// Linux XP2 RVA 0x29564f0
template WMDTypes GetTypeIndexT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::WMD>&, WMDTypes);
// Linux XP2 RVA 0x2956550
template const char* GetTypeNameT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::WMD>&, WMDTypes);

// Linux XP2 RVA 0x2952090
uint GetHash(GameCore::WMDTypes type) {
    return GetTypeHashT(Definitions::GetWMDDefinitions(), type);
}

// Linux XP2 RVA 0x29520b0
GameCore::WMDTypes GetIndex(GameCore::WMDTypes type) {
    return GetTypeIndexT(Definitions::GetWMDDefinitions(), type);
}

// Linux XP2 RVA 0x29520d0
const char * GetName(GameCore::WMDTypes type) {
    return GetTypeNameT(Definitions::GetWMDDefinitions(), type);
}

// Linux XP2 RVA 0x29520f0
const char * GetDisplayName(GameCore::WMDTypes type) {
    return GetTypeDisplayNameT(Definitions::GetWMDDefinitions(), type);
}

// Linux XP2 RVA 0x2952110
uint GetHash(GameCore::AgendaTypes type) {
    return GetTypeHashT(Definitions::GetAgendaDefinitions(), type);
}

// Linux XP2 RVA 0x2952130
GameCore::AgendaTypes GetIndex(GameCore::AgendaTypes type) {
    return GetTypeIndexT(Definitions::GetAgendaDefinitions(), type);
}

// Linux XP2 RVA 0x2952150
const char * GetName(GameCore::AgendaTypes type) {
    return GetTypeNameT(Definitions::GetAgendaDefinitions(), type);
}

// Linux XP2 RVA 0x2952170
const char * GetDisplayName(GameCore::AgendaTypes type) {
    return GetTypeNameT(Definitions::GetAgendaDefinitions(), type);
}

// Linux XP2 RVA 0x2952190
uint GetHash(GameCore::HandicapTypes type) {
    return GetTypeHashT(Definitions::GetDifficultyDefinitions(), type);
}

// Linux XP2 RVA 0x29521b0
GameCore::HandicapTypes GetIndex(GameCore::HandicapTypes type) {
    return GetTypeIndexT(Definitions::GetDifficultyDefinitions(), type);
}

// Linux XP2 RVA 0x29521d0
const char * GetName(GameCore::HandicapTypes type) {
    return GetTypeNameT(Definitions::GetDifficultyDefinitions(), type);
}

// Linux XP2 RVA 0x29521f0
const char * GetDisplayName(GameCore::HandicapTypes type) {
    return GetTypeDisplayNameT(Definitions::GetDifficultyDefinitions(), type);
}

// Linux XP2 RVA 0x2952210
uint GetHash(GameCore::TechTypes type) {
    return GetTypeHashT(Definitions::GetTechnologyDefinitions(), type);
}

// Linux XP2 RVA 0x2952230
GameCore::TechTypes GetIndex(GameCore::TechTypes type) {
    return GetTypeIndexT(Definitions::GetTechnologyDefinitions(), type);
}

// Linux XP2 RVA 0x2952250
const char * GetName(GameCore::TechTypes type) {
    return GetTypeNameT(Definitions::GetTechnologyDefinitions(), type);
}

// Linux XP2 RVA 0x2952270
const char * GetDisplayName(GameCore::TechTypes type) {
    return GetTypeDisplayNameT(Definitions::GetTechnologyDefinitions(), type);
}

// Linux XP2 RVA 0x2952290
uint GetHash(GameCore::ReligionTypes type) {
    return GetTypeHashT(Definitions::GetReligionDefinitions(), type);
}

// Linux XP2 RVA 0x29522b0
GameCore::ReligionTypes GetIndex(GameCore::ReligionTypes type) {
    return GetTypeIndexT(Definitions::GetReligionDefinitions(), type);
}

// Linux XP2 RVA 0x29522d0
const char * GetName(GameCore::ReligionTypes type) {
    return GetTypeNameT(Definitions::GetReligionDefinitions(), type);
}

// Linux XP2 RVA 0x29522f0
const char * GetDisplayName(GameCore::ReligionTypes type) {
    return GetTypeDisplayNameT(Definitions::GetReligionDefinitions(), type);
}

// Linux XP2 RVA 0x2952310
uint GetHash(GameCore::BeliefTypes type) {
    return GetTypeHashT(Definitions::GetBeliefDefinitions(), type);
}

// Linux XP2 RVA 0x2952330
GameCore::BeliefTypes GetIndex(GameCore::BeliefTypes type) {
    return GetTypeIndexT(Definitions::GetBeliefDefinitions(), type);
}

// Linux XP2 RVA 0x2952350
const char * GetName(GameCore::BeliefTypes type) {
    return GetTypeNameT(Definitions::GetBeliefDefinitions(), type);
}

// Linux XP2 RVA 0x2952370
const char * GetDisplayName(GameCore::BeliefTypes type) {
    return GetTypeDisplayNameT(Definitions::GetBeliefDefinitions(), type);
}

// Linux XP2 RVA 0x2952390
uint GetHash(GameCore::AllianceTypes type) {
    return GetTypeHashT(Definitions::GetAllianceDefinitions(), type);
}

// Linux XP2 RVA 0x29523b0
GameCore::AllianceTypes GetIndex(GameCore::AllianceTypes type) {
    return GetTypeIndexT(Definitions::GetAllianceDefinitions(), type);
}

// Linux XP2 RVA 0x29523d0
const char * GetName(GameCore::AllianceTypes type) {
    return GetTypeNameT(Definitions::GetAllianceDefinitions(), type);
}

// Linux XP2 RVA 0x29523f0
const char * GetDisplayName(GameCore::AllianceTypes type) {
    return GetTypeDisplayNameT(Definitions::GetAllianceDefinitions(), type);
}

// Linux XP2 RVA 0x2952410
uint GetHash(GameCore::EmergencyTypes type) {
    return GetTypeHashT(Definitions::GetEmergencyAllianceDefinitions(), type);
}

// Linux XP2 RVA 0x2952430
GameCore::EmergencyTypes GetIndex(GameCore::EmergencyTypes type) {
    return GetTypeIndexT(Definitions::GetEmergencyAllianceDefinitions(), type);
}

// Linux XP2 RVA 0x2952450
const char * GetName(GameCore::EmergencyTypes type) {
    return GetTypeNameT(Definitions::GetEmergencyAllianceDefinitions(), type);
}

// Linux XP2 RVA 0x2952470
const char * GetDisplayName(GameCore::EmergencyTypes type) {
    return GetTypeDisplayNameT(Definitions::GetEmergencyAllianceDefinitions(), type);
}

// Linux XP2 RVA 0x2952490
uint GetHash(GameCore::AI::AiEvent type) {
    return GetTypeHashT(Definitions::GetAiEventDefinitions(), type);
}

// Linux XP2 RVA 0x29524b0
GameCore::AI::AiEvent GetIndex(GameCore::AI::AiEvent type) {
    return GetTypeIndexT(Definitions::GetAiEventDefinitions(), type);
}

// Linux XP2 RVA 0x29524d0
const char * GetName(GameCore::AI::AiEvent type) {
    return GetTypeNameT(Definitions::GetAiEventDefinitions(), type);
}

// Linux XP2 RVA 0x29524f0
const char * GetDisplayName(GameCore::AI::AiEvent type) {
    return GetTypeNameT(Definitions::GetAiEventDefinitions(), type);
}

// Linux XP2 RVA 0x2952510
uint GetHash(GameCore::AI::CitySiteConditions type) {
    return GetTypeHashT(Definitions::GetPlotEvalConditionDefinitions(), type);
}

// Linux XP2 RVA 0x2952530
GameCore::AI::CitySiteConditions GetIndex(GameCore::AI::CitySiteConditions type) {
    return GetTypeIndexT(Definitions::GetPlotEvalConditionDefinitions(), type);
}

// Linux XP2 RVA 0x2952550
const char * GetName(GameCore::AI::CitySiteConditions type) {
    return GetTypeNameT(Definitions::GetPlotEvalConditionDefinitions(), type);
}

// Linux XP2 RVA 0x2952570
const char * GetDisplayName(GameCore::AI::CitySiteConditions type) {
    return GetTypeNameT(Definitions::GetPlotEvalConditionDefinitions(), type);
}

// Linux XP2 RVA 0x2952590
uint GetHash(GameCore::AI::CitySettlementPreferences type) {
    return GetTypeHashT(Definitions::GetSettlementPreferenceDefinitions(), type);
}

// Linux XP2 RVA 0x29525b0
GameCore::AI::CitySettlementPreferences GetIndex(GameCore::AI::CitySettlementPreferences type) {
    return GetTypeIndexT(Definitions::GetSettlementPreferenceDefinitions(), type);
}

// Linux XP2 RVA 0x29525d0
const char * GetName(GameCore::AI::CitySettlementPreferences type) {
    return GetTypeNameT(Definitions::GetSettlementPreferenceDefinitions(), type);
}

// Linux XP2 RVA 0x29525f0
const char * GetDisplayName(GameCore::AI::CitySettlementPreferences type) {
    return GetTypeNameT(Definitions::GetSettlementPreferenceDefinitions(), type);
}

// Linux XP2 RVA 0x2952610
uint GetHash(GameCore::AI::AiScoutUseType type) {
    return GetTypeHashT(Definitions::GetAiScoutUseDefinitions(), type);
}

// Linux XP2 RVA 0x2952630
GameCore::AI::AiScoutUseType GetIndex(GameCore::AI::AiScoutUseType type) {
    return GetTypeIndexT(Definitions::GetAiScoutUseDefinitions(), type);
}

// Linux XP2 RVA 0x2952650
const char * GetName(GameCore::AI::AiScoutUseType type) {
    return GetTypeNameT(Definitions::GetAiScoutUseDefinitions(), type);
}

// Linux XP2 RVA 0x2952670
const char * GetDisplayName(GameCore::AI::AiScoutUseType type) {
    return GetTypeNameT(Definitions::GetAiScoutUseDefinitions(), type);
}

// Linux XP2 RVA 0x2952690
uint GetHash(GameCore::AI::AiTargetType type) {
    return GetTypeHashT(Definitions::GetTargetTypeDefinitions(), type);
}

// Linux XP2 RVA 0x29526b0
GameCore::AI::AiTargetType GetIndex(GameCore::AI::AiTargetType type) {
    return GetTypeIndexT(Definitions::GetTargetTypeDefinitions(), type);
}

// Linux XP2 RVA 0x29526d0
const char * GetName(GameCore::AI::AiTargetType type) {
    return GetTypeNameT(Definitions::GetTargetTypeDefinitions(), type);
}

// Linux XP2 RVA 0x29526f0
const char * GetDisplayName(GameCore::AI::AiTargetType type) {
    return GetTypeNameT(Definitions::GetTargetTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952710
uint GetHash(GameCore::AI::DiplomaticActions type) {
    return GetTypeHashT(Definitions::GetDiplomaticActionDefinitions(), type);
}

// Linux XP2 RVA 0x2952730
GameCore::AI::DiplomaticActions GetIndex(GameCore::AI::DiplomaticActions type) {
    return GetTypeIndexT(Definitions::GetDiplomaticActionDefinitions(), type);
}

// Linux XP2 RVA 0x2952750
const char * GetName(GameCore::AI::DiplomaticActions type) {
    return GetTypeNameT(Definitions::GetDiplomaticActionDefinitions(), type);
}

// Linux XP2 RVA 0x2952770
const char * GetDisplayName(GameCore::AI::DiplomaticActions type) {
    return GetTypeDisplayNameT(Definitions::GetDiplomaticActionDefinitions(), type);
}

// Linux XP2 RVA 0x2952790
uint GetHash(GameCore::AI::DiplomaticStates type) {
    return GetTypeHashT(Definitions::GetDiplomaticStateDefinitions(), type);
}

// Linux XP2 RVA 0x29527b0
GameCore::AI::DiplomaticStates GetIndex(GameCore::AI::DiplomaticStates type) {
    return GetTypeIndexT(Definitions::GetDiplomaticStateDefinitions(), type);
}

// Linux XP2 RVA 0x29527d0
const char * GetName(GameCore::AI::DiplomaticStates type) {
    return GetTypeNameT(Definitions::GetDiplomaticStateDefinitions(), type);
}

// Linux XP2 RVA 0x29527f0
const char * GetDisplayName(GameCore::AI::DiplomaticStates type) {
    return GetTypeDisplayNameT(Definitions::GetDiplomaticStateDefinitions(), type);
}

// Linux XP2 RVA 0x2952810
uint GetHash(GameCore::AI::MoveType type) {
    return GetTypeHashT(Definitions::GetAllowedMoveDefinitions(), type);
}

// Linux XP2 RVA 0x2952830
GameCore::AI::MoveType GetIndex(GameCore::AI::MoveType type) {
    return GetTypeIndexT(Definitions::GetAllowedMoveDefinitions(), type);
}

// Linux XP2 RVA 0x2952850
const char * GetName(GameCore::AI::MoveType type) {
    return GetTypeNameT(Definitions::GetAllowedMoveDefinitions(), type);
}

// Linux XP2 RVA 0x2952870
const char * GetDisplayName(GameCore::AI::MoveType type) {
    return GetTypeNameT(Definitions::GetAllowedMoveDefinitions(), type);
}

// Linux XP2 RVA 0x2952890
uint GetHash(GameCore::PseudoYieldTypes type) {
    return GetTypeHashT(Definitions::GetPseudoYieldDefinitions(), type);
}

// Linux XP2 RVA 0x29528b0
GameCore::PseudoYieldTypes GetIndex(GameCore::PseudoYieldTypes type) {
    return GetTypeIndexT(Definitions::GetPseudoYieldDefinitions(), type);
}

// Linux XP2 RVA 0x29528d0
const char * GetName(GameCore::PseudoYieldTypes type) {
    return GetTypeNameT(Definitions::GetPseudoYieldDefinitions(), type);
}

// Linux XP2 RVA 0x29528f0
const char * GetDisplayName(GameCore::PseudoYieldTypes type) {
    return GetTypeNameT(Definitions::GetPseudoYieldDefinitions(), type);
}

// Linux XP2 RVA 0x2952910
uint GetHash(GameCore::AI::BehaviorTree::NODE_TYPE type) {
    return GetTypeHashT(Definitions::GetNodeDefinitionDefinitions(), type);
}

// Linux XP2 RVA 0x2952930
GameCore::AI::BehaviorTree::NODE_TYPE GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE type) {
    return GetTypeIndexT(Definitions::GetNodeDefinitionDefinitions(), type);
}

// Linux XP2 RVA 0x2952950
const char * GetName(GameCore::AI::BehaviorTree::NODE_TYPE type) {
    return GetTypeNameT(Definitions::GetNodeDefinitionDefinitions(), type);
}

// Linux XP2 RVA 0x2952970
const char * GetDisplayName(GameCore::AI::BehaviorTree::NODE_TYPE type) {
    return GetTypeNameT(Definitions::GetNodeDefinitionDefinitions(), type);
}

// Linux XP2 RVA 0x2952990
uint GetHash(GameCore::GreatWorkTypes type) {
    return GetTypeHashT(Definitions::GetGreatWorkDefinitions(), type);
}

// Linux XP2 RVA 0x29529b0
GameCore::GreatWorkTypes GetIndex(GameCore::GreatWorkTypes type) {
    return GetTypeIndexT(Definitions::GetGreatWorkDefinitions(), type);
}

// Linux XP2 RVA 0x29529d0
const char * GetName(GameCore::GreatWorkTypes type) {
    return GetTypeNameT(Definitions::GetGreatWorkDefinitions(), type);
}

// Linux XP2 RVA 0x29529f0
const char * GetDisplayName(GameCore::GreatWorkTypes type) {
    return GetTypeDisplayNameT(Definitions::GetGreatWorkDefinitions(), type);
}

// Linux XP2 RVA 0x2952a10
uint GetHash(GameCore::GreatPersonIndividualTypes type) {
    return GetTypeHashT(Definitions::GetGreatPersonIndividualDefinitions(), type);
}

// Linux XP2 RVA 0x2952a30
GameCore::GreatPersonIndividualTypes GetIndex(GameCore::GreatPersonIndividualTypes type) {
    return GetTypeIndexT(Definitions::GetGreatPersonIndividualDefinitions(), type);
}

// Linux XP2 RVA 0x2952a50
const char * GetName(GameCore::GreatPersonIndividualTypes type) {
    return GetTypeNameT(Definitions::GetGreatPersonIndividualDefinitions(), type);
}

// Linux XP2 RVA 0x2952a70
const char * GetDisplayName(GameCore::GreatPersonIndividualTypes type) {
    return GetTypeDisplayNameT(Definitions::GetGreatPersonIndividualDefinitions(), type);
}

// Linux XP2 RVA 0x2952a90
uint GetHash(GameCore::ProjectTypes type) {
    return GetTypeHashT(Definitions::GetProjectDefinitions(), type);
}

// Linux XP2 RVA 0x2952ab0
GameCore::ProjectTypes GetIndex(GameCore::ProjectTypes type) {
    return GetTypeIndexT(Definitions::GetProjectDefinitions(), type);
}

// Linux XP2 RVA 0x2952ad0
const char * GetName(GameCore::ProjectTypes type) {
    return GetTypeNameT(Definitions::GetProjectDefinitions(), type);
}

// Linux XP2 RVA 0x2952af0
const char * GetDisplayName(GameCore::ProjectTypes type) {
    return GetTypeDisplayNameT(Definitions::GetProjectDefinitions(), type);
}

// Linux XP2 RVA 0x2952b10
uint GetHash(GameCore::DefeatTypes type) {
    return GetTypeHashT(Definitions::GetDefeatDefinitions(), type);
}

// Linux XP2 RVA 0x2952b30
GameCore::DefeatTypes GetIndex(GameCore::DefeatTypes type) {
    return GetTypeIndexT(Definitions::GetDefeatDefinitions(), type);
}

// Linux XP2 RVA 0x2952b50
const char * GetName(GameCore::DefeatTypes type) {
    return GetTypeNameT(Definitions::GetDefeatDefinitions(), type);
}

// Linux XP2 RVA 0x2952b70
const char * GetDisplayName(GameCore::DefeatTypes type) {
    return GetTypeDisplayNameT(Definitions::GetDefeatDefinitions(), type);
}

// Linux XP2 RVA 0x2952b90
uint GetHash(GameCore::VictoryTypes type) {
    return GetTypeHashT(Definitions::GetVictoryDefinitions(), type);
}

// Linux XP2 RVA 0x2952bb0
GameCore::VictoryTypes GetIndex(GameCore::VictoryTypes type) {
    return GetTypeIndexT(Definitions::GetVictoryDefinitions(), type);
}

// Linux XP2 RVA 0x2952bd0
const char * GetName(GameCore::VictoryTypes type) {
    return GetTypeNameT(Definitions::GetVictoryDefinitions(), type);
}

// Linux XP2 RVA 0x2952bf0
const char * GetDisplayName(GameCore::VictoryTypes type) {
    return GetTypeDisplayNameT(Definitions::GetVictoryDefinitions(), type);
}

// Linux XP2 RVA 0x2952c10
uint GetHash(GameCore::UnitOperationTypes type) {
    return GetTypeHashT(Definitions::GetUnitOperationDefinitions(), type);
}

// Linux XP2 RVA 0x2952c30
GameCore::UnitOperationTypes GetIndex(GameCore::UnitOperationTypes type) {
    return GetTypeIndexT(Definitions::GetUnitOperationDefinitions(), type);
}

// Linux XP2 RVA 0x2952c50
const char * GetName(GameCore::UnitOperationTypes type) {
    return GetTypeNameT(Definitions::GetUnitOperationDefinitions(), type);
}

// Linux XP2 RVA 0x2952c70
const char * GetDisplayName(GameCore::UnitOperationTypes type) {
    return GetTypeDisplayDescriptionT(Definitions::GetUnitOperationDefinitions(), type);
}

// Linux XP2 RVA 0x2952c90
uint GetHash(GameCore::GovernmentBonusTypes type) {
    return GetTypeHashT(Definitions::GetGovernmentBonusNameDefinitions(), type);
}

// Linux XP2 RVA 0x2952cb0
GameCore::GovernmentBonusTypes GetIndex(GameCore::GovernmentBonusTypes type) {
    return GetTypeIndexT(Definitions::GetGovernmentBonusNameDefinitions(), type);
}

// Linux XP2 RVA 0x2952cd0
const char * GetName(GameCore::GovernmentBonusTypes type) {
    return GetTypeNameT(Definitions::GetGovernmentBonusNameDefinitions(), type);
}

// Linux XP2 RVA 0x2952cf0
const char * GetDisplayName(GameCore::GovernmentBonusTypes type) {
    return GetTypeNameT(Definitions::GetGovernmentBonusNameDefinitions(), type);
}

// Linux XP2 RVA 0x2952d10
uint GetHash(GameCore::UnitCommandTypes type) {
    return GetTypeHashT(Definitions::GetUnitCommandDefinitions(), type);
}

// Linux XP2 RVA 0x2952d30
GameCore::UnitCommandTypes GetIndex(GameCore::UnitCommandTypes type) {
    return GetTypeIndexT(Definitions::GetUnitCommandDefinitions(), type);
}

// Linux XP2 RVA 0x2952d50
const char * GetName(GameCore::UnitCommandTypes type) {
    return GetTypeNameT(Definitions::GetUnitCommandDefinitions(), type);
}

// Linux XP2 RVA 0x2952d70
const char * GetDisplayName(GameCore::UnitCommandTypes type) {
    return GetTypeDisplayDescriptionT(Definitions::GetUnitCommandDefinitions(), type);
}

// Linux XP2 RVA 0x2952d90
uint GetHash(GameCore::GreatWorkSlotTypes type) {
    return GetTypeHashT(Definitions::GetGreatWorkSlotTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952db0
GameCore::GreatWorkSlotTypes GetIndex(GameCore::GreatWorkSlotTypes type) {
    return GetTypeIndexT(Definitions::GetGreatWorkSlotTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952dd0
const char * GetName(GameCore::GreatWorkSlotTypes type) {
    return GetTypeNameT(Definitions::GetGreatWorkSlotTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952df0
const char * GetDisplayName(GameCore::GreatWorkSlotTypes type) {
    return GetTypeNameT(Definitions::GetGreatWorkSlotTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952e10
uint GetHash(GameCore::GreatWorkObjectTypes type) {
    return GetTypeHashT(Definitions::GetGreatWorkObjectTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952e30
GameCore::GreatWorkObjectTypes GetIndex(GameCore::GreatWorkObjectTypes type) {
    return GetTypeIndexT(Definitions::GetGreatWorkObjectTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952e50
const char * GetName(GameCore::GreatWorkObjectTypes type) {
    return GetTypeNameT(Definitions::GetGreatWorkObjectTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952e70
const char * GetDisplayName(GameCore::GreatWorkObjectTypes type) {
    return GetTypeNameT(Definitions::GetGreatWorkObjectTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2952e90
uint GetHash(GameCore::QuestTypes type) {
    return GetTypeHashT(Definitions::GetQuestDefinitions(), type);
}

// Linux XP2 RVA 0x2952eb0
GameCore::QuestTypes GetIndex(GameCore::QuestTypes type) {
    return GetTypeIndexT(Definitions::GetQuestDefinitions(), type);
}

// Linux XP2 RVA 0x2952ed0
const char * GetName(GameCore::QuestTypes type) {
    return GetTypeNameT(Definitions::GetQuestDefinitions(), type);
}

// Linux XP2 RVA 0x2952ef0
const char * GetDisplayName(GameCore::QuestTypes type) {
    return GetTypeNameT(Definitions::GetQuestDefinitions(), type);
}

// Linux XP2 RVA 0x2952f10
uint GetHash(GameCore::WarTypes type) {
    return GetTypeHashT(Definitions::GetWarDefinitions(), type);
}

// Linux XP2 RVA 0x2952f30
GameCore::WarTypes GetIndex(GameCore::WarTypes type) {
    return GetTypeIndexT(Definitions::GetWarDefinitions(), type);
}

// Linux XP2 RVA 0x2952f50
const char * GetName(GameCore::WarTypes type) {
    return GetTypeNameT(Definitions::GetWarDefinitions(), type);
}

// Linux XP2 RVA 0x2952f70
const char * GetDisplayName(GameCore::WarTypes type) {
    return GetTypeNameT(Definitions::GetWarDefinitions(), type);
}

// Linux XP2 RVA 0x2952f90
uint GetHash(GameCore::TurnSegmentTypes type) {
    return GetTypeHashT(Definitions::GetTurnSegmentDefinitions(), type);
}

// Linux XP2 RVA 0x2952fb0
GameCore::TurnSegmentTypes GetIndex(GameCore::TurnSegmentTypes type) {
    return GetTypeIndexT(Definitions::GetTurnSegmentDefinitions(), type);
}

// Linux XP2 RVA 0x2952fd0
const char * GetName(GameCore::TurnSegmentTypes type) {
    return GetTypeNameT(Definitions::GetTurnSegmentDefinitions(), type);
}

// Linux XP2 RVA 0x2952ff0
const char * GetDisplayName(GameCore::TurnSegmentTypes type) {
    return GetTypeDisplayNameT(Definitions::GetTurnSegmentDefinitions(), type);
}

// Linux XP2 RVA 0x2953010
uint GetHash(GameCore::GovernorTypes type) {
    return GetTypeHashT(Definitions::GetGovernorDefinitions(), type);
}

// Linux XP2 RVA 0x2953030
GameCore::GovernorTypes GetIndex(GameCore::GovernorTypes type) {
    return GetTypeIndexT(Definitions::GetGovernorDefinitions(), type);
}

// Linux XP2 RVA 0x2953050
const char * GetName(GameCore::GovernorTypes type) {
    return GetTypeNameT(Definitions::GetGovernorDefinitions(), type);
}

// Linux XP2 RVA 0x2953070
const char * GetDisplayName(GameCore::GovernorTypes type) {
    return GetTypeDisplayNameT(Definitions::GetGovernorDefinitions(), type);
}

// Linux XP2 RVA 0x2953090
uint GetHash(GameCore::GovernorPromotionTypes type) {
    return GetTypeHashT(Definitions::GetGovernorPromotionDefinitions(), type);
}

// Linux XP2 RVA 0x29530b0
GameCore::GovernorPromotionTypes GetIndex(GameCore::GovernorPromotionTypes type) {
    return GetTypeIndexT(Definitions::GetGovernorPromotionDefinitions(), type);
}

// Linux XP2 RVA 0x29530d0
const char * GetName(GameCore::GovernorPromotionTypes type) {
    return GetTypeNameT(Definitions::GetGovernorPromotionDefinitions(), type);
}

// Linux XP2 RVA 0x29530f0
const char * GetDisplayName(GameCore::GovernorPromotionTypes type) {
    return GetTypeDisplayNameT(Definitions::GetGovernorPromotionDefinitions(), type);
}

// Linux XP2 RVA 0x2953110
uint GetHash(GameCore::HappinessTypes type) {
    return GetTypeHashT(Definitions::GetHappinessDefinitions(), type);
}

// Linux XP2 RVA 0x2953130
GameCore::HappinessTypes GetIndex(GameCore::HappinessTypes type) {
    return GetTypeIndexT(Definitions::GetHappinessDefinitions(), type);
}

// Linux XP2 RVA 0x2953150
const char * GetName(GameCore::HappinessTypes type) {
    return GetTypeNameT(Definitions::GetHappinessDefinitions(), type);
}

// Linux XP2 RVA 0x2953170
const char * GetDisplayName(GameCore::HappinessTypes type) {
    return GetTypeDisplayNameT(Definitions::GetHappinessDefinitions(), type);
}

// Linux XP2 RVA 0x2953190
uint GetHash(GameCore::CommemorationTypes type) {
    return GetTypeHashT(Definitions::GetCommemorationTypeDefinitions(), type);
}

// Linux XP2 RVA 0x29531b0
GameCore::CommemorationTypes GetIndex(GameCore::CommemorationTypes type) {
    return GetTypeIndexT(Definitions::GetCommemorationTypeDefinitions(), type);
}

// Linux XP2 RVA 0x29531d0
const char * GetName(GameCore::CommemorationTypes type) {
    return GetTypeNameT(Definitions::GetCommemorationTypeDefinitions(), type);
}

// Linux XP2 RVA 0x29531f0
const char * GetDisplayName(GameCore::CommemorationTypes type) {
    return GetTypeNameT(Definitions::GetCommemorationTypeDefinitions(), type);
}

// Linux XP2 RVA 0x2953210
uint GetHash(GameCore::LoyaltyLevels type) {
    return GetTypeHashT(Definitions::GetLoyaltyLevelDefinitions(), type);
}

// Linux XP2 RVA 0x2953230
GameCore::LoyaltyLevels GetIndex(GameCore::LoyaltyLevels type) {
    return GetTypeIndexT(Definitions::GetLoyaltyLevelDefinitions(), type);
}

// Linux XP2 RVA 0x2953250
const char * GetName(GameCore::LoyaltyLevels type) {
    return GetTypeNameT(Definitions::GetLoyaltyLevelDefinitions(), type);
}

// Linux XP2 RVA 0x2953270
const char * GetDisplayName(GameCore::LoyaltyLevels type) {
    return GetTypeDisplayNameT(Definitions::GetLoyaltyLevelDefinitions(), type);
}

// Linux XP2 RVA 0x2959c10
template std::uint32_t GetTypeHashT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::SecretSociety>&, SecretSocietyTypes);
// Linux XP2 RVA 0x2959c70
template SecretSocietyTypes GetTypeIndexT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::SecretSociety>&, SecretSocietyTypes);
// Linux XP2 RVA 0x2959cd0
template const char* GetTypeNameT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::SecretSociety>&, SecretSocietyTypes);

// Linux XP2 RVA 0x2953290
uint GetHash(GameCore::SecretSocietyTypes type) {
    return GetTypeHashT(Definitions::GetSecretSocietyDefinitions(), type);
}

// Linux XP2 RVA 0x29532b0
GameCore::SecretSocietyTypes GetIndex(GameCore::SecretSocietyTypes type) {
    return GetTypeIndexT(Definitions::GetSecretSocietyDefinitions(), type);
}

// Linux XP2 RVA 0x29532d0
const char * GetName(GameCore::SecretSocietyTypes type) {
    return GetTypeNameT(Definitions::GetSecretSocietyDefinitions(), type);
}

// Linux XP2 RVA 0x29532f0
const char * GetDisplayName(GameCore::SecretSocietyTypes type) {
    return GetTypeDisplayNameT(Definitions::GetSecretSocietyDefinitions(), type);
}

// Linux XP2 RVA 0x2959dd0
template std::uint32_t GetTypeHashT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::HeroClass>&, HeroClassTypes);
// Linux XP2 RVA 0x2959e30
template HeroClassTypes GetTypeIndexT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::HeroClass>&, HeroClassTypes);
// Linux XP2 RVA 0x2959e90
template const char* GetTypeNameT(
    const Definition::DefinitionCollectionWithTypeIndex<Definition::HeroClass>&, HeroClassTypes);

// Linux XP2 RVA 0x2953310
uint GetHash(GameCore::HeroClassTypes type) {
    return GetTypeHashT(Definitions::GetHeroClassDefinitions(), type);
}

// Linux XP2 RVA 0x2953350
const char * GetName(GameCore::HeroClassTypes type) {
    return GetTypeNameT(Definitions::GetHeroClassDefinitions(), type);
}

// Linux XP2 RVA 0x2953370
const char * GetDisplayName(GameCore::HeroClassTypes type) {
    return GetTypeDisplayNameT(Definitions::GetHeroClassDefinitions(), type);
}

// Linux XP2 RVA 0x2953390
uint GetHash(GameCore::RandomEventTypes type) {
    return GetTypeHashT(Definitions::GetRandomEventDefinitions(), type);
}

// Linux XP2 RVA 0x29533b0
GameCore::RandomEventTypes GetIndex(GameCore::RandomEventTypes type) {
    return GetTypeIndexT(Definitions::GetRandomEventDefinitions(), type);
}

// Linux XP2 RVA 0x29533d0
const char * GetName(GameCore::RandomEventTypes type) {
    return GetTypeNameT(Definitions::GetRandomEventDefinitions(), type);
}

// Linux XP2 RVA 0x29533f0
const char * GetDisplayName(GameCore::RandomEventTypes type) {
    return GetTypeDisplayNameT(Definitions::GetRandomEventDefinitions(), type);
}

// Linux XP2 RVA 0x2953410
uint GetHash(GameCore::NamedDesertTypes type) {
    return GetTypeHashT(Definitions::GetNamedDesertDefinitions(), type);
}

// Linux XP2 RVA 0x2953430
GameCore::NamedDesertTypes GetIndex(GameCore::NamedDesertTypes type) {
    return GetTypeIndexT(Definitions::GetNamedDesertDefinitions(), type);
}

// Linux XP2 RVA 0x2953450
const char * GetName(GameCore::NamedDesertTypes type) {
    return GetTypeNameT(Definitions::GetNamedDesertDefinitions(), type);
}

// Linux XP2 RVA 0x2953470
const char * GetDisplayName(GameCore::NamedDesertTypes type) {
    return GetTypeDisplayNameT(Definitions::GetNamedDesertDefinitions(), type);
}

// Linux XP2 RVA 0x2953490
uint GetHash(GameCore::NamedMountainTypes type) {
    return GetTypeHashT(Definitions::GetNamedMountainDefinitions(), type);
}

// Linux XP2 RVA 0x29534b0
GameCore::NamedMountainTypes GetIndex(GameCore::NamedMountainTypes type) {
    return GetTypeIndexT(Definitions::GetNamedMountainDefinitions(), type);
}

// Linux XP2 RVA 0x29534d0
const char * GetName(GameCore::NamedMountainTypes type) {
    return GetTypeNameT(Definitions::GetNamedMountainDefinitions(), type);
}

// Linux XP2 RVA 0x29534f0
const char * GetDisplayName(GameCore::NamedMountainTypes type) {
    return GetTypeDisplayNameT(Definitions::GetNamedMountainDefinitions(), type);
}

// Linux XP2 RVA 0x2953510
uint GetHash(GameCore::NamedRiverTypes type) {
    return GetTypeHashT(Definitions::GetNamedRiverDefinitions(), type);
}

// Linux XP2 RVA 0x2953530
GameCore::NamedRiverTypes GetIndex(GameCore::NamedRiverTypes type) {
    return GetTypeIndexT(Definitions::GetNamedRiverDefinitions(), type);
}

// Linux XP2 RVA 0x2953550
const char * GetName(GameCore::NamedRiverTypes type) {
    return GetTypeNameT(Definitions::GetNamedRiverDefinitions(), type);
}

// Linux XP2 RVA 0x2953570
const char * GetDisplayName(GameCore::NamedRiverTypes type) {
    return GetTypeDisplayNameT(Definitions::GetNamedRiverDefinitions(), type);
}

// Linux XP2 RVA 0x2953590
uint GetHash(GameCore::NamedVolcanoTypes type) {
    return GetTypeHashT(Definitions::GetNamedVolcanoDefinitions(), type);
}

// Linux XP2 RVA 0x29535b0
GameCore::NamedVolcanoTypes GetIndex(GameCore::NamedVolcanoTypes type) {
    return GetTypeIndexT(Definitions::GetNamedVolcanoDefinitions(), type);
}

// Linux XP2 RVA 0x29535d0
const char * GetName(GameCore::NamedVolcanoTypes type) {
    return GetTypeNameT(Definitions::GetNamedVolcanoDefinitions(), type);
}

// Linux XP2 RVA 0x29535f0
const char * GetDisplayName(GameCore::NamedVolcanoTypes type) {
    return GetTypeDisplayNameT(Definitions::GetNamedVolcanoDefinitions(), type);
}

// Linux XP2 RVA 0x2953610
uint GetHash(GameCore::RealismSettingTypes type) {
    return GetTypeHashT(Definitions::GetRealismSettingDefinitions(), type);
}

// Linux XP2 RVA 0x2953630
GameCore::RealismSettingTypes GetIndex(GameCore::RealismSettingTypes type) {
    return GetTypeIndexT(Definitions::GetRealismSettingDefinitions(), type);
}

// Linux XP2 RVA 0x2953650
const char * GetName(GameCore::RealismSettingTypes type) {
    return GetTypeNameT(Definitions::GetRealismSettingDefinitions(), type);
}

// Linux XP2 RVA 0x2953670
const char * GetDisplayName(GameCore::RealismSettingTypes type) {
    return GetTypeDisplayNameT(Definitions::GetRealismSettingDefinitions(), type);
}

// Linux XP2 RVA 0x2953690
uint GetHash(GameCore::ResolutionTypes type) {
    return GetTypeHashT(Definitions::GetResolutionDefinitions(), type);
}

// Linux XP2 RVA 0x29536b0
GameCore::ResolutionTypes GetIndex(GameCore::ResolutionTypes type) {
    return GetTypeIndexT(Definitions::GetResolutionDefinitions(), type);
}

// Linux XP2 RVA 0x29536d0
const char * GetName(GameCore::ResolutionTypes type) {
    return GetTypeNameT(Definitions::GetResolutionDefinitions(), type);
}

// Linux XP2 RVA 0x29536f0
const char * GetDisplayName(GameCore::ResolutionTypes type) {
    return GetTypeDisplayNameT(Definitions::GetResolutionDefinitions(), type);
}

// Linux XP2 RVA 0x2953710
uint GetHash(GameCore::DiscussionTypes type) {
    return GetTypeHashT(Definitions::GetDiscussionDefinitions(), type);
}

// Linux XP2 RVA 0x2953730
GameCore::DiscussionTypes GetIndex(GameCore::DiscussionTypes type) {
    return GetTypeIndexT(Definitions::GetDiscussionDefinitions(), type);
}

// Linux XP2 RVA 0x2953750
const char * GetName(GameCore::DiscussionTypes type) {
    return GetTypeNameT(Definitions::GetDiscussionDefinitions(), type);
}

// Linux XP2 RVA 0x2953770
const char * GetDisplayName(GameCore::DiscussionTypes type) {
    return GetTypeDisplayNameT(Definitions::GetDiscussionDefinitions(), type);
}

// Linux XP2 RVA 0x2953790
uint GetHash(GameCore::RockBandResultTypes type) {
    return GetTypeHashT(Definitions::GetUnit_RockbandResult_XP2Definitions(), type);
}

// Linux XP2 RVA 0x29537b0
GameCore::RockBandResultTypes GetIndex(GameCore::RockBandResultTypes type) {
    return GetTypeIndexT(Definitions::GetUnit_RockbandResult_XP2Definitions(), type);
}

// Linux XP2 RVA 0x29537d0
const char * GetName(GameCore::RockBandResultTypes type) {
    return GetTypeNameT(Definitions::GetUnit_RockbandResult_XP2Definitions(), type);
}

// Linux XP2 RVA 0x29537f0
const char * GetDisplayName(GameCore::RockBandResultTypes type) {
    return GetTypeDisplayNameT(Definitions::GetUnit_RockbandResult_XP2Definitions(), type);
}

// Linux XP2 RVA 0x2953810
uint GetHash(GameCore::GreatPersonClassTypes type) {
    return GetTypeHashT(Definitions::GetGreatPersonClassDefinitions(), type);
}

// Linux XP2 RVA 0x2953830
GameCore::GreatPersonClassTypes GetIndex(GameCore::GreatPersonClassTypes type) {
    return GetTypeIndexT(Definitions::GetGreatPersonClassDefinitions(), type);
}

// Linux XP2 RVA 0x2953850
const char * GetName(GameCore::GreatPersonClassTypes type) {
    return GetTypeNameT(Definitions::GetGreatPersonClassDefinitions(), type);
}

// Linux XP2 RVA 0x2953870
const char * GetDisplayName(GameCore::GreatPersonClassTypes type) {
    return GetTypeDisplayNameT(Definitions::GetGreatPersonClassDefinitions(), type);
}

// Linux XP2 RVA 0x2953890
uint GetHash(GameCore::UnitPromotionClassTypes type) {
    return GetTypeHashT(Definitions::GetUnitPromotionClassDefinitions(), type);
}

// Linux XP2 RVA 0x29538b0
GameCore::UnitPromotionClassTypes GetIndex(GameCore::UnitPromotionClassTypes type) {
    return GetTypeIndexT(Definitions::GetUnitPromotionClassDefinitions(), type);
}

// Linux XP2 RVA 0x29538d0
const char * GetName(GameCore::UnitPromotionClassTypes type) {
    return GetTypeNameT(Definitions::GetUnitPromotionClassDefinitions(), type);
}

// Linux XP2 RVA 0x29538f0
const char * GetDisplayName(GameCore::UnitPromotionClassTypes type) {
    return GetTypeDisplayNameT(Definitions::GetUnitPromotionClassDefinitions(), type);
}

// Linux XP2 RVA 0x2953910
uint GetHash(GameCore::MinorCivBonusTypes type) {
    return GetTypeHashT(Definitions::GetMinorCivBonusDefinitions(), type);
}

// Linux XP2 RVA 0x2953930
GameCore::MinorCivBonusTypes GetIndex(GameCore::MinorCivBonusTypes type) {
    return GetTypeIndexT(Definitions::GetMinorCivBonusDefinitions(), type);
}

// Linux XP2 RVA 0x2953950
const char * GetName(GameCore::MinorCivBonusTypes type) {
    return GetTypeNameT(Definitions::GetMinorCivBonusDefinitions(), type);
}

// Linux XP2 RVA 0x2953970
const char * GetDisplayName(GameCore::MinorCivBonusTypes type) {
    return GetTypeDisplayNameT(Definitions::GetMinorCivBonusDefinitions(), type);
}

// Linux XP2 RVA 0x2953990
uint GetHash(GameCore::DeforestationTypes type) {
    return GetTypeHashT(Definitions::GetDeforestationLevelDefinitions(), type);
}

// Linux XP2 RVA 0x29539b0
GameCore::DeforestationTypes GetIndex(GameCore::DeforestationTypes type) {
    return GetTypeIndexT(Definitions::GetDeforestationLevelDefinitions(), type);
}

// Linux XP2 RVA 0x29539d0
const char * GetName(GameCore::DeforestationTypes type) {
    return GetTypeNameT(Definitions::GetDeforestationLevelDefinitions(), type);
}

// Linux XP2 RVA 0x29539f0
const char * GetDisplayName(GameCore::DeforestationTypes type) {
    return GetTypeDisplayNameT(Definitions::GetDeforestationLevelDefinitions(), type);
}

// Linux XP2 RVA 0x2953a10
uint GetHash(GameCore::DeforestationEffectTypes type) {
    return GetTypeHashT(Definitions::GetDeforestationEffectDefinitions(), type);
}

// Linux XP2 RVA 0x2953a30
GameCore::DeforestationEffectTypes GetIndex(GameCore::DeforestationEffectTypes type) {
    return GetTypeIndexT(Definitions::GetDeforestationEffectDefinitions(), type);
}

// Linux XP2 RVA 0x2953a50
const char * GetName(GameCore::DeforestationEffectTypes type) {
    return GetTypeNameT(Definitions::GetDeforestationEffectDefinitions(), type);
}

// Linux XP2 RVA 0x2953a70
const char * GetDisplayName(GameCore::DeforestationEffectTypes type) {
    return GetTypeDisplayNameT(Definitions::GetDeforestationEffectDefinitions(), type);
}

// Linux XP2 RVA 0x2953a90
uint GetHash(GameCore::CoastalLowlandTypes type) {
    return GetTypeHashT(Definitions::GetCoastalLowlandDefinitions(), type);
}

// Linux XP2 RVA 0x2953ab0
GameCore::CoastalLowlandTypes GetIndex(GameCore::CoastalLowlandTypes type) {
    return GetTypeIndexT(Definitions::GetCoastalLowlandDefinitions(), type);
}

// Linux XP2 RVA 0x2953ad0
const char * GetName(GameCore::CoastalLowlandTypes type) {
    return GetTypeNameT(Definitions::GetCoastalLowlandDefinitions(), type);
}

// Linux XP2 RVA 0x2953af0
const char * GetDisplayName(GameCore::CoastalLowlandTypes type) {
    return GetTypeDisplayNameT(Definitions::GetCoastalLowlandDefinitions(), type);
}

} // namespace GameCore::Types
