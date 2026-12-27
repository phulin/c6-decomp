#pragma once
#include "GameCore/AI/ActionEvalVector.hpp"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/ArmyKnowledge.hpp"
#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "GameCore/AI/BehaviorTree/ACTION_STATE.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Blackboard.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/NodeDefinition.hpp"
#include "GameCore/AI/BehaviorTree/StringTable.hpp"
#include "GameCore/AI/BeliefAnalysis.hpp"
#include "GameCore/AI/BoostManager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CityPlanner.hpp"
#include "GameCore/AI/CityPlotEvaluation.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "GameCore/AI/CityReligionAnalysis.hpp"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/Instance.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/CultureAi_GreatWorks.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/AI/DiplomaticPreference.hpp"
#include "GameCore/AI/DiplomaticState.hpp"
#include "GameCore/AI/DiplomaticTransition.hpp"
#include "GameCore/AI/DistrictDefenses.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/EspionageCityAnalysis.hpp"
#include "GameCore/AI/EspionageManager.hpp"
#include "GameCore/AI/ExplorationInfo.hpp"
#include "GameCore/AI/FlavorManager.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GovernorAnalysis.hpp"
#include "GameCore/AI/GovernorPromotionAnalysis.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/GreatWorkCollectionAnalysis.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/MayhemTracker.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/MilitaryDefense.hpp"
#include "GameCore/AI/Move.hpp"
#include "GameCore/AI/MoveList.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/AI/Operation/OperationTarget.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/PlayerKnowledge.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/ReligiousManager.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/AI/SiteEvaluationJob.hpp"
#include "GameCore/AI/StateVector.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/TargetList.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "GameCore/AI/Trade/City.hpp"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "GameCore/AI/Trade/Player.hpp"
#include "GameCore/AI/TradeItem.hpp"
#include "GameCore/AI/TradeKnowledge.hpp"
#include "GameCore/AI/TriggeredTransition.hpp"
#include "GameCore/AI/UnitEfficiencyInfo.hpp"
#include "GameCore/AI/UnitInfo.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/VictoryStrategy.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "GameCore/AgendaTypes.hpp"
#include "GameCore/AllianceTypes.hpp"
#include "GameCore/Barbarian/CampLocation.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Barbarian/UniqueUnitClaimData.hpp"
#include "GameCore/BeliefTypes.hpp"
#include "GameCore/BeliefYieldTypes.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/BuildingName.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Combat.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/DistrictBuildingProductionModifier.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/DynamicAdjacencyBonus.hpp"
#include "GameCore/City/FeatureOverride.hpp"
#include "GameCore/City/FreePowerSource.hpp"
#include "GameCore/City/GeneratedPowerSource.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/City/GreatWorkYieldModifier.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/HappinessModifiers.hpp"
#include "GameCore/City/ImprovementValidTerrain.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/PlayerIdentityPresence.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/City/ReligionInCity.hpp"
#include "GameCore/City/RequiredPowerSource.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/City/TemporaryPowerSource.hpp"
#include "GameCore/City/TerrainClassYieldImprovementModifiers.hpp"
#include "GameCore/City/TerrainModifiers.hpp"
#include "GameCore/City/TourismModifier.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/City/YieldChangeFromFeatures.hpp"
#include "GameCore/City/YieldPerTerrainType.hpp"
#include "GameCore/CityOperationTypes.hpp"
#include "GameCore/CityTransferTypes.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/CoastalLowlandTypes.hpp"
#include "GameCore/CommemorationTypes.hpp"
#include "GameCore/Congress/Discussion.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Congress/Resolution.hpp"
#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/Context/Achievements.hpp"
#include "GameCore/ContinentTypes.hpp"
#include "GameCore/DeforestationEffectTypes.hpp"
#include "GameCore/DeforestationTypes.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/DiplomaticSourceTypes.hpp"
#include "GameCore/DiplomaticVisibilitySources.hpp"
#include "GameCore/DiplomaticVisibilityTypes.hpp"
#include "GameCore/DiplomaticYieldSources.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/DiscussionTypes.hpp"
#include "GameCore/District/AdjacencyBonusMirror.hpp"
#include "GameCore/District/AppealYieldChange.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/Emergency/EmergencySignal.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/EmergencyTypes.hpp"
#include "GameCore/EndTurnBlockingTypes.hpp"
#include "GameCore/EraTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/FreeCities/Instance.hpp"
#include "GameCore/FreeCities/Manager.hpp"
#include "GameCore/FreePowerSourceTypes.hpp"
#include "GameCore/Game/ArchaeologicalRecord.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/CivicNode.hpp"
#include "GameCore/Game/Climate/CarbonSequestered.hpp"
#include "GameCore/Game/Climate/Drought.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Climate/OneOff.hpp"
#include "GameCore/Game/Climate/ResourceConsumed.hpp"
#include "GameCore/Game/Climate/Storm.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Economic/PlayerCorporation.hpp"
#include "GameCore/Game/Economic/PlayerIndustry.hpp"
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Fallout/NuclearReactors.hpp"
#include "GameCore/Game/Gossip/AgendaData.hpp"
#include "GameCore/Game/Gossip/AnarchyData.hpp"
#include "GameCore/Game/Gossip/ArtifactData.hpp"
#include "GameCore/Game/Gossip/CityBuildingData.hpp"
#include "GameCore/Game/Gossip/CityData.hpp"
#include "GameCore/Game/Gossip/CityDistrictData.hpp"
#include "GameCore/Game/Gossip/CityStateData.hpp"
#include "GameCore/Game/Gossip/ConquerCityData.hpp"
#include "GameCore/Game/Gossip/GovernmentData.hpp"
#include "GameCore/Game/Gossip/GreatPersonData.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Gossip/OccurrenceList.hpp"
#include "GameCore/Game/Gossip/OtherPlayerData.hpp"
#include "GameCore/Game/Gossip/PlayerBeliefData.hpp"
#include "GameCore/Game/Gossip/PlayerCivicData.hpp"
#include "GameCore/Game/Gossip/PlayerEraData.hpp"
#include "GameCore/Game/Gossip/PlayerFeatureData.hpp"
#include "GameCore/Game/Gossip/PlayerReligionData.hpp"
#include "GameCore/Game/Gossip/PlayerTechData.hpp"
#include "GameCore/Game/Gossip/PlotData.hpp"
#include "GameCore/Game/Gossip/PolicyData.hpp"
#include "GameCore/Game/Gossip/ProjectData.hpp"
#include "GameCore/Game/Gossip/RandomEventData.hpp"
#include "GameCore/Game/Gossip/RockConcertData.hpp"
#include "GameCore/Game/Gossip/SpyData.hpp"
#include "GameCore/Game/Gossip/StrategyData.hpp"
#include "GameCore/Game/Gossip/TurnVisibility.hpp"
#include "GameCore/Game/Gossip/UnitData.hpp"
#include "GameCore/Game/Gossip/UnitImprovementBuildingData.hpp"
#include "GameCore/Game/Gossip/UnitImprovementData.hpp"
#include "GameCore/Game/Gossip/UnitPromotionData.hpp"
#include "GameCore/Game/Gossip/WMDData.hpp"
#include "GameCore/Game/Gossip/WMDStrikeData.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/GreatWork.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/HistoricalEvent.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/ParkData.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/SecretSociety.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Game/TechNode.hpp"
#include "GameCore/Game/Techs.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/GameSummary/Repository.hpp"
#include "GameCore/GossipTypes.hpp"
#include "GameCore/GovernmentSlotTypes.hpp"
#include "GameCore/GovernmentTypes.hpp"
#include "GameCore/Governor/GrievenceScoreModifier.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/GovernorTypes.hpp"
#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "GameCore/GreatWorkListIndex.hpp"
#include "GameCore/GreatWorkObjectTypes.hpp"
#include "GameCore/GreatWorkSlotTypes.hpp"
#include "GameCore/GreatWorkTypes.hpp"
#include "GameCore/HandicapTypes.hpp"
#include "GameCore/HappinessTypes.hpp"
#include "GameCore/HeroClassTypes.hpp"
#include "GameCore/HiddenVisibilityTypes.hpp"
#include "GameCore/IdentityConversionOutcome.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/LoyaltyLevels.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Feature/Eruption.hpp"
#include "GameCore/Map/Feature/ExtraYield.hpp"
#include "GameCore/Map/Feature/FeatureYields.hpp"
#include "GameCore/Map/Feature/Ice.hpp"
#include "GameCore/Map/Feature/NaturalWonderVolcano.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/FeatureLayout.hpp"
#include "GameCore/Map/FeaturePlots.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/PlotVector.hpp"
#include "GameCore/Map/Region/Chokepoint.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/River/Flood.hpp"
#include "GameCore/Map/Terrain/CoastalLowland.hpp"
#include "GameCore/Map/Terrain/Desert.hpp"
#include "GameCore/Map/Terrain/MountainRange.hpp"
#include "GameCore/Map/Terrain/NamedTerritory.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/MapSizeTypes.hpp"
#include "GameCore/MilitaryFormationTypes.hpp"
#include "GameCore/MinorCivBonusTypes.hpp"
#include "GameCore/MomentDataTypes.hpp"
#include "GameCore/MomentTypes.hpp"
#include "GameCore/NamedDesertTypes.hpp"
#include "GameCore/NamedMountainTypes.hpp"
#include "GameCore/NamedRiverTypes.hpp"
#include "GameCore/NamedVolcanoTypes.hpp"
#include "GameCore/Notifications/Severity/Types.hpp"
#include "GameCore/Notifications/Types.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/OrderTypes.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Player/AdditionalPillaging.hpp"
#include "GameCore/Player/BannedDiploActionsSpecificCivilizations.hpp"
#include "GameCore/Player/BasePromotion.hpp"
#include "GameCore/Player/BeliefYield.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/BuildingFavor.hpp"
#include "GameCore/Player/CapturedSpy.hpp"
#include "GameCore/Player/CasusBelliData.hpp"
#include "GameCore/Player/ChopFeatureBehavior.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/CityResource.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/CityWithSources.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/CounterSpyYieldAward.hpp"
#include "GameCore/Player/CulturalIdentity.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/CultureBombTrigger.hpp"
#include "GameCore/Player/DiploActionPrereqOverride.hpp"
#include "GameCore/Player/DiploVisibilityAddition.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Player/DiplomaticCombatModifier.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameCore/Player/DiplomaticMovementModifier.hpp"
#include "GameCore/Player/DiplomaticYieldModifier.hpp"
#include "GameCore/Player/DistrictAndBuildingsCreateUnitWithAbilityByClass.hpp"
#include "GameCore/Player/DistrictCreateUnit.hpp"
#include "GameCore/Player/DistrictCreateYield.hpp"
#include "GameCore/Player/DistrictUnlockCivic.hpp"
#include "GameCore/Player/DistrictUnlockTech.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/FeatureUnlock.hpp"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/GreatPersonEarnedBoost.hpp"
#include "GameCore/Player/GreatWorkObjectTourismModifier.hpp"
#include "GameCore/Player/HeroClaimData.hpp"
#include "GameCore/Player/HeroDiscoveryWeightData.hpp"
#include "GameCore/Player/Heroes.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Player/MissionHistoryRecord.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/NotificationID.hpp"
#include "GameCore/Player/OffMapSpy.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PolicyFavor.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/ProposedPromotion.hpp"
#include "GameCore/Player/Quests.hpp"
#include "GameCore/Player/RandomPromotionSelection.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/ReligionBuildingYieldModifier.hpp"
#include "GameCore/Player/ResolutionEffectRefund.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/TargetCitySpyYieldPercent.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/TourismIntoFavor.hpp"
#include "GameCore/Player/TourismLocation.hpp"
#include "GameCore/Player/TouristCount.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/TreeManagement.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/PlunderTypes.hpp"
#include "GameCore/PolicyTypes.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "GameCore/PromiseTypes.hpp"
#include "GameCore/QuestTypes.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Quests/QuestData.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "GameCore/RelicSource.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/ResolutionTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/RockBandResultTypes.hpp"
#include "GameCore/RouteTypes.hpp"
#include "GameCore/SecretSocietyTypes.hpp"
#include "GameCore/Shared/GameSummaryRepository.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameCore/TerrainClassTypes.hpp"
#include "GameCore/TerrainTypes.hpp"
#include "GameCore/Trade/Graph.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/TurnSegmentTypes.hpp"
#include "GameCore/Tutorial/Instance.hpp"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/AttackRangeModifiers.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/EspionageBonus.hpp"
#include "GameCore/Unit/EspionageTimeReduction.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/HealthReligionModifiers.hpp"
#include "GameCore/Unit/Hero.hpp"
#include "GameCore/Unit/InitiationYieldPopulation.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameCore/Unit/Operations/OperationQueue.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Unit/SightModifiers.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "GameCore/UnitAITypes.hpp"
#include "GameCore/UnitAbilityTypes.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "GameCore/UnitAutomateTypes.hpp"
#include "GameCore/UnitOperationDirective.hpp"
#include "GameCore/UnitOperationTypes.hpp"
#include "GameCore/UnitPromotionClassTypes.hpp"
#include "GameCore/UnitPromotionTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/WMDTypes.hpp"
#include "GameCore/WarTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ModifierDefinitionReference.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "Localization/String.hpp"
#include "c6elems.hpp"
namespace Serialization { class IStream; class OStream; }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::ActionEvalVector&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::AiTarget&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::ArmyKnowledge&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::BarbarianKnowledge&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::BehaviorTree::ACTION_STATE&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::BehaviorTree::BehaviorTree&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::BehaviorTree::Blackboard&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::BehaviorTree::DecisionState&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::BehaviorTree::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::BehaviorTree::NodeDefinition&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::BehaviorTree::StringTable&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::BeliefAnalysis&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::BoostManager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::CityBuild&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::CityKnowledge&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::CityPlanner&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::CityPlotEvaluation&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::CityPlotReservationInfo&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::CityReligionAnalysis&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::CitySettleSiteEvaluation&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::CitySiteEvaluation&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::CivKnowledge&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::CivicAnalysis&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Control::Contract&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Control::ControlPriority&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Control::Factory&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Control::Handle&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Control::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Control::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::CultureAi&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::CultureAi_GreatWorks&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Diplomatic&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::DiplomaticActionHandler&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::DiplomaticActions&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::DiplomaticPreference&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::DiplomaticState&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::DiplomaticTransition&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::DistrictDefenses&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Economic&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Espionage&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::EspionageCityAnalysis&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::EspionageManager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::ExplorationInfo&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::FlavorManager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::GameModifierAnalysis&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::GlobalAi&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::GovernorAnalysis&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::GovernorPromotionAnalysis&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Governors&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::GrandStrategic&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::GreatWorkCollectionAnalysis&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Homeland&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::InfluenceMap&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::MayhemTracker&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Military&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::MilitaryDefense&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Move&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::MoveList&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Operation::Operation&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Operation::OperationDef&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Operation::OperationTarget&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Operation::OperationTeam&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Operation::TeamDefinition&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Operation::TeamRequirement&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Planning::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Planning::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::PlayerKnowledge&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::PlotEvaluation&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::PolicyAnalysis&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Religious&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::ReligiousManager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Research&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::ResolutionAnalysis&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::RockBandAnalysis&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::SiteEvaluationJob&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::StateVector&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Tactical&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::TargetList&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Targets&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::TechTreeAnalysis&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Trade::City&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Trade::CityTradeConnection&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::Trade::Player&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::TradeItem&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::TradeKnowledge&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::TriggeredTransition&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::UnitEfficiencyInfo&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::UnitInfo&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::UnitProduction&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::VictoryStrategy&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AI::WarKnowledge&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AgendaTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::AllianceTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Barbarian::CampLocation&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Barbarian::ClansManager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Barbarian::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Barbarian::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Barbarian::UniqueUnitClaimData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::BeliefTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::BeliefYieldTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::BuildingTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::BuildQueue&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::BuildingName&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::Buildings&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::Citizens&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::Combat&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::CulturalIdentity&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::Culture&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::DistrictBuildingProductionModifier&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::Districts&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::DynamicAdjacencyBonus&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::FeatureOverride&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::FreePowerSource&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::GeneratedPowerSource&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::Gold&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::GreatWorkSlot&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::GreatWorkYieldModifier&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::Growth&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::HappinessModifiers&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::ImprovementValidTerrain&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::PlayerIdentityPresence&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::Power&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::Religion&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::ReligionInCity&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::RequiredPowerSource&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::Resources&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::TemporaryPowerSource&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::TerrainClassYieldImprovementModifiers&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::TerrainModifiers&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::TourismModifier&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::Trade&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::YieldChangeFromFeatures&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::City::YieldPerTerrainType&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::CityOperationTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::CityTransferTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::CivicTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::CivilizationTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::CoastalLowlandTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::CommemorationTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Congress::Discussion&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Congress::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Congress::Resolution&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Congress::ResolutionTarget&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Context::Achievements&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::ContinentTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::DeforestationEffectTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::DeforestationTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Diplomacy::Deal::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::DiplomaticSourceTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::DiplomaticVisibilitySources&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::DiplomaticVisibilityTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::DiplomaticYieldSources&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::DirectionTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::DiscussionTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::District::AdjacencyBonusMirror&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::District::AppealYieldChange&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::District::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::DistrictTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::DomainTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Emergency::EmergencySignal&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Emergency::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Emergency::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::EmergencyTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::EndTurnBlockingTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::EraTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::FeatureTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::FixedPoint&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Formation::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::FreeCities::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::FreeCities::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::FreePowerSourceTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::ArchaeologicalRecord&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Archaeology&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::CivicNode&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Climate::CarbonSequestered&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Climate::Drought&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Climate::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Climate::OneOff&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Climate::ResourceConsumed&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Climate::Storm&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Culture&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::DiplomaticRelations&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Economic::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Economic::PlayerCorporation&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Economic::PlayerIndustry&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Economic::ResourceMonopolySummary&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Eras&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Fallout::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Fallout::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Fallout::NuclearReactors&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::AgendaData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::AnarchyData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::ArtifactData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::CityBuildingData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::CityData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::CityDistrictData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::CityStateData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::ConquerCityData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::GovernmentData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::GreatPersonData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::OccurrenceList&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::OtherPlayerData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlayerBeliefData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlayerCivicData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlayerEraData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlayerFeatureData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlayerReligionData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlayerTechData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlotData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::PolicyData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::ProjectData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::RandomEventData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::RockConcertData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::SpyData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::StrategyData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::TurnVisibility&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::UnitData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::UnitImprovementBuildingData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::UnitImprovementData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::UnitPromotionData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::WMDData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Gossip::WMDStrikeData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::GreatPeople&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::GreatWork&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::GrievanceLogItem&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::HeroesManager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::HistoricalEvent&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::History::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::History::Moment&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::NameManager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::NationalParks&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::ParkData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::RandomEvents&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Religion&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::ReligionData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::SecretSociety&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::SecretSocietyManager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Stats&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::TechNode&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::Techs&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Game::VictoryManager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::GameSummary::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::GameSummary::Repository&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::GossipTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::GovernmentSlotTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::GovernmentTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Governor::GrievenceScoreModifier&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Governor::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::GovernorTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::GreatPersonClassTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::GreatPersonIndividualTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::GreatWorkListIndex&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::GreatWorkObjectTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::GreatWorkSlotTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::GreatWorkTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::HandicapTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::HappinessTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::HeroClassTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::HiddenVisibilityTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::IdentityConversionOutcome&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::ImprovementTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::LoyaltyLevels&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Area::Container&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Area::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Continent::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Feature::Eruption&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Feature::ExtraYield&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Feature::FeatureYields&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Feature::Ice&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Feature::NaturalWonderVolcano&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Feature::Volcano&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::FeatureLayout&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::FeaturePlots&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Landmass::Container&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Landmass::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Player::Visibility::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Player::Visibility::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Player::Visibility::PlayerTypeCount&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Plot::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::PlotVector&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Region::Chokepoint&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Region::Container&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Region::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::River::Flood&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Terrain::CoastalLowland&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Terrain::Desert&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Terrain::MountainRange&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::Terrain::NamedTerritory&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Map::UnitContainer&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::MapSizeTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::MilitaryFormationTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::MinorCivBonusTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::MomentDataTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::MomentTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::NamedDesertTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::NamedMountainTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::NamedRiverTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::NamedVolcanoTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Notifications::Severity::Types&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Notifications::Types&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::ObjectPairing::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::OrderTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Pathfinder::ResultNode&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Pathfinder::ResultNodeArray&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::AdditionalPillaging&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::BannedDiploActionsSpecificCivilizations&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::BasePromotion&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::BeliefYield&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Bonuses&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::BuildingFavor&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::CapturedSpy&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::CasusBelliData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::ChopFeatureBehavior&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Cities&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::CityID&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::CityResource&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::CityWarWeariness&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::CityWithSources&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::ComponentID&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Congress&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::CounterSpyYieldAward&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::CulturalIdentity&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Culture&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::CultureBombTrigger&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::DiploActionPrereqOverride&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::DiploVisibilityAddition&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Diplomacy&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::DiplomacyBlackboard&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::DiplomaticCombatModifier&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::DiplomaticModifierTracker&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::DiplomaticMovementModifier&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::DiplomaticYieldModifier&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::DistrictCreateUnit&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::DistrictCreateYield&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::DistrictUnlockCivic&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::DistrictUnlockTech&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Districts&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Eras&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Espionage&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::FeatureUnlock&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Formations&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Goody_Hut&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::GovernmentSlot&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::GovernmentSlotReplacement&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::GovernmentTypeSlotModifier&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Governors&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::GreatPeoplePoints&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::GreatPersonEarnedBoost&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::GreatWorkObjectTourismModifier&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::HeroClaimData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::HeroDiscoveryWeightData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Heroes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Improvements&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::IncursionData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Influence&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::MessageData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::MissionHistoryRecord&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::NameManager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::NotificationID&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::OffMapSpy&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::OldPromiseData_Do_Not_Use&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::PolicyFavor&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::PromiseData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::ProposedPromotion&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Quests&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::RandomPromotionSelection&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Religion&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::ReligionBuildingYieldModifier&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::ResolutionEffectRefund&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Resources&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Stats&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::TargetCitySpyYieldPercent&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Techs&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::TourismIntoFavor&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::TourismLocation&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::TouristCount&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Trade&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Treasury&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::TreeManagement&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::UnitID&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::Units&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::WMDs&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::PlotCoord&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::PlunderTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::PolicyTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::ProjectTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::PromiseTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::QuestTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Quests::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Quests::QuestData&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Random&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::RandomEventTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::RelicSource&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::ReligionTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::ResolutionTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::ResourceTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::RockBandResultTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::RouteTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::SecretSocietyTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Shared::GameSummaryRepository&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::TechTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::TerrainClassTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::TerrainTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Trade::Graph&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Trade::Manager&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Trade::Route&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::TurnSegmentTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Tutorial::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::Archaeology&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::AttackRangeModifiers&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::CombatModifiers&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::Espionage&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::EspionageBonus&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::EspionageTimeReduction&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::Experience&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::GreatPerson&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::HealthModifiers&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::HealthReligionModifiers&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::Hero&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::InitiationYieldPopulation&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::MovementModifiers&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::Operations::OperationQueue&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::Religion&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::RockBand&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::Sight::PlotEntry&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::SightModifiers&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::Unit::Trade&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::UnitAITypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::UnitAbilityTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::UnitActivityTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::UnitAutomateTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::UnitOperationDirective&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::UnitOperationTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::UnitPromotionClassTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::UnitPromotionTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::UnitTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::WMDTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::WarTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameCore::YieldTypes&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameEffects::ArgumentDefinition&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameEffects::Instance&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameEffects::ModifierDefinitionReference&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameEffects::ModifierObjectReference&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameEffects::ModifierSystem&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, GameEffects::RequirementSystem&); }
namespace Serialization { Serialization::IStream& operator>>(Serialization::IStream&, Localization::String&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::ActionEvalVector&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::AiTarget&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::ArmyKnowledge&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::BarbarianKnowledge&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::BehaviorTree::ACTION_STATE&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::BehaviorTree::BehaviorTree&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::BehaviorTree::Blackboard&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::BehaviorTree::DecisionState&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::BehaviorTree::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::BehaviorTree::NodeDefinition&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::BehaviorTree::StringTable&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::BeliefAnalysis&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::BoostManager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::CityBuild&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::CityKnowledge&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::CityPlanner&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::CityPlotEvaluation&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::CityPlotReservationInfo&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::CityReligionAnalysis&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::CitySettleSiteEvaluation&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::CitySiteEvaluation&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::CivKnowledge&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::CivicAnalysis&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Control::Contract&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Control::ControlPriority&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Control::Factory&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Control::Handle&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Control::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Control::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::CultureAi&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::CultureAi_GreatWorks&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Diplomatic&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::DiplomaticActionHandler&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::DiplomaticActions&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::DiplomaticState&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::DiplomaticTransition&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::DistrictDefenses&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Economic&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Espionage&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::EspionageCityAnalysis&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::EspionageManager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::ExplorationInfo&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::FlavorManager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::GameModifierAnalysis&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::GlobalAi&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::GovernorAnalysis&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::GovernorPromotionAnalysis&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Governors&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::GrandStrategic&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::GreatWorkCollectionAnalysis&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Homeland&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::InfluenceMap&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::MayhemTracker&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Military&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::MilitaryDefense&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Move&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::MoveList&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Operation::Operation&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Operation::OperationDef&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Operation::OperationTarget&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Operation::OperationTeam&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Operation::TeamDefinition&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Operation::TeamRequirement&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Planning::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Planning::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::PlayerKnowledge&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::PlotEvaluation&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::PolicyAnalysis&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Religious&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::ReligiousManager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Research&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::ResolutionAnalysis&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::RockBandAnalysis&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::SiteEvaluationJob&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::StateVector&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Tactical&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::TargetList&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Targets&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::TechTreeAnalysis&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Trade::City&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Trade::CityTradeConnection&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::Trade::Player&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::TradeItem&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::TradeKnowledge&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::TriggeredTransition&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::UnitEfficiencyInfo&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::UnitInfo&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::UnitProduction&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::VictoryStrategy&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AI::WarKnowledge&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AgendaTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::AllianceTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Barbarian::CampLocation&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Barbarian::ClansManager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Barbarian::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Barbarian::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Barbarian::UniqueUnitClaimData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::BeliefTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::BeliefYieldTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::BuildingTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::BuildQueue&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::BuildingName&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::Buildings&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::Citizens&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::Combat&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::CulturalIdentity&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::Culture&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::DistrictBuildingProductionModifier&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::Districts&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::DynamicAdjacencyBonus&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::FeatureOverride&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::FreePowerSource&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::GeneratedPowerSource&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::Gold&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::GreatWorkSlot&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::GreatWorkYieldModifier&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::Growth&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::HappinessModifiers&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::ImprovementValidTerrain&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::PlayerIdentityPresence&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::Power&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::Religion&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::ReligionInCity&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::RequiredPowerSource&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::Resources&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::TemporaryPowerSource&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::TerrainClassYieldImprovementModifiers&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::TerrainModifiers&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::TourismModifier&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::Trade&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::YieldChangeFromFeatures&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::City::YieldPerTerrainType&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::CityOperationTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::CityTransferTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::CivicTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::CivilizationTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::CoastalLowlandTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::CommemorationTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Congress::Discussion&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Congress::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Congress::Resolution&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Congress::ResolutionTarget&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Context::Achievements&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::ContinentTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::DeforestationEffectTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::DeforestationTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Diplomacy::Deal::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::DiplomaticSourceTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::DiplomaticVisibilitySources&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::DiplomaticVisibilityTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::DiplomaticYieldSources&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::DirectionTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::DiscussionTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::District::AdjacencyBonusMirror&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::District::AppealYieldChange&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::District::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::DistrictTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::DomainTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Emergency::EmergencySignal&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Emergency::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Emergency::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::EmergencyTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::EndTurnBlockingTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::EraTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::FeatureTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::FixedPoint&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Formation::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::FreeCities::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::FreeCities::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::FreePowerSourceTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::ArchaeologicalRecord&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Archaeology&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::CivicNode&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Climate::CarbonSequestered&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Climate::Drought&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Climate::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Climate::OneOff&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Climate::ResourceConsumed&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Climate::Storm&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Culture&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::DiplomaticRelations&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Economic::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Economic::PlayerCorporation&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Economic::PlayerIndustry&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Economic::ResourceMonopolySummary&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Eras&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Fallout::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Fallout::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Fallout::NuclearReactors&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::AgendaData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::AnarchyData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::ArtifactData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::CityBuildingData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::CityData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::CityDistrictData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::CityStateData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::ConquerCityData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::GovernmentData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::GreatPersonData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::OccurrenceList&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::OtherPlayerData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::PlayerBeliefData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::PlayerCivicData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::PlayerEraData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::PlayerFeatureData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::PlayerReligionData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::PlayerTechData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::PlotData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::PolicyData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::ProjectData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::RandomEventData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::RockConcertData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::SpyData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::StrategyData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::TurnVisibility&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::UnitData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::UnitImprovementBuildingData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::UnitImprovementData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::UnitPromotionData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::WMDData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Gossip::WMDStrikeData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::GreatPeople&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::GreatWork&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::GrievanceLogItem&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::HeroesManager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::HistoricalEvent&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::History::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::History::Moment&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::NameManager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::NationalParks&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::ParkData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::RandomEvents&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Religion&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::ReligionData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::SecretSociety&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::SecretSocietyManager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Stats&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::TechNode&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::Techs&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Game::VictoryManager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::GameSummary::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::GameSummary::Repository&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::GossipTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::GovernmentSlotTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::GovernmentTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Governor::GrievenceScoreModifier&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Governor::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::GovernorTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::GreatPersonClassTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::GreatPersonIndividualTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::GreatWorkListIndex&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::GreatWorkObjectTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::GreatWorkSlotTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::GreatWorkTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::HandicapTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::HappinessTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::HeroClassTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::HiddenVisibilityTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::IdentityConversionOutcome&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::ImprovementTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::LoyaltyLevels&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Area::Container&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Area::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Continent::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Feature::Eruption&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Feature::Ice&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Feature::NaturalWonderVolcano&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Feature::Volcano&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::FeatureLayout&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::FeaturePlots&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Landmass::Container&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Landmass::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Player::Visibility::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Player::Visibility::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Player::Visibility::PlayerTypeCount&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Plot::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::PlotVector&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Region::Chokepoint&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Region::Container&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Region::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::River::Flood&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Terrain::CoastalLowland&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Terrain::Desert&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Terrain::MountainRange&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::Terrain::NamedTerritory&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Map::UnitContainer&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::MapSizeTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::MilitaryFormationTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::MinorCivBonusTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::MomentDataTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::MomentTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::NamedDesertTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::NamedMountainTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::NamedRiverTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::NamedVolcanoTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Notifications::Severity::Types&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Notifications::Types&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::ObjectPairing::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::OrderTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Pathfinder::ResultNode&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Pathfinder::ResultNodeArray&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::AdditionalPillaging&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::BannedDiploActionsSpecificCivilizations&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::BasePromotion&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::BeliefYield&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Bonuses&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::BuildingFavor&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::CapturedSpy&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::CasusBelliData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::ChopFeatureBehavior&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Cities&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::CityID&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::CityResource&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::CityWarWeariness&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::CityWithSources&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::ComponentID&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Congress&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::CounterSpyYieldAward&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::CulturalIdentity&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Culture&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::CultureBombTrigger&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::DiploActionPrereqOverride&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::DiploVisibilityAddition&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Diplomacy&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::DiplomacyBlackboard&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::DiplomaticCombatModifier&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::DiplomaticModifierTracker&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::DiplomaticMovementModifier&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::DiplomaticYieldModifier&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::DistrictCreateUnit&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::DistrictCreateYield&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::DistrictUnlockCivic&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::DistrictUnlockTech&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Districts&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Eras&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Espionage&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::FeatureUnlock&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Formations&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Goody_Hut&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::GovernmentSlot&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::GovernmentSlotReplacement&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::GovernmentTypeSlotModifier&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Governors&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::GreatPeoplePoints&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::GreatPersonEarnedBoost&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::GreatWorkObjectTourismModifier&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::HeroClaimData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::HeroDiscoveryWeightData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Heroes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Improvements&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::IncursionData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Influence&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::MessageData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::MissionHistoryRecord&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::NameManager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::NotificationID&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::OffMapSpy&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::OldPromiseData_Do_Not_Use&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::PolicyFavor&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::PromiseData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::ProposedPromotion&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Quests&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::RandomPromotionSelection&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Religion&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::ReligionBuildingYieldModifier&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::ResolutionEffectRefund&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Resources&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Stats&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::TargetCitySpyYieldPercent&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Techs&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::TourismIntoFavor&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::TourismLocation&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::TouristCount&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Trade&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Treasury&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::UnitID&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::Units&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::WMDs&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::PlotCoord&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::PlunderTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::PolicyTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::ProjectTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::PromiseTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::QuestTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Quests::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Quests::QuestData&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Random&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::RandomEventTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::RelicSource&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::ReligionTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::ResolutionTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::ResourceTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::RockBandResultTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::RouteTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::SecretSocietyTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Shared::GameSummaryRepository&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::TechTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::TerrainClassTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::TerrainTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Trade::Graph&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Trade::Manager&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Trade::Route&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::TurnSegmentTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Tutorial::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::Archaeology&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::AttackRangeModifiers&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::CombatModifiers&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::Espionage&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::EspionageBonus&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::EspionageTimeReduction&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::Experience&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::GreatPerson&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::HealthModifiers&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::HealthReligionModifiers&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::Hero&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::InitiationYieldPopulation&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::MovementModifiers&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::Operations::OperationQueue&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::Religion&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::RockBand&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::Sight::PlotEntry&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::SightModifiers&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::Unit::Trade&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::UnitAITypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::UnitAbilityTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::UnitActivityTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::UnitAutomateTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::UnitOperationDirective&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::UnitOperationTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::UnitPromotionClassTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::UnitPromotionTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::UnitTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::WMDTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::WarTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameCore::YieldTypes&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameEffects::ArgumentDefinition&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameEffects::Instance&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameEffects::ModifierDefinitionReference&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameEffects::ModifierObjectReference&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameEffects::ModifierObjectReferenceList&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameEffects::ModifierSystem&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const GameEffects::RequirementSystem&); }
namespace Serialization { Serialization::OStream& operator<<(Serialization::OStream&, const Localization::String&); }
namespace Data { Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&); Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&); }
#include "Serialization/GameContainers.inl"
