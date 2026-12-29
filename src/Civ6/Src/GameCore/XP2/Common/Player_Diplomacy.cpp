#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/CombatOrders.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamMovement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/TradeItem.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledgeOpponent.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/DiscussionEmergency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/NotificationData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/DataEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotReservationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CitySettleSiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DealItemEval.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/ExplorationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/GreatWorkCollectionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/MilitaryDefense.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/Move.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamDefinition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamRequirement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/PlayerKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/CityTradeConnection.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitEfficiencyInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocationEvaluation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/Entry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CityIdentityPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/CityReligiousPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/GreatWorkBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/EmergencySignal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/ArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/PlayerAllowances.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/SparseComponentIDGridEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomaticModifierTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/MessageData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PlayerDiploInitParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Edge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.parts/ArgumentDefinition.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentFunction.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.parts/IRequirementFactory.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierComparator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Tree.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.parts/DiplomaticVisibilitySource_XP1.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Telemetry/src/Telemetry.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.parts/DiplomaticAction_XP1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP2.parts/DiplomaticAction_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.parts/DiplomaticVisibilitySource_XP1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_FirstMeeting.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.parts/MakeDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.auto.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "Reconstruction/src/Serialization/ContainerStreams.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiploVisibilityAddition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CityWarWeariness.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomaticYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomaticMovementModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomaticCombatModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiploActionPrereqOverride.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/BannedDiploActionsSpecificCivilizations.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Types/StaticArrayIterators.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

namespace Serialization {
template<class Key, class Value>
IStream& operator>>(IStream& stream,
                     eastl::map<Key, Value, eastl::less<Key>, eastl::allocator>& value);
}

namespace Serialization {

static const int CurrentVersion = 50;

// Linux XP2 RVA 0x2a9bca0
OStream& operator<<(OStream& stream, const GameCore::Player::DiploVisibilityAddition& value) {
    stream << CurrentVersion;
    stream << value.m_iAmount;
    stream << value.m_eSource;
    stream << value.m_eSourceType;
    return stream;
}

// Linux XP2 RVA 0x2a9bcf0
IStream& operator>>(IStream& stream, GameCore::Player::DiploVisibilityAddition& value) {
    int version;
    stream >> version;
    stream >> value.m_iAmount;
    stream >> value.m_eSource;
    stream >> value.m_eSourceType;
    return stream;
}

// Linux XP2 RVA 0x2a9be20
OStream& operator<<(OStream& stream, const GameCore::Player::PromiseData& value) {
    stream << CurrentVersion;
    stream << value.m_TurnMade;
    stream << value.m_bPromiseSkipped;
    stream << value.m_bPromiseBroken;
    stream << value.m_bPromiseBrokenNotificationSent;
    stream << value.m_bPromiseReportRepeatOffense;
    stream << value.m_TurnBroken;
    return stream;
}

// Linux XP2 RVA 0x2a9bf60
OStream& operator<<(OStream& stream, const GameCore::Player::CasusBelliData& value) {
    stream << CurrentVersion;
    stream << value.m_bColonialWar;
    stream << value.m_bHolyWar;
    stream << value.m_bLiberationWar;
    stream << value.m_bProtectorateWar;
    stream << value.m_bReconquestWar;
    stream << value.m_bTerritorialWar;
    stream << value.m_bGoldenAgeWar;
    stream << value.m_bRetributionWar;
    stream << value.m_bIdeologicalWar;
    return stream;
}

// Linux XP2 RVA 0x2a9c520
OStream& operator<<(OStream& stream, const GameCore::Player::Diplomacy& value) {
    stream << CurrentVersion;
    stream << value.m_bHadFriendlyMeeting;
    stream << value.m_bHasDelegation;
    stream << value.m_bHasEmbassy;
    stream << value.m_iOpenBordersFromCount;
    stream << value.m_iOpenBordersEndedTurn;
    stream << value.m_bCanEnforceBorders;
    stream << value.m_iDenounced;
    stream << value.m_iCitiesRazed;
    stream << value.m_iCitiesLiberated;
    stream << value.m_iTilesCultureBombed;
    stream << value.m_iNukesUsedAgainstYou;
    stream << value.m_bConvertedCity;
    stream << value.m_bOccupiesOriginalCity;
    stream << value.m_iOfferedDeal;
    stream << value.m_iWarWeariness;
    stream << value.m_iWarmongerModifier;
    stream << value.m_iEraPlayerMet;
    stream << value.m_aYieldPerDelegation;
    stream << value.m_aYieldPerEmbassy;
    stream << value.m_iEnemyWarWearinessMultiplier;
    stream << value.m_iDomesticWarWearinessMultiplier;
    stream << value.m_iOverallWarWearinessMultiplier;
    stream << value.m_iJointWarExperienceRange;
    stream << value.m_iJointWarPlunderMultiplier;
    stream << value.m_iAlliedWarWarmongerDiscount;
    stream << value.m_iMaxWarmongerPercent;
    stream << value.m_iAlliancePointsForModifier;
    stream << value.m_iAlliancePointsForTradeModifier;
    stream << value.m_iAlliancePointsForCommonEnemyModifier;
    stream << value.m_xWarmongerScalingMultiplier;
    stream << value.m_bNoOccupationPenalties;
    stream << value.m_blackboard;
    stream << value.m_aWarWearinessAllocations;
    stream << value.m_aCasusBelliAvailable;
    stream << value.m_aDiplomaticYieldModifiers;
    stream << value.m_aDiplomaticMovementModifiers;
    stream << value.m_aDiplomaticCombatModifiers;
    stream << value.m_aDiploActionOverrides;
    stream << value.m_aBannedDiploActionsSpecificCivilizations;
    stream << value.m_iTurnLastWarInitiated;
    stream << value.m_iTurnLastWarReceived;
    stream << value.m_iTurnLastCityLiberated;
    stream << value.m_iTurnLastSurpriseWarInitiated;
    stream << value.m_iTurnLastLiberationWarInitiated;
    stream << value.m_iTurnLastProtectorateWarInitiated;
    stream << value.m_iTurnLastTerritorialWarInitiated;
    stream << value.m_iTurnLastCityCaptured;
    stream << value.m_iNumWarsDeclared;
    stream << value.m_iNumSurpriseWarsDeclared;
    stream << value.m_bAllAlliancesProvideSharedVis;
    stream << value.m_iGrievanceGenerationModifier;
    stream << value.m_iGrievanceDecayModifier;
    stream << value.m_bGrievanceDecayDisabled;
    stream << value.m_AllianceScienceMultiplier;
    stream << value.m_AllianceTourismMultiplier;
    stream << value.m_AllianceCultureMultiplier;
    stream << value.m_AllianceFaithPerCitizen;
    stream << value.m_AllianceReligiousPressureMultiplier;
    stream << value.m_AllianceEnvoysMultiplier;
    stream << value.m_AllianceResearchTurns;
    stream << value.m_iFavorPerDelegation;
    stream << value.m_iFavorPerEmbassy;
    stream << value.m_diplomaticVisibility;
    stream << value.m_visibilitySource;
    stream << value.m_aDynamicBonuses;
    stream << value.m_GossipReportMap;
    stream << value.m_heldMessages;
    stream << value.m_PromisesMadeMap;
    stream << value.m_IncursionsMadeMap;
    stream << value.m_LastPromisesMadeMap;
    WriteIndexHashArray(stream, &value.m_abUnitsBlockedEntry.get().front(),
                        GameCore::Definitions::GetUnitDefinitions());
    stream << value.m_iAlliancePointsPerPlayer;
    WriteIndexHashArray(stream, &value.m_aiBannedDiploActions.get().front(),
                        GameCore::Definitions::GetDiplomaticActionDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2a9c9b0
IStream& operator>>(IStream& stream, GameCore::Player::Diplomacy& value) {
    GameCore::Player::PlayerDiploInitParameters initParams;
    initParams.m_bSerialization = true;
    value.Reset(initParams);

    int iVersion;
    stream >> iVersion;

    stream >> value.m_bHadFriendlyMeeting;
    stream >> value.m_bHasDelegation;
    stream >> value.m_bHasEmbassy;

    if (iVersion <= 33) {
        GameCore::Player::Diplomacy::DiplomacyBoolArray bOpenBorders;
        stream >> bOpenBorders;
        int i = 0;
        for (bool bBordersWith : bOpenBorders) {
            value.m_iOpenBordersFromCount.edit()[i] = bBordersWith;
            ++i;
        }
    } else {
        stream >> value.m_iOpenBordersFromCount;
    }

    ReadVersioned(stream, value.m_iOpenBordersEndedTurn, iVersion, 19,
                  value.m_iOpenBordersEndedTurn.get());
    ReadVersioned(stream, value.m_bCanEnforceBorders, iVersion, 7, false);
    stream >> value.m_iDenounced;
    ReadVersioned(stream, value.m_iCitiesRazed.edit(), iVersion, 8, value.m_iCitiesRazed.get());
    ReadVersioned(stream, value.m_iCitiesLiberated.edit(), iVersion, 8,
                  value.m_iCitiesLiberated.get());
    ReadVersioned(stream, value.m_iTilesCultureBombed.edit(), iVersion, 18,
                  value.m_iTilesCultureBombed.get());
    ReadVersioned(stream, value.m_iNukesUsedAgainstYou.edit(), iVersion, 10,
                  value.m_iNukesUsedAgainstYou.get());
    stream >> value.m_bConvertedCity;
    stream >> value.m_bOccupiesOriginalCity;
    ReadVersioned(stream, value.m_iOfferedDeal.edit(), iVersion, 2, value.m_iOfferedDeal.get());
    ReadVersioned(stream, value.m_iWarWeariness.edit(), iVersion, 3,
                  value.m_iWarWeariness.get());
    ReadVersioned(stream, value.m_iWarmongerModifier.edit(), iVersion, 15,
                  value.m_iWarmongerModifier.get());
    ReadVersioned(stream, value.m_iEraPlayerMet.edit(), iVersion, 13,
                  value.m_iEraPlayerMet.get());

    if (iVersion >= 49) {
        GameCore::IndexSerializer::YieldTypes_ReadArray<int>(
            stream, value.m_aYieldPerDelegation.edit(), false);
    } else {
        value.m_aYieldPerDelegation.edit().Reset(0);
    }

    if (iVersion >= 49) {
        GameCore::IndexSerializer::YieldTypes_ReadArray<int>(
            stream, value.m_aYieldPerEmbassy.edit(), false);
    } else {
        value.m_aYieldPerEmbassy.edit().Reset(0);
    }

    ReadVersioned(stream, value.m_iEnemyWarWearinessMultiplier, iVersion, 4, 0);
    ReadVersioned(stream, value.m_iDomesticWarWearinessMultiplier, iVersion, 4, 0);
    ReadVersioned(stream, value.m_iOverallWarWearinessMultiplier, iVersion, 4, 0);
    ReadVersioned(stream, value.m_iJointWarExperienceRange, iVersion, 5, 0);
    ReadVersioned(stream, value.m_iJointWarPlunderMultiplier, iVersion, 5, 0);
    ReadVersioned(stream, value.m_iAlliedWarWarmongerDiscount, iVersion, 14, 0);
    ReadVersioned(stream, value.m_iMaxWarmongerPercent, iVersion, 23, 0);
    ReadVersioned(stream, value.m_iAlliancePointsForModifier, iVersion, 35, 0);
    ReadVersioned(stream, value.m_iAlliancePointsForTradeModifier, iVersion, 36, 0);
    ReadVersioned(stream, value.m_iAlliancePointsForCommonEnemyModifier, iVersion, 36, 0);
    ReadVersioned(stream, value.m_xWarmongerScalingMultiplier, iVersion, 15, 0);
    ReadVersioned(stream, value.m_bNoOccupationPenalties, iVersion, 25, 0);
    stream >> value.m_blackboard;

    ReadVersioned(stream, value.m_aWarWearinessAllocations.edit(), iVersion, 6,
                  value.m_aWarWearinessAllocations.get());
    ReadVersioned(stream, value.m_aCasusBelliAvailable.edit(), iVersion, 17,
                  value.m_aCasusBelliAvailable.get());
    ReadVersioned(stream, value.m_aDiplomaticYieldModifiers.edit(), iVersion, 20,
                  value.m_aDiplomaticYieldModifiers.get());
    ReadVersioned(stream, value.m_aDiplomaticMovementModifiers.edit(), iVersion, 22,
                  value.m_aDiplomaticMovementModifiers.get());
    ReadVersioned(stream, value.m_aDiplomaticCombatModifiers.edit(), iVersion, 27,
                  value.m_aDiplomaticCombatModifiers.get());
    ReadVersioned(stream, value.m_aDiploActionOverrides.edit(), iVersion, 28,
                  value.m_aDiploActionOverrides.get());
    ReadVersioned(stream, value.m_aBannedDiploActionsSpecificCivilizations.edit(), iVersion, 38,
                  value.m_aBannedDiploActionsSpecificCivilizations.get());

    ReadVersioned(stream, value.m_iTurnLastWarInitiated, iVersion, 20, 0);
    ReadVersioned(stream, value.m_iTurnLastWarReceived, iVersion, 20, 0);
    ReadVersioned(stream, value.m_iTurnLastCityLiberated, iVersion, 20, 0);
    ReadVersioned(stream, value.m_iTurnLastSurpriseWarInitiated, iVersion, 21, 0);
    ReadVersioned(stream, value.m_iTurnLastLiberationWarInitiated, iVersion, 26, 0);
    ReadVersioned(stream, value.m_iTurnLastProtectorateWarInitiated, iVersion, 33, 0);
    ReadVersioned(stream, value.m_iTurnLastTerritorialWarInitiated, iVersion, 26, 0);
    ReadVersioned(stream, value.m_iTurnLastCityCaptured, iVersion, 30, 0);
    ReadVersioned(stream, value.m_iNumWarsDeclared, iVersion, 24, 0);
    ReadVersioned(stream, value.m_iNumSurpriseWarsDeclared, iVersion, 24, 0);
    ReadVersioned(stream, value.m_bAllAlliancesProvideSharedVis, iVersion, 32, 0);
    ReadVersioned(stream, value.m_iGrievanceGenerationModifier, iVersion, 48, 0);
    ReadVersioned(stream, value.m_iGrievanceDecayModifier, iVersion, 45, 0);
    ReadVersioned(stream, value.m_bGrievanceDecayDisabled, iVersion, 46, 0);

    ReadVersioned(stream, value.m_AllianceScienceMultiplier, iVersion, 37, 0);
    ReadVersioned(stream, value.m_AllianceTourismMultiplier, iVersion, 37, 0);
    ReadVersioned(stream, value.m_AllianceCultureMultiplier, iVersion, 37, 0);
    ReadVersioned(stream, value.m_AllianceFaithPerCitizen, iVersion, 37, 0);
    ReadVersioned(stream, value.m_AllianceReligiousPressureMultiplier, iVersion, 37, 0);
    ReadVersioned(stream, value.m_AllianceEnvoysMultiplier, iVersion, 37, 0);
    ReadVersioned(stream, value.m_AllianceResearchTurns, iVersion, 37, 0);
    ReadVersioned(stream, value.m_iFavorPerDelegation, iVersion, 50, 0);
    ReadVersioned(stream, value.m_iFavorPerEmbassy, iVersion, 50, 0);

    stream >> value.m_diplomaticVisibility;
    ReadVersioned(stream, value.m_visibilitySource.edit(), iVersion, 26,
                  value.m_visibilitySource.get());
    if (iVersion <= 25) {
        int maxVisSources =
            GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions().GetCount();
        Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64, 1, 0>> dummyInts;
        stream >> dummyInts;
        for (int i = 0; i < 64; ++i) {
            if (dummyInts[i] < maxVisSources) {
                value.m_visibilitySource.edit()[i] =
                    static_cast<GameCore::DiplomaticVisibilitySources>(dummyInts[i]);
            }
        }
    }

    stream >> value.m_aDynamicBonuses;
    stream >> value.m_GossipReportMap;
    ReadVersioned(stream, value.m_heldMessages.edit(), iVersion, 16, value.m_heldMessages.get());

    if (iVersion <= 40) {
        GameCore::Player::OldPromisesMade oldPromisesMadeMap;
        ReadVersioned(stream, oldPromisesMadeMap, iVersion, 9, oldPromisesMadeMap);
        auto& promisesMadeMap = value.m_PromisesMadeMap;
        for (auto& oldPlayerPromises : oldPromisesMadeMap) {
            for (auto& oldPromise : oldPlayerPromises.second) {
                GameCore::Player::PromiseData newPromise;
                newPromise.m_TurnMade = oldPromise.second.m_TurnMade;
                newPromise.m_bPromiseBroken = oldPromise.second.m_bPromiseBroken;
                newPromise.m_bPromiseSkipped = oldPromise.second.m_bPromiseSkipped;
                newPromise.m_bPromiseBrokenNotificationSent = false;
                newPromise.m_bPromiseReportRepeatOffense = false;
                newPromise.m_TurnBroken = newPromise.m_bPromiseBroken ? newPromise.m_TurnMade : -1;
                promisesMadeMap.edit()[oldPlayerPromises.first][oldPromise.first] = newPromise;
            }
        }
    } else {
        ReadVersioned(stream, value.m_PromisesMadeMap.edit(), iVersion, 9,
                      value.m_PromisesMadeMap.get());
    }

    ReadVersioned(stream, value.m_IncursionsMadeMap.edit(), iVersion, 11,
                  value.m_IncursionsMadeMap.get());

    if (iVersion <= 40) {
        GameCore::Player::OldPromisesMade oldPromisesMadeMap;
        ReadVersioned(stream, oldPromisesMadeMap, iVersion, 12, oldPromisesMadeMap);
        auto& lastPromisesMadeMap = value.m_LastPromisesMadeMap;
        for (auto& oldPlayerPromises : oldPromisesMadeMap) {
            for (auto& oldPromise : oldPlayerPromises.second) {
                GameCore::Player::PromiseData newPromise;
                newPromise.m_TurnMade = oldPromise.second.m_TurnMade;
                newPromise.m_bPromiseBroken = oldPromise.second.m_bPromiseBroken;
                newPromise.m_bPromiseSkipped = oldPromise.second.m_bPromiseSkipped;
                newPromise.m_bPromiseBrokenNotificationSent = false;
                newPromise.m_bPromiseReportRepeatOffense = false;
                newPromise.m_TurnBroken = newPromise.m_bPromiseBroken ? newPromise.m_TurnMade : -1;
                lastPromisesMadeMap.edit()[oldPlayerPromises.first][oldPromise.first] = newPromise;
            }
        }
    } else {
        ReadVersioned(stream, value.m_LastPromisesMadeMap.edit(), iVersion, 12,
                      value.m_LastPromisesMadeMap.get());
    }

    ReadIndexHashArrayVersioned(stream, &value.m_abUnitsBlockedEntry.edit().front(),
                                GameCore::Definitions::GetUnitDefinitions(), iVersion, 47, false);

    ReadVersioned(stream, value.m_iAlliancePointsPerPlayer.edit(), iVersion, 29,
                  value.m_iAlliancePointsPerPlayer.get());

    const GameCore::Definition::DefinitionCollectionWithTypeIndex<
        GameCore::Definition::DiplomaticAction>& rDiploActionsDefinitions =
        GameCore::Definitions::GetDiplomaticActionDefinitions();
    value.m_aiBannedDiploActions.edit().resize(rDiploActionsDefinitions.GetCount());
    ReadIndexHashArrayVersioned(stream, &value.m_aiBannedDiploActions.edit().front(),
                                rDiploActionsDefinitions, iVersion, 38, 0);

    if (iVersion == 39) {
        using DiscussionIndexList = GameCore::IndexList<
            Types::StaticArray<bool, 64>,
            GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>,
            &GameCore::Definitions::GetDiscussionDefinitions, void>;
        DiscussionIndexList tempfellow;
        stream >> tempfellow;
    }

    if ((iVersion | 1) == 41) {
        stream >> value.m_bAvailableCongressDiscussions.edit();
    }

    if (iVersion <= 9) {
        // Linux XP2 RVA 0x2ab16c0
        auto clampVisibility = [](GameCore::DiplomaticVisibilityTypes& item) {
            item = item < GameCore::DiplomaticVisibilityTypes::NUM_VISIBILITY_TYPES
                       ? item
                       : GameCore::DiplomaticVisibilityTypes::VISIBILITY_TOP_SECRET;
        };
        auto begin = value.m_diplomaticVisibility.edit().begin();
        auto end = value.m_diplomaticVisibility.edit().end();
        while (begin != end) {
            clampVisibility(*begin);
            ++begin;
        }
    }

    return stream;
}

// Linux XP2 RVA 0x2a9bd40
OStream& operator<<(OStream& stream, const GameCore::Player::CityWarWeariness& value) {
    stream << value.m_cityID;
    stream << value.m_iAmenitiesLost;
    return stream;
}

// Linux XP2 RVA 0x2a9bd70
IStream& operator>>(IStream& stream, GameCore::Player::CityWarWeariness& value) {
    stream >> value.m_cityID;
    stream >> value.m_iAmenitiesLost;
    return stream;
}

// Linux XP2 RVA 0x2a9bda0
OStream& operator<<(OStream& stream, const GameCore::Player::OldPromiseData_Do_Not_Use& value) {
    stream << value.m_TurnMade;
    stream << value.m_bPromiseSkipped;
    stream << value.m_bPromiseBroken;
    return stream;
}

// Linux XP2 RVA 0x2a9bde0
IStream& operator>>(IStream& stream, GameCore::Player::OldPromiseData_Do_Not_Use& value) {
    stream >> value.m_TurnMade;
    stream >> value.m_bPromiseSkipped;
    stream >> value.m_bPromiseBroken;
    return stream;
}

// Linux XP2 RVA 0x2a9bf40
OStream& operator<<(OStream& stream, const GameCore::Player::IncursionData& value) {
    stream << value.m_TurnMade;
    return stream;
}

// Linux XP2 RVA 0x2a9bf50
IStream& operator>>(IStream& stream, GameCore::Player::IncursionData& value) {
    stream >> value.m_TurnMade;
    return stream;
}

// Linux XP2 RVA 0x2a9c0e0
OStream& operator<<(OStream& stream, const GameCore::Player::MessageData& value) {
    const int version = 1;
    stream << version;
    stream << value.m_isKudo;
    stream << value.m_isHiddenAgenda;
    stream << value.m_recipient;
    stream << value.m_messageHash;
    return stream;
}

// Linux XP2 RVA 0x2a9c140
IStream& operator>>(IStream& stream, GameCore::Player::MessageData& value) {
    int version;
    stream >> version;
    stream >> value.m_isKudo;
    stream >> value.m_isHiddenAgenda;
    stream >> value.m_recipient;
    stream >> value.m_messageHash;
    return stream;
}

// Linux XP2 RVA 0x2a9c1a0
OStream& operator<<(OStream& stream, const GameCore::Player::DiplomaticYieldModifier& value) {
    const int version = 2;
    stream << version;
    stream << value.m_eSource;
    stream << value.m_iTurnsActive;
    stream << value.m_eYieldType;
    stream << value.m_iYieldModifier;
    stream << value.m_bStackWithOtherDiploYieldModifiers;
    return stream;
}

// Linux XP2 RVA 0x2a9c290
OStream& operator<<(OStream& stream, const GameCore::Player::DiplomaticMovementModifier& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eSource;
    stream << value.m_iTurnsActive;
    stream << value.m_iExtraMoves;
    return stream;
}

// Linux XP2 RVA 0x2a9c2e0
IStream& operator>>(IStream& stream, GameCore::Player::DiplomaticMovementModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eSource;
    stream >> value.m_iTurnsActive;
    stream >> value.m_iExtraMoves;
    return stream;
}

// Linux XP2 RVA 0x2a9c330
OStream& operator<<(OStream& stream, const GameCore::Player::DiplomaticCombatModifier& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eSource;
    stream << value.m_iTurnsActive;
    stream << value.m_iCombatBonus;
    stream << value.m_bReligiousOnly;
    return stream;
}

// Linux XP2 RVA 0x2a9c390
IStream& operator>>(IStream& stream, GameCore::Player::DiplomaticCombatModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eSource;
    stream >> value.m_iTurnsActive;
    stream >> value.m_iCombatBonus;
    stream >> value.m_bReligiousOnly;
    return stream;
}

// Linux XP2 RVA 0x2a9c3f0
OStream& operator<<(OStream& stream, const GameCore::Player::DiploActionPrereqOverride& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eDiploAction;
    stream << value.m_eCivicType;
    stream << value.m_eTechType;
    return stream;
}

// Linux XP2 RVA 0x2a9c440
IStream& operator>>(IStream& stream, GameCore::Player::DiploActionPrereqOverride& value) {
    int version;
    stream >> version;
    stream >> value.m_eDiploAction;
    stream >> value.m_eCivicType;
    stream >> value.m_eTechType;
    return stream;
}

// Linux XP2 RVA 0x2a9c490
OStream& operator<<(OStream& stream, const GameCore::Player::BannedDiploActionsSpecificCivilizations& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eDiploAction;
    stream << value.m_eCivilization;
    return stream;
}

// Linux XP2 RVA 0x2a9c4e0
IStream& operator>>(IStream& stream, GameCore::Player::BannedDiploActionsSpecificCivilizations& value) {
    int version;
    stream >> version;
    stream >> value.m_eDiploAction;
    stream >> value.m_eCivilization;
    return stream;
}

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa7200
static bool WarTypeNeedsDenouncement(WarTypes type) {
    switch (type) {
    case WarTypes::DEFENSIVE_PACT:
    case WarTypes::NO_WAR:
    case WarTypes::EMERGENCY_WAR:
    case WarTypes::JOINT_WAR:
    case WarTypes::SURPRISE_WAR:
    case WarTypes::SUZERAIN_WAR:
        return false;
    default:
        return true;
    }
}

} // namespace GameCore::Player

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareWar.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Defeat.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Delegation.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Denounce.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Embassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_FirstMeeting.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Greeting.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.parts/MakeDeal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakePeace.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_OpenBorders.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_ProposeAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_RenewAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Response.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include <EASTL/algorithm.h>
#include <EASTL/sort.h>
#include <algorithm>
#include <cstring>
#include <functional>

// The population read at 0x2aa3292 has no cleanup in ApplyWarWeariness.
// Instantiate the underlying accessor before Clang emits GetPopulation.
template const int& FAutoVariable<int, GameCore::City::Instance>::get() const;

// Player_Diplomacy.cpp emits vector::begin at 0x2ad8de0. Its definition lets
// ProcessPromises call vector_map::begin without an unwind edge.
template eastl::pair<GameCore::PromiseTypes, GameCore::Player::PromiseData>*
eastl::vector<eastl::pair<GameCore::PromiseTypes, GameCore::Player::PromiseData>>::begin();

namespace GameCore::AI {
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV;
} // namespace GameCore::AI

namespace GameCore::Player {

// Linux XP2 RVA 0x2a9eae0
Diplomacy::Diplomacy()
    : m_syncArchive(*this, "PlayerDiplomacy", AutoVariable::GetSyncManager()),
      m_pPlayer(),
      m_diplomaticVisibility("m_diplomaticVisibility", m_syncArchive),
      m_visibilitySource("m_visibilitySource", m_syncArchive),
      m_GossipReportMap("m_GossipReportMap", m_syncArchive),
      m_aDynamicBonuses("m_aDynamicBonuses", m_syncArchive),
      m_bHadFriendlyMeeting("m_bHadFriendlyMeeting", m_syncArchive),
      m_bHasDelegation("m_bHasDelegation", m_syncArchive),
      m_bHasEmbassy("m_bHasEmbassy", m_syncArchive),
      m_bCanEnforceBorders("m_bCanEnforceBorders", m_syncArchive),
      m_iOpenBordersFromCount("m_iOpenBordersFromCount", m_syncArchive),
      m_iOpenBordersEndedTurn("m_iOpenBordersEndedTurn", m_syncArchive),
      m_iDenounced("m_iDenounced", m_syncArchive),
      m_iCitiesRazed("m_iCitiesRazed", m_syncArchive),
      m_iCitiesLiberated("m_iCitiesLiberated", m_syncArchive),
      m_iTilesCultureBombed("m_iTilesCultureBombed", m_syncArchive),
      m_iNukesUsedAgainstYou("m_iNukesUsedAgainstYou", m_syncArchive),
      m_bConvertedCity("m_bConvertedCity", m_syncArchive),
      m_bOccupiesOriginalCity("m_bOccupiesOriginalCity", m_syncArchive),
      m_iOfferedDeal("m_iOfferedDeal", m_syncArchive),
      m_iWarWeariness("m_iWarWeariness", m_syncArchive),
      m_iWarmongerModifier("m_iWarmongerModifier", m_syncArchive),
      m_iEraPlayerMet("m_iEraPlayerMet", m_syncArchive),
      m_aYieldPerDelegation("m_aYieldPerDelegation", m_syncArchive),
      m_aYieldPerEmbassy("m_aYieldPerEmbassy", m_syncArchive),
      m_iEnemyWarWearinessMultiplier("m_iEnemyWarWearinessMultiplier", m_syncArchive),
      m_iDomesticWarWearinessMultiplier("m_iDomesticWarWearinessMultiplier", m_syncArchive),
      m_iOverallWarWearinessMultiplier("m_iOverallWarWearinessMultiplier", m_syncArchive),
      m_iJointWarExperienceRange("m_iJointWarExperienceRange", m_syncArchive),
      m_iJointWarPlunderMultiplier("m_iJointWarPlunderMultiplier", m_syncArchive),
      m_iAlliedWarWarmongerDiscount("m_iAlliedWarWarmongerDiscount", m_syncArchive),
      m_iMaxWarmongerPercent("m_iMaxWarmongerPercent", m_syncArchive),
      m_iAlliancePointsForModifier("m_iAlliancePointsForModifier", m_syncArchive),
      m_iAlliancePointsForTradeModifier("m_iAlliancePointsForTradeModifier", m_syncArchive),
      m_iAlliancePointsForCommonEnemyModifier("m_iAlliancePointsForCommonEnemyModifier", m_syncArchive),
      m_xWarmongerScalingMultiplier("m_xWarmongerScalingMultiplier", m_syncArchive),
      m_bNoOccupationPenalties("m_bNoOccupationPenalties", m_syncArchive),
      m_bAllAlliancesProvideSharedVis("m_bAllAlliancesProvideSharedVis", m_syncArchive),
      m_iGrievanceGenerationModifier("m_iGrievanceGenerationModifier", m_syncArchive),
      m_iGrievanceDecayModifier("m_iGrievanceDecayModifier", m_syncArchive),
      m_bGrievanceDecayDisabled("m_bGrievanceDecayDisabled", m_syncArchive),
      m_blackboard("m_blackboard", m_syncArchive),
      m_aWarWearinessAllocations("m_aWarWearinessAllocations", m_syncArchive),
      m_aCasusBelliAvailable("m_aCasusBelliAvailable", m_syncArchive),
      m_aDiplomaticYieldModifiers("m_aDiplomaticYieldModifiers", m_syncArchive),
      m_aDiplomaticMovementModifiers("m_aDiplomaticMovementModifiers", m_syncArchive),
      m_aDiplomaticCombatModifiers("m_aDiplomaticCombatModifiers", m_syncArchive),
      m_aDiploActionOverrides("m_aDiploActionOverrides", m_syncArchive),
      m_aBannedDiploActionsSpecificCivilizations("m_aBannedDiploActionsSpecificCivilizations", m_syncArchive),
      m_iTurnLastWarInitiated("m_iTurnLastWarInitiated", m_syncArchive),
      m_iTurnLastWarReceived("m_iTurnLastWarReceived", m_syncArchive),
      m_iTurnLastCityLiberated("m_iTurnLastCityLiberated", m_syncArchive),
      m_iTurnLastSurpriseWarInitiated("m_iTurnLastSurpriseWarInitiated", m_syncArchive),
      m_iTurnLastLiberationWarInitiated("m_iTurnLastLiberationWarInitiated", m_syncArchive),
      m_iTurnLastProtectorateWarInitiated("m_iTurnLastProtectorateWarInitiated", m_syncArchive),
      m_iTurnLastTerritorialWarInitiated("m_iTurnLastTerritorialWarInitiated", m_syncArchive),
      m_iTurnLastCityCaptured("m_iTurnLastCityCaptured", m_syncArchive),
      m_iNumWarsDeclared("m_iNumWarsDeclared", m_syncArchive),
      m_iNumSurpriseWarsDeclared("m_iNumSurpriseWarsDeclared", m_syncArchive),
      m_iAlliancePointsPerPlayer("m_iAlliancePointsPerPlayer", m_syncArchive),
      m_aiBannedDiploActions("m_aiBannedDiploActions", m_syncArchive),
      m_bAvailableCongressDiscussions("m_bAvailableCongressDiscussions", m_syncArchive),
      m_AllianceScienceMultiplier("m_AllianceScienceMultiplier", m_syncArchive),
      m_AllianceTourismMultiplier("m_AllianceTourismMultiplier", m_syncArchive),
      m_AllianceCultureMultiplier("m_AllianceCultureMultiplier", m_syncArchive),
      m_AllianceFaithPerCitizen("m_AllianceFaithPerCitizen", m_syncArchive),
      m_AllianceReligiousPressureMultiplier("m_AllianceReligiousPressureMultiplier", m_syncArchive),
      m_AllianceEnvoysMultiplier("m_AllianceEnvoysMultiplier", m_syncArchive),
      m_AllianceResearchTurns("m_AllianceResearchTurns", m_syncArchive),
      m_iFavorPerDelegation("m_iFavorPerDelegation", m_syncArchive),
      m_iFavorPerEmbassy("m_iFavorPerEmbassy", m_syncArchive),
      m_heldMessages("m_heldMessages", m_syncArchive),
      m_PromisesMadeMap("m_PromisesMadeMap", m_syncArchive),
      m_LastPromisesMadeMap("m_LastPromisesMadeMap", m_syncArchive),
      m_IncursionsMadeMap("m_IncursionsMadeMap", m_syncArchive),
      m_abUnitsBlockedEntry("m_abUnitsBlockedEntry", m_syncArchive) {
    Context::Globals::GetLogging()->SetLogFileName(
        0xa0cff10cu, L"Player_WarWeariness.csv", 0,
        "Player,FromPlayer,Delta,New Total Weariness,Reason");
    Context::Globals::GetLogging()->SetTypeEnabled(0xa0cff10cu, true);
}

// Linux XP2 RVA 0x2aa0ef0
void Diplomacy::Initialize(GameCore::Player::Instance * pPlayer,
                           const GameCore::Player::PlayerDiploInitParameters & kParams) {
    m_pPlayer = pPlayer;
    if (pPlayer->IsParticipant()) {
        ComponentID id(GetPlayer().GetID(), 0, ComponentID::PLAYER_DIPLOMACY);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(0xffffffffu);
    }
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
    if (!pPlayer->IsScratch()) {
        GameCore::Game::Signals & gameSignals = Context::Globals::GetGame()->GetSignals();
        m_playerMetHandle = gameSignals.OnPlayersMet.Subscribe(
            Message::Slot(this, &Diplomacy::OnPlayersMet));
        m_playerDestroyedHandle = gameSignals.OnPlayerDestroyed.Subscribe(
            Message::Slot(this, &Diplomacy::OnPlayerDestroyed));
        m_startTradeRouteHandle = gameSignals.OnTradeRouteStarted.Subscribe(
            Message::Slot(this, &Diplomacy::StartTradeRouteFrom));
        m_endTradeRoutedHandle = gameSignals.OnTradeRouteEnded.Subscribe(
            Message::Slot(this, &Diplomacy::EndTradeRouteFrom));
        m_techResearchedHandle = gameSignals.OnTechnologyResearched.Subscribe(
            Message::Slot(this, &Diplomacy::TechResearched));
        m_civicCulturevatedHandle = gameSignals.OnCivicCulturevated.Subscribe(
            Message::Slot(this, &Diplomacy::CivicCulturevated));
        m_playerTurnStartedHandle = gameSignals.OnPlayerTurnStarted.Subscribe(
            Message::Slot(this, &Diplomacy::OnPlayerTurnStart));
        m_cityBuiltHandle = gameSignals.OnCityBuilt.Subscribe(
            Message::Slot(this, &Diplomacy::OnCityBuilt));
        m_nukeUsedHandle = gameSignals.OnNuclearWeaponDetonated.Subscribe(
            Message::Slot(this, &Diplomacy::OnNukeUsed));
        m_cityOccupiedHandle = gameSignals.OnCityOccupied.Subscribe(
            Message::Slot(this, &Diplomacy::OnCityOccupied));
        m_lastCityOccupiedHandle = gameSignals.OnLastCityOccupied.Subscribe(
            Message::Slot(this, &Diplomacy::OnLastCityOccupied));
        m_cityLiberatedHandle = gameSignals.OnCityLiberated.Subscribe(
            Message::Slot(this, &Diplomacy::OnCityLiberated));
        m_cityCededHandle = gameSignals.OnCityCeded.Subscribe(
            Message::Slot(this, &Diplomacy::OnCityCeded));
        m_cityRazedHandle = gameSignals.OnCityRazed.Subscribe(
            Message::Slot(this, &Diplomacy::OnCityRazed));
        m_cityReturnedHandle = gameSignals.OnCityReturned.Subscribe(
            Message::Slot(this, &Diplomacy::OnCityReturned));
        m_playerConnectedHandle = gameSignals.OnPlayerConnected.Subscribe(
            Message::Slot(this, &Diplomacy::OnPlayerConnected));
        m_blackboard.edit().Initialize(pPlayer, kParams);
    }
    m_aDynamicBonuses.edit().clear();
    m_heldMessages.edit().clear();
    Reset(kParams);
    Reporting::Event::Send(0x52e2805cu,
                           static_cast<int>(GetPlayer().GetID()), 1);
}

// Linux XP2 RVA 0x2a9db60
void Diplomacy::Reset(const PlayerDiploInitParameters& kParams) {
    m_diplomaticVisibility.edit().resize(64, DiplomaticVisibilityTypes(0));
    std::fill(m_diplomaticVisibility.edit().begin(), m_diplomaticVisibility.edit().end(),
              DiplomaticVisibilityTypes(0));
    m_visibilitySource.edit().resize(64, static_cast<DiplomaticVisibilitySources>(-1));
    m_iAlliancePointsPerPlayer.edit().resize(64, 0);
    const uint32_t DiploCount = Definitions::GetDiplomaticActionDefinitions().GetCount();
    m_aiBannedDiploActions.edit().clear();
    m_aiBannedDiploActions.edit().resize(DiploCount, 0);
    std::fill(m_visibilitySource.edit().begin(), m_visibilitySource.edit().end(),
              static_cast<DiplomaticVisibilitySources>(-1));
    m_GossipReportMap.edit().clear();
    m_aDynamicBonuses.edit().clear();
    m_PromisesMadeMap.edit().clear();
    m_LastPromisesMadeMap.edit().clear();
    m_IncursionsMadeMap.edit().clear();
    m_aDiplomaticYieldModifiers.edit().clear();
    m_aDiplomaticMovementModifiers.edit().clear();
    m_aDiplomaticCombatModifiers.edit().clear();
    m_aDiploActionOverrides.edit().clear();
    m_aBannedDiploActionsSpecificCivilizations.edit().clear();
    m_bCanEnforceBorders = false;

    for (uint i = 0; i < 64; ++i) {
        m_bHadFriendlyMeeting.edit()[i] = false;
        m_bHasDelegation.edit()[i] = false;
        m_bHasEmbassy.edit()[i] = false;
        m_iOpenBordersFromCount.edit()[i] = 0;
        m_iDenounced.edit()[i] = -1;
        m_iCitiesRazed.edit()[i] = 0;
        m_iCitiesLiberated.edit()[i] = 0;
        m_iTilesCultureBombed.edit()[i] = 0;
        m_iNukesUsedAgainstYou.edit()[i] = 0;
        m_bConvertedCity.edit()[i] = false;
        m_bOccupiesOriginalCity.edit()[i] = false;
        m_iEraPlayerMet.edit()[i] = -1;
        m_iAlliancePointsPerPlayer.edit()[i] = 0;
        m_aCasusBelliAvailable.edit()[i].m_bColonialWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bHolyWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bLiberationWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bProtectorateWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bReconquestWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bTerritorialWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bGoldenAgeWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bRetributionWar = false;
        m_aCasusBelliAvailable.edit()[i].m_bIdeologicalWar = false;
        m_bAvailableCongressDiscussions.edit()[i].Reset(false);
    }

    m_iOpenBordersEndedTurn.edit().fill(-1);
    m_aYieldPerDelegation.edit().Reset(0);
    m_aYieldPerEmbassy.edit().Reset(0);
    std::fill(m_iOfferedDeal.edit().begin(), m_iOfferedDeal.edit().end(), 0);
    std::fill(m_iWarWeariness.edit().begin(), m_iWarWeariness.edit().end(), 0);
    std::fill(m_iWarmongerModifier.edit().begin(), m_iWarmongerModifier.edit().end(), 0);
    m_iEnemyWarWearinessMultiplier = 0;
    m_iDomesticWarWearinessMultiplier = 0;
    m_iOverallWarWearinessMultiplier = 0;
    m_iJointWarExperienceRange = 0;
    m_iJointWarPlunderMultiplier = 0;
    m_iAlliedWarWarmongerDiscount = 0;
    m_iMaxWarmongerPercent = INT32_MAX;
    m_iAlliancePointsForModifier = 0;
    m_iAlliancePointsForTradeModifier = 0;
    m_iAlliancePointsForCommonEnemyModifier = 0;
    m_xWarmongerScalingMultiplier = FixedPointT<8>(1);
    m_bNoOccupationPenalties = false;
    m_bAllAlliancesProvideSharedVis = false;
    m_iGrievanceGenerationModifier = 0;
    m_iGrievanceDecayModifier = 0;
    m_bGrievanceDecayDisabled = false;
    m_AllianceScienceMultiplier = 0;
    m_AllianceTourismMultiplier = 0;
    m_AllianceCultureMultiplier = 0;
    m_AllianceFaithPerCitizen = 0;
    m_AllianceReligiousPressureMultiplier = 0;
    m_AllianceEnvoysMultiplier = 0;
    m_AllianceResearchTurns = 0;
    m_iFavorPerDelegation = 0;
    m_iFavorPerEmbassy = 0;
    m_iTurnLastWarInitiated = 0;
    m_iTurnLastWarReceived = 0;
    m_iTurnLastCityLiberated = 0;
    m_iTurnLastSurpriseWarInitiated = 0;
    m_iTurnLastLiberationWarInitiated = 0;
    m_iTurnLastProtectorateWarInitiated = 0;
    m_iTurnLastTerritorialWarInitiated = 0;
    m_iTurnLastCityCaptured = 0;
    m_iNumWarsDeclared = 0;
    m_iNumSurpriseWarsDeclared = 0;

    m_blackboard.edit().Uninitialize();
    m_blackboard.edit().Initialize(m_pPlayer.edit(), kParams);
    m_aWarWearinessAllocations.edit().clear();
    m_heldMessages.edit().clear();
    const int iUnitCount = Definitions::GetUnitDefinitions().GetCount();
    m_abUnitsBlockedEntry.edit().clear();
    m_abUnitsBlockedEntry.edit().resize(iUnitCount, false);
}

// Linux XP2 RVA 0x2aac210
void Diplomacy::SetOccupyingOriginalCity(GameCore::PlayerTypes other, bool value) {
    if (unsigned(other) < 64) m_bOccupiesOriginalCity.edit()[static_cast<std::int64_t>(other)] = value;
}

// Linux XP2 RVA 0x2aa73f0
bool Diplomacy::HasCityConvertedBy(GameCore::PlayerTypes ePlayer) const {
    return m_bConvertedCity.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aa86f0
bool Diplomacy::HasDelegationAt(GameCore::PlayerTypes ePlayer) const {
    return m_bHasDelegation.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aa8710
bool Diplomacy::HasEmbassyAt(GameCore::PlayerTypes ePlayer) const {
    return m_bHasEmbassy.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aaa100
bool Diplomacy::HadFriendlyMeeting(GameCore::PlayerTypes ePlayer) const {
    return m_bHadFriendlyMeeting.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aaa120
void Diplomacy::SetHadFriendlyMeeting(GameCore::PlayerTypes ePlayer, bool bNewValue) {
    m_bHadFriendlyMeeting.edit()[static_cast<size_t>(ePlayer)] = bNewValue;
}

// Linux XP2 RVA 0x2aaae60
int Diplomacy::GetDenouncedTurn(GameCore::PlayerTypes ePlayer) const {
    return m_iDenounced.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aa7290
bool Diplomacy::HasDenounced(GameCore::PlayerTypes ePlayer) const {
    return m_iDenounced.get()[static_cast<size_t>(ePlayer)] >= 0;
}

// Linux XP2 RVA 0x2aa7410
bool Diplomacy::IsOccupyingOriginalCity(GameCore::PlayerTypes ePlayer) const {
    const auto index = static_cast<unsigned>(ePlayer);
    if (index >= static_cast<unsigned>(PlayerTypes::MAX_PLAYERS)) return 0;
    return m_bOccupiesOriginalCity.get()[static_cast<std::int64_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aa8d50
bool Diplomacy::HasPendingNotificationForAction(GameCore::AI::DiplomaticActions action,
                                                GameCore::PlayerTypes eTargetPlayer) const {
    const auto hAIAction = static_cast<AI::DiplomaticActions>(Types::GetHash(action));
    if (hAIAction == AI::DiplomaticActions::DIPLOACTION_VIEW_TRADE ||
        hAIAction == AI::DiplomaticActions::DIPLOACTION_VIEW_DEMAND_TRIBUTE) {
        if (HasPendingNotificationForAction(action, GetPlayer().GetID(), eTargetPlayer) &&
            HasPendingNotificationForAction(action, eTargetPlayer, GetPlayer().GetID()))
            return true;
    } else {
        if (HasPendingNotificationForAction(action, GetPlayer().GetID(), eTargetPlayer) ||
            HasPendingNotificationForAction(action, eTargetPlayer, GetPlayer().GetID()))
            return true;
    }
    return false;
}

// XP2 helper at 0x2aa8b60
static unsigned int ConvertAIDiplomaticActionID(GameCore::AI::DiplomaticActions action);

// Linux XP2 RVA 0x2aa8e00
bool Diplomacy::HasPendingNotificationForAction(GameCore::AI::DiplomaticActions action,
                                                GameCore::PlayerTypes eThisPlayer,
                                                GameCore::PlayerTypes eOtherPlayer) const {
    auto hAIAction = static_cast<AI::DiplomaticActions>(Types::GetHash(action));
    auto hAction = static_cast<GameCore::Diplomacy::Action::Types::Type>(ConvertAIDiplomaticActionID(hAIAction));
    bool bHasPendingDeal = false;
    bool bHasPendingDemand = false;
    if (Manager::GetInstance().IsValid(eThisPlayer)) {
        const auto& playerNotifications = Reporting::Notification::Manager::Get().GetPlayerNotifications(eThisPlayer);
        const auto& notifications = playerNotifications.GetList();
        for (auto* const notification : notifications) {
            if (static_cast<unsigned int>(notification->GetType()) == 0xe661da67u &&
                !notification->IsLocked() && !notification->IsDismissed() && !notification->IsExpired()) {
                const auto* session = static_cast<const Reporting::Notification::DiplomacySession*>(notification);
                if (eOtherPlayer == PlayerTypes::NO_PLAYER || session->GetOtherPlayer() == eOtherPlayer) {
                    auto statement = session->CreateStatement();
                    if (statement.get() != nullptr) {
                        if (statement->GetActionType() == GameCore::Diplomacy::Action::Types::Type::MAKE_DEAL &&
                            statement->ActionRequiresResponse()) {
                            if (hAIAction != AI::DiplomaticActions::DIPLOACTION_VIEW_TRADE &&
                                hAIAction != AI::DiplomaticActions::DIPLOACTION_VIEW_DEMAND_TRIBUTE) {
                                return true;
                            }
                            const auto dealAction = static_cast<const GameCore::Diplomacy::Statement::MakeDeal*>(
                                statement.get())->GetDealAction();
                            if (dealAction == GameCore::Diplomacy::Deal::ProposalAction::DEMANDED)
                                bHasPendingDemand = true;
                            else
                                bHasPendingDeal = true;
                        }
                        if (statement->GetActionType() == hAction) {
                            if (statement->ActionRequiresResponse()) return true;
                        }
                    }
                }
            }
        }
    }
    switch (hAIAction) {
    case AI::DiplomaticActions::DIPLOACTION_VIEW_TRADE:
        return !bHasPendingDeal;
    case AI::DiplomaticActions::DIPLOACTION_VIEW_DEMAND_TRIBUTE:
        return !bHasPendingDemand;
    default:
        break;
    }
    return false;
}

// Linux XP2 RVA 0x2aa9280
void Diplomacy::RemovePendingNotificationsForAction(GameCore::AI::DiplomaticActions action,
                                                    GameCore::PlayerTypes eOtherPlayer) {
    RemovePendingNotificationsForAction(action, GetPlayer().GetID(), eOtherPlayer,
                                         GameCore::Player::NotificationID());
    RemovePendingNotificationsForAction(action, eOtherPlayer, GetPlayer().GetID(),
                                         GameCore::Player::NotificationID());
}

// Linux XP2 RVA 0x2aa9300
void Diplomacy::RemoveOlderPendingNotificationsForAction(
    GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eOtherPlayer,
    GameCore::Player::NotificationID kNotificationID) {
    RemovePendingNotificationsForAction(action, GetPlayer().GetID(), eOtherPlayer, kNotificationID);
    RemovePendingNotificationsForAction(action, eOtherPlayer, GetPlayer().GetID(), kNotificationID);
}

// Linux XP2 RVA 0x2aa9090
void Diplomacy::RemovePendingNotificationsForAction(
    GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eThisPlayer,
    GameCore::PlayerTypes eOtherPlayer, GameCore::Player::NotificationID kNotificationID) {
    const unsigned int actionType = ConvertAIDiplomaticActionID(action);
    const auto& notifications = Reporting::Notification::Manager::Get()
                                    .GetPlayerNotifications(eThisPlayer)
                                    .GetList();
    for (const Reporting::Notification::Instance* notification : notifications) {
        if (!kNotificationID.IsValid() || notification->GetID() != kNotificationID) {
            if (static_cast<unsigned int>(notification->GetType()) != 0xe661da67u ||
                notification->IsExpired() || notification->IsDismissed()) {
                continue;
            }
            const auto* session =
                static_cast<const Reporting::Notification::DiplomacySession*>(notification);
            if (session->GetOtherPlayer() != eOtherPlayer) continue;
            std::unique_ptr<GameCore::Diplomacy::Statement::Instance> statement =
                session->CreateStatement();
            if (statement && static_cast<unsigned int>(statement->GetActionType()) == actionType &&
                statement->ActionRequiresResponse()) {
                Reporting::Notification::Manager::Edit().Dismiss(notification->GetID());
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2aaae30
void Diplomacy::ResetDenouncement(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != PlayerTypes::NO_PLAYER) m_iDenounced.edit()[static_cast<size_t>(ePlayer)] = -1;
}

// Linux XP2 RVA 0x2aac1a0
int Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes ePlayer) const {
    const auto index = static_cast<unsigned>(ePlayer);
    if (index >= static_cast<unsigned>(PlayerTypes::MAX_PLAYERS)) return 0;
    return m_iOfferedDeal.get()[static_cast<std::int64_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aac1f0
int Diplomacy::GetWarWearinessFrom(GameCore::PlayerTypes ePlayer) const {
    const auto index = static_cast<unsigned>(ePlayer);
    if (index >= static_cast<unsigned>(PlayerTypes::MAX_PLAYERS)) return 0;
    return m_iWarWeariness.get()[static_cast<std::int64_t>(ePlayer)];
}

// Linux XP2 RVA 0x2aae9b0
void Diplomacy::AddDynamicVisibility(int iValue, GameCore::DiplomaticVisibilitySources eSource, GameCore::DiplomaticSourceTypes eSourceType) {
    const DiploVisibilityAddition entry{iValue, eSource, eSourceType};
    m_aDynamicBonuses.edit().push_back(entry);
}

// Linux XP2 RVA 0x2aaf630
void Diplomacy::AddDiplomaticMovementModifier(GameCore::DiplomaticYieldSources eSource, int iTurnsActive, int iExtraMoves) {
    const DiplomaticMovementModifier entry{eSource, iTurnsActive, iExtraMoves};
    m_aDiplomaticMovementModifiers.edit().push_back(entry);
}

// Linux XP2 RVA 0x2aaf780
void Diplomacy::AddDiplomaticCombatModifier(GameCore::DiplomaticYieldSources eSource, int iTurnsActive, int iCombatBonus, bool bReligiousOnly) {
    const DiplomaticCombatModifier entry{eSource, iTurnsActive, iCombatBonus, bReligiousOnly};
    m_aDiplomaticCombatModifiers.edit().push_back(entry);
}

// Linux XP2 RVA 0x2aaf7c0
void Diplomacy::AddDiploActionPrereqOverride(GameCore::AI::DiplomaticActions eAction, GameCore::CivicTypes eCivic, GameCore::TechTypes eTech) {
    const DiploActionPrereqOverride entry{eAction, eCivic, eTech};
    m_aDiploActionOverrides.edit().push_back(entry);
}

// Linux XP2 RVA 0x2aaf7f0
void Diplomacy::AddBannedDiploActionsSpecificCivilizations(GameCore::AI::DiplomaticActions eAction, GameCore::CivilizationTypes eCiv) {
    const BannedDiploActionsSpecificCivilizations entry{eAction, eCiv};
    m_aBannedDiploActionsSpecificCivilizations.edit().push_back(entry);
}

// Linux XP2 RVA 0x2aa6f90
int Diplomacy::GetAtWarChangeTurn(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().GetWarChangedTurn(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aa72b0
bool Diplomacy::HasDefensivePact(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().IsInDefensivePact(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aa7860
bool Diplomacy::HasDeclaredFriendship(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().HasDeclaredFriendship(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aa78a0
bool Diplomacy::HasAllied(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().IsAllied(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aa78e0
bool Diplomacy::HasPermanentAlliance(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().IsPermanentlyAllied(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aa8780
TechTypes Diplomacy::GetResearchAgreementTech(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().GetResearchAgreementTech(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aab100
AllianceTypes Diplomacy::GetAllianceType(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().GetAllianceType(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aac4e0
int Diplomacy::GetGrievancesFromPlayer(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().GetGrievanceScore(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aaacc0
void Diplomacy::ApplyGrievancesFromPlayer(PlayerTypes ePlayer, int iDelta,
                                           const char* szDescriptionKey,
                                           const char* descriptArgKey, bool bAppend) {
    if (iDelta == 0) return;

    const int generationModifier = GetGrievanceGenerationModifier();
    const int otherGenerationModifier =
        Manager::GetInstance().GetPlayer(ePlayer).GetDiplomacy().GetGrievanceGenerationModifier();
    const unsigned int percent = unsigned(generationModifier) +
                                 unsigned(otherGenerationModifier) + 100u;
    const int adjustedDelta = static_cast<int>(
        static_cast<double>(static_cast<int>(percent * unsigned(iDelta))) * 0.01);

    Game::DiplomaticRelations::Edit().ChangeGrievanceAndTension(
        GetPlayer().GetID(), ePlayer, adjustedDelta);
    Reporting::Event::Send(0x7989583fu,
                           static_cast<int>(GetPlayer().GetID()),
                           static_cast<int>(ePlayer));

    Game::GrievanceLogItem kLogItem;
    kLogItem.m_eTarget = GetPlayer().GetID();
    kLogItem.m_eInitiator = ePlayer;
    kLogItem.m_iGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    kLogItem.m_iAmount = adjustedDelta;
    kLogItem.m_szDescriptionKey = szDescriptionKey;
    kLogItem.m_szDescArgKey = descriptArgKey ? descriptArgKey : "";
    Game::DiplomaticRelations::Edit().AddGrievanceLogEntry(kLogItem, bAppend);
}

// Linux XP2 RVA 0x2aac520
void Diplomacy::ForgiveGrievancesFromPlayer(PlayerTypes ePlayer, int iGrievanceDrop,
                                             const char* szDescriptionKey,
                                             const char* descriptArgKey, bool bAppend) {
    const int generationModifier = GetGrievanceGenerationModifier();
    const int otherGenerationModifier =
        Manager::GetInstance().GetPlayer(ePlayer).GetDiplomacy().GetGrievanceGenerationModifier();
    int iMultiplier = int(unsigned(generationModifier) +
                          unsigned(otherGenerationModifier) + 100u);
    int adjustedDrop = static_cast<int>(static_cast<double>(
        static_cast<int>(unsigned(iMultiplier) * unsigned(iGrievanceDrop))) * 0.01);

    adjustedDrop = (std::min)(
        adjustedDrop,
        Game::DiplomaticRelations::Get().GetGrievanceScore(GetPlayer().GetID(), ePlayer));
    if (adjustedDrop <= 0) return;

    const PlayerTypes currentPlayer = GetPlayer().GetID();
    adjustedDrop = -adjustedDrop;
    Game::DiplomaticRelations::Edit().ChangeGrievanceScore(currentPlayer, ePlayer, adjustedDrop);

    Game::GrievanceLogItem kLogItem;
    kLogItem.m_eTarget = GetPlayer().GetID();
    kLogItem.m_eInitiator = ePlayer;
    kLogItem.m_iGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    kLogItem.m_iAmount = adjustedDrop;
    kLogItem.m_szDescriptionKey = szDescriptionKey;
    kLogItem.m_szDescArgKey = descriptArgKey ? descriptArgKey : "";
    Game::DiplomaticRelations::Edit().AddGrievanceLogEntry(kLogItem, bAppend);
}

// Linux XP2 RVA 0x2aace40
int Diplomacy::GetDeclaredFriendshipTurn(PlayerTypes ePlayer) const {
    return Game::DiplomaticRelations::Get().GetDeclaredFriendshipTurn(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aab140
void Diplomacy::RenewAlliance(PlayerTypes ePlayer) {
    Game::DiplomaticRelations::Edit().ResetAllianceDuration(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aab180
void Diplomacy::SetPermanentAlliance(PlayerTypes ePlayer) {
    Game::DiplomaticRelations::Edit().SetPermanentAlliance(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aabbc0
void Diplomacy::SetResearchAgreementTech(PlayerTypes ePlayer, TechTypes eTech) {
    Game::DiplomaticRelations::Edit().SetResearchAgreementTech(GetPlayer().GetID(), ePlayer, eTech);
}

// Linux XP2 RVA 0x2aab9e0
void Diplomacy::SetHasDefensivePact(PlayerTypes ePlayer, bool bNewValue) {
    Game::DiplomaticRelations::Edit().SetIsInDefensivePact(GetPlayer().GetID(), ePlayer, bNewValue);
}

// Linux XP2 RVA 0x2aabb30
void Diplomacy::SetFightingJointWar(PlayerTypes target, PlayerTypes partner) {
    Game::DiplomaticRelations::Edit().SetJointWarTarget(GetPlayer().GetID(), partner, target);
}

// Linux XP2 RVA 0x2aabb80
bool Diplomacy::IsFightingAnyJointWarWith(PlayerTypes partner) const {
    return Game::DiplomaticRelations::Get().GetJointWarTarget(GetPlayer().GetID(), partner) != PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2aa4bb0
bool Diplomacy::IsAtWarWith(PlayerTypes ePlayer) const {
    const auto* other = Manager::GetInstance().GetValidPlayer(ePlayer);
    if (other && other->IsAlive()) return Game::DiplomaticRelations::Get().IsAtWar(GetPlayer().GetID(), ePlayer);
    return false;
}

// Linux XP2 RVA 0x2aa65a0
bool Diplomacy::HasMet(PlayerTypes ePlayer) const {
    if (!Manager::GetInstance().IsValid(ePlayer) || ePlayer == GetPlayer().GetID()) return false;
    return Game::DiplomaticRelations::Get().HasMet(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aaa040
int Diplomacy::GetMetTurn(PlayerTypes ePlayer) const {
    if (!Manager::GetInstance().IsValid(ePlayer) || ePlayer == GetPlayer().GetID()) return -1;
    return Game::DiplomaticRelations::Get().GetMetTurn(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aaa0b0
EraTypes Diplomacy::GetMetEra(PlayerTypes ePlayer) const {
    if (!Manager::GetInstance().IsValid(ePlayer) || ePlayer == GetPlayer().GetID()) return EraTypes(-1);
    return EraTypes(m_iEraPlayerMet.get()[static_cast<std::int64_t>(ePlayer)]);
}

// Linux XP2 RVA 0x2aa8730
bool Diplomacy::HasOpenBordersFrom(PlayerTypes ePlayer) const {
    return m_iOpenBordersFromCount.get()[static_cast<std::int64_t>(ePlayer)] != 0 || HasAllied(ePlayer) || HasPermanentAlliance(ePlayer);
}

// Linux XP2 RVA 0x2aaa150
void Diplomacy::SetHasOpenBordersFrom(PlayerTypes player, bool value) {
    int iCurrentCount = m_iOpenBordersFromCount.get()[static_cast<std::int64_t>(player)];
    int iNewCount = iCurrentCount + (value ? 1 : -1);
    if (iNewCount < 0) iNewCount = 0;
    m_iOpenBordersFromCount.edit()[static_cast<std::int64_t>(player)] = iNewCount;

    if (iNewCount == 0) {
        m_iOpenBordersEndedTurn.edit()[static_cast<std::int64_t>(player)] =
            Context::Globals::GetGame()->GetCurrentGameTurn();
    }
    if (iNewCount == 1 && value) {
        Context::Globals::GetGame()->GetSignals().OnOpenBordersDeclared.Dispatch(
            &Manager::GetInstance().GetPlayer(GetPlayer().GetID()),
            &Manager::GetInstance().GetPlayer(player));
    } else if (iNewCount == 0) {
        ExpelFromTerritory(player, ExpelReason::BORDER_CLOSED, nullptr);
        Context::Globals::GetGame()->GetSignals().OnOpenBordersEnded.Dispatch(
            &Manager::GetInstance().GetPlayer(GetPlayer().GetID()),
            &Manager::GetInstance().GetPlayer(player));
    }

    Reporting::Event::Send(0x52e2805cu, static_cast<int>(GetPlayer().GetID()), value);
}

// Linux XP2 RVA 0x2aa7240
bool Diplomacy::HasBeenDenouncedBy(PlayerTypes ePlayer) const {
    auto&& v_ = Manager::GetInstance();
    return v_.GetPlayer(ePlayer).GetDiplomacy().HasDenounced(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2aa9390
bool Diplomacy::IsDealItemValid(const GameCore::Diplomacy::Deal::Item::Instance& kItem) const {
    using GameCore::Diplomacy::Deal::Item::ActionTypes;
    using GameCore::Diplomacy::Deal::Item::Agreements;

    if (kItem.GetType() == static_cast<uint>(GameCore::Diplomacy::Deal::Item::Types::AGREEMENTS) &&
        Manager::GetInstance().IsValid(kItem.GetToPlayer())) {
        const Instance& recipient = Context::Globals::GetPlayer(kItem.GetToPlayer());
        const ActionTypes agreementType = static_cast<const Agreements&>(kItem).GetAgreementType();
        if (agreementType == ActionTypes::RESEARCH_AGREEMENT) {
            const TechTypes eTech = static_cast<TechTypes>(Types::GetIndex(
                static_cast<TechTypes>(static_cast<uint>(kItem.GetValueType()))));
            if (!recipient.GetTechs().HasBoostBeenTriggered(eTech) &&
                !m_pPlayer->GetTechs().HasBoostBeenTriggered(eTech) &&
                !recipient.GetTechs().HasTech(eTech) && !m_pPlayer->GetTechs().HasTech(eTech)) {
                if (recipient.GetTechs().CanResearch(eTech) ||
                    m_pPlayer->GetTechs().CanResearch(eTech)) {
                    for (auto* const player : Context::Globals::GetPlayerManager().EditAliveMajors()) {
                        if (GetResearchAgreementTech(player->GetID()) == eTech) return false;
                    }
                    return true;
                }
            }
        } else if (agreementType == ActionTypes::JOINT_WAR) {
            const PlayerTypes opponent = static_cast<PlayerTypes>(
                static_cast<uint>(kItem.GetValueType()));
            WarTypes warType = IsJointWarTypeAllowed(WarTypes::GOLDEN_AGE_WAR,
                                                     recipient.GetID(), opponent)
                ? WarTypes::GOLDEN_AGE_WAR
                : WarTypes::FORMAL_WAR;
            if (kItem.GetParameters().FindVariant(0xc9f3bfe3u)) {
                warType = static_cast<WarTypes>(static_cast<uint>(
                    kItem.GetParameters().GetVariant(0xc9f3bfe3u)));
            }

            if (!Manager::GetInstance().IsValid(opponent) ||
                !Manager::GetInstance().IsAlive(opponent) ||
                !Manager::GetInstance().IsMajor(opponent)) {
                return false;
            }
            if (GameCore::Rules::Players::Get().AreOnSameTeam(m_pPlayer->GetID(), opponent) ||
                GameCore::Rules::Players::Get().AreOnSameTeam(recipient.GetID(), opponent)) return false;
            if (HasAllied(opponent) || recipient.GetDiplomacy().HasAllied(opponent)) return false;
            if (HasDeclaredFriendship(opponent) ||
                recipient.GetDiplomacy().HasDeclaredFriendship(opponent)) return false;
            if (IsAtWarWith(opponent) || recipient.GetDiplomacy().IsAtWarWith(opponent)) return false;
            if (!HasMet(opponent) || !recipient.GetDiplomacy().HasMet(opponent)) {
                return false;
            }
            if (!IsJointWarTypeAllowed(warType, recipient.GetID(), opponent)) {
                return false;
            }
            if (CanDeclareWarOn(opponent, WarTypes::JOINT_WAR, true, false, -1, nullptr) &&
                recipient.GetDiplomacy().CanDeclareWarOn(opponent, WarTypes::JOINT_WAR, true, false, -1, nullptr)) {
                return true;
            }
        } else if (ActionTypes::THIRD_PARTY_WAR == agreementType) {
            const PlayerTypes opponent = static_cast<PlayerTypes>(
                static_cast<uint>(kItem.GetValueType()));
            WarTypes warType = IsThirdPartyWarTypeAllowed(WarTypes::GOLDEN_AGE_WAR,
                                                          recipient.GetID(), opponent)
                ? WarTypes::GOLDEN_AGE_WAR
                : WarTypes::FORMAL_WAR;
            if (kItem.GetParameters().FindVariant(0xc9f3bfe3u)) {
                warType = static_cast<WarTypes>(static_cast<uint>(
                    kItem.GetParameters().GetVariant(0xc9f3bfe3u)));
            }

            if (!Manager::GetInstance().IsValid(opponent) ||
                !Manager::GetInstance().IsAlive(opponent) ||
                !Manager::GetInstance().IsMajor(opponent)) {
                return false;
            }
            if (!recipient.GetDiplomacy().IsAtWarWith(opponent)) {
                return false;
            }
            if (GameCore::Rules::Players::Get().AreOnSameTeam(m_pPlayer->GetID(), opponent)) return false;
            if (HasAllied(opponent)) return false;
            if (HasDeclaredFriendship(opponent)) return false;
            if (IsAtWarWith(opponent)) return false;
            if (!HasMet(opponent) || !recipient.GetDiplomacy().HasMet(opponent)) {
                return false;
            }
            if (!IsThirdPartyWarTypeAllowed(warType, recipient.GetID(), opponent)) {
                return false;
            }
            if (CanDeclareWarOn(opponent, WarTypes::JOINT_WAR, true, false, -1, nullptr) == true) {
                return true;
            }
        } else if (agreementType == ActionTypes::ALLIANCE) {
            if (HasAllied(recipient.GetID())) return false;
            const AllianceTypes alliance = static_cast<AllianceTypes>(
                static_cast<uint>(kItem.GetValueType()));
            if (!(GetPlayerWithAllianceType(alliance) != PlayerTypes::NO_PLAYER ||
                recipient.GetDiplomacy().GetPlayerWithAllianceType(alliance) != PlayerTypes::NO_PLAYER)) return true;
            return false;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2aa99f0
bool Diplomacy::IsJointWarTypeAllowed(WarTypes warType, PlayerTypes partner,
                                      PlayerTypes opponent) const {
    const auto* otherPlayer = Manager::GetInstance().GetValidPlayer(partner);
    const auto* enemyPlayer = Manager::GetInstance().GetValidPlayer(opponent);
    if (!enemyPlayer || !otherPlayer || !otherPlayer->IsMajor() || !enemyPlayer->IsMajor() ||
        !otherPlayer->IsAlive() || !enemyPlayer->IsAlive()) return false;

    switch (warType) {
    case WarTypes::FORMAL_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR, opponent, false, false, false, nullptr);
    case WarTypes::HOLY_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR, opponent, false, false, false, nullptr);
    case WarTypes::COLONIAL_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR, opponent, false, false, false, nullptr);
    case WarTypes::LIBERATION_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR, opponent, false, false, false, nullptr);
    case WarTypes::PROTECTORATE_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR, opponent, false, false, false, nullptr);
    case WarTypes::RECONQUEST_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR, opponent, false, false, false, nullptr);
    case WarTypes::TERRITORIAL_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR, opponent, false, false, false, nullptr);
    case WarTypes::GOLDEN_AGE_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, opponent, false, false, false, nullptr);
    case WarTypes::WAR_OF_RETRIBUTION:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, opponent, false, false, false, nullptr);
    case WarTypes::IDEOLOGICAL_WAR:
        return IsDiplomaticActionValidIgnoringNotifications(AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, opponent, false, false, false, nullptr) ||
               otherPlayer->GetDiplomacy().IsDiplomaticActionValidIgnoringNotifications(
                   AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, opponent, false, false, false, nullptr);
    default:
        return false;
    }
}

// Linux XP2 RVA 0x2aa9bb0
bool Diplomacy::IsThirdPartyWarTypeAllowed(WarTypes warType, PlayerTypes partner,
                                           PlayerTypes opponent) const {
    const auto* enemyPlayer = Manager::GetInstance().GetValidPlayer(opponent);
    const auto* otherPlayer = Manager::GetInstance().GetValidPlayer(partner);
    if (!enemyPlayer || !otherPlayer) return false;
    if (!otherPlayer->IsMajor()) return false;
    if (!enemyPlayer->IsMajor()) return false;
    if (!otherPlayer->IsAlive()) return false;
    const bool enemyIsAlive = enemyPlayer->IsAlive();
    if (warType == WarTypes::SURPRISE_WAR) return false;
    if (!enemyIsAlive) return false;

    if (warType == Game::DiplomaticRelations::Get().GetWarType(partner, opponent)) return true;

    if (warType == WarTypes::FORMAL_WAR) {
        return IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR, opponent, false,
                                       true, true, nullptr, false);
    }
    if (warType == WarTypes::RECONQUEST_WAR) {
        return IsDiplomaticActionValid(
            AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR, opponent, false, false, false, nullptr,
            false);
    }

    switch (warType) {
        case WarTypes::PROTECTORATE_WAR:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR, opponent, false, false, false,
                nullptr, false);
        case WarTypes::GOLDEN_AGE_WAR:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, opponent, false, false, false,
                nullptr, false);
        case WarTypes::WAR_OF_RETRIBUTION:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, opponent, false, false, false,
                nullptr, false);
        case WarTypes::LIBERATION_WAR:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR, opponent, false, false, false,
                nullptr, false);
        case WarTypes::HOLY_WAR:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR, opponent, false, false, false, nullptr,
                false);
        case WarTypes::TERRITORIAL_WAR:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR, opponent, false, false, false,
                nullptr, false);
        case WarTypes::IDEOLOGICAL_WAR:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, opponent, false, false, false,
                nullptr, false);
        case WarTypes::COLONIAL_WAR:
            return IsDiplomaticActionValid(
                AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR, opponent, false, false, false,
                nullptr, false);
        default:
            return false;
    }
}

// Linux XP2 RVA 0x2aa6fd0
bool Diplomacy::AreTeamsFriendly(PlayerTypes otherPlayer) const {
    if (!Manager::Get().IsValid(otherPlayer)) return false;

    const TeamTypes eDeclaringTeam = m_pPlayer->GetTeam();
    const TeamTypes eRecipientTeam = Context::Globals::GetPlayer(otherPlayer).GetTeam();
    if (eDeclaringTeam == TeamTypes(-1) || eRecipientTeam == TeamTypes(-1)) {
        return HasDeclaredFriendship(otherPlayer) || HasAllied(otherPlayer) || HasPermanentAlliance(otherPlayer);
    }

    for (auto* const pDeclarePlayer : Context::Globals::GetPlayerManager().GetAlive()) {
        if (pDeclarePlayer->GetTeam() == eDeclaringTeam) {
            for (auto* const pRecipientPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
                if (pDeclarePlayer->GetID() == pRecipientPlayer->GetID()) continue;
                if (pRecipientPlayer->GetTeam() == eRecipientTeam) {
                    if (pDeclarePlayer->GetDiplomacy().HasDeclaredFriendship(pRecipientPlayer->GetID()))
                        return true;
                    if (pDeclarePlayer->GetDiplomacy().HasAllied(pRecipientPlayer->GetID()))
                        return true;
                    if (pDeclarePlayer->GetDiplomacy().HasPermanentAlliance(pRecipientPlayer->GetID()))
                        return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2aa4de0
void Diplomacy::DeclareWarOn(PlayerTypes eRecipient, WarTypes warType,
                             bool overrideChecks, bool assumeDenouncement,
                             bool bIsJointWar) {
    if (eRecipient == PlayerTypes::NO_PLAYER) return;

    const TeamTypes eDeclaringTeam = m_pPlayer->GetTeam();
    const TeamTypes eRecipientTeam = Context::Globals::GetPlayer(eRecipient).GetTeam();
    if (!overrideChecks &&
        !CanDeclareWarOn(eRecipient, warType, assumeDenouncement, false, -1, nullptr)) {
        return;
    }

    if (eDeclaringTeam == TeamTypes(-1) || eRecipientTeam == TeamTypes(-1)) {
        IndividualDeclareWarOn(eRecipient, warType, overrideChecks, bIsJointWar);
        return;
    }

    Game::DiplomaticRelations::Edit().LogTeamWarDeclaration(
        m_pPlayer.get(), eRecipientTeam, warType, true);
    for (Instance* const pDeclarePlayer : Context::Globals::GetPlayerManager().EditAlive()) {
        if (pDeclarePlayer->GetTeam() != eDeclaringTeam) continue;
        for (Instance* const pRecipientPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
            if (pDeclarePlayer->GetID() == pRecipientPlayer->GetID()) continue;
            if (pRecipientPlayer->GetTeam() != eRecipientTeam) continue;
            pDeclarePlayer->EditDiplomacy().IndividualDeclareWarOn(
                pRecipientPlayer->GetID(), warType, true, bIsJointWar);
        }
    }
    Game::DiplomaticRelations::Edit().LogTeamWarDeclaration(
        m_pPlayer.get(), eRecipientTeam, warType, false);
}

// Linux XP2 RVA 0x2aa6610
void Diplomacy::MakePeaceWith(PlayerTypes recipient, bool overrideChecks) {
    const TeamTypes eDeclaringTeam = m_pPlayer->GetTeam();
    const TeamTypes eRecipientTeam = Context::Globals::GetPlayer(recipient).GetTeam();
    if (eDeclaringTeam == TeamTypes(-1) || eRecipientTeam == TeamTypes(-1)) {
        IndividualMakePeaceWith(recipient, overrideChecks);
        return;
    }

    if (!overrideChecks && !CanMakePeaceWith(recipient, false, nullptr)) return;
    for (auto* const pDeclarePlayer : Context::Globals::GetPlayerManager().EditAlive()) {
        if (pDeclarePlayer->GetTeam() != eDeclaringTeam) continue;
        for (auto* const pRecipientPlayer : Context::Globals::GetPlayerManager().EditAlive()) {
            if (pDeclarePlayer->GetID() == pRecipientPlayer->GetID()) continue;
            if (pRecipientPlayer->GetTeam() != eRecipientTeam) continue;
            pDeclarePlayer->EditDiplomacy().IndividualMakePeaceWith(pRecipientPlayer->GetID(),
                                                                   true);
        }
    }
}

// Linux XP2 RVA 0x2aa67b0
void Diplomacy::IndividualMakePeaceWith(PlayerTypes eRecipient, bool isTeamPeace) {
    const bool bIgnoreTurnLimit = GetPlayer().GetInfluence().HasSuzerain() | isTeamPeace;
    if (CanMakePeaceWith(eRecipient, bIgnoreTurnLimit, nullptr) == false) return;

    Instance& recipient = Context::Globals::GetPlayer(eRecipient);
    auto&& v_ = Game::DiplomaticRelations::Edit();
    v_.SetAtWar(
        GetPlayer().GetID(), eRecipient, static_cast<WarTypes>(-1));

    if (recipient.GetInfluence().CanReceiveInfluence()) {
        recipient.EditInfluence().UnblockInfluenceFrom(GetPlayer().GetID());
    }

    ResetOccupiedCities(eRecipient);
    recipient.EditDiplomacy().ResetOccupiedCities(m_pPlayer->GetID());

    const int iWarWearinessDrop =
        -Context::Globals::GetParameters()->WAR_WEARINESS_DECAY_PEACE_DECLARED();
    ChangeWarWearinessFrom(eRecipient, iWarWearinessDrop, "We Made Peace");
    recipient.EditDiplomacy().ChangeWarWearinessFrom(
        GetPlayer().GetID(), iWarWearinessDrop, "They Made Peace");

    Context::Globals::GetGame()->GetSignals().OnPeaceDeclared.Dispatch(
        m_pPlayer.edit(), &recipient);

    Localization::String szMessage =
        Localization::Lookup("LOC_NOTIFICATION_MAKE_PEACE_MESSAGE");
    Localization::String szSummary =
        Localization::Lookup("LOC_NOTIFICATION_MAKE_PEACE_SUMMARY");
    szSummary << GetPlayer().GetName();
    szSummary << recipient.GetName();

    for (Instance* curPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
        const PlayerTypes curPlayerID = curPlayer->GetID();
        if (curPlayerID != GetPlayer().GetID() && curPlayerID != eRecipient &&
            (!curPlayer->GetDiplomacy().HasMet(GetPlayer().GetID()) ||
             !curPlayer->GetDiplomacy().HasMet(eRecipient))) {
            continue;
        }

        Reporting::Notification::Type eType(0x492b0432u);
        if (!recipient.IsMajor() || !m_pPlayer->IsMajor()) {
            eType = Reporting::Notification::Type(0xab7dbb2eu);
        }
        Reporting::Notification::Send(curPlayerID, eType, szMessage, szSummary,
            Reporting::Value(0xf06a2af2u, static_cast<int>(GetPlayer().GetID())),
            Reporting::Value(0x876d1a64u, static_cast<int>(eRecipient)));
    }

    Reporting::Event::Send(0x41d2c9c0u,
                          static_cast<int>(GetPlayer().GetID()), static_cast<int>(eRecipient));
}

// Linux XP2 RVA 0x2aa6ba0
bool Diplomacy::CanMakePeaceWith(PlayerTypes recipient, bool ignoreTurnLimit,
                                 Data::TypedVariantMap* results) const {
    const auto* action = Definitions::GetDiplomaticActionDefinitions().Find(0x209afa81u);
    const char* actionName = action ? action->GetName() : "";

    if (Context::Globals::GetParameters()->DIPLOMACY_WAR_LAST_FOREVER()) {
        if (results) {
            Localization::String reason = Localization::Lookup(
                "LOC_DIPLOMACY_ACTION_FAILURE_REASON_WAR_WITHOUT_END");
            reason << actionName;
            GameCore::Reporting::AddString(*results, 0xbd03bdd8u, reason);
        }
        return false;
    }

    int minimumTurns = Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->DIPLOMACY_WAR_MIN_TURNS(),
        GameSpeed_ScalingTypes::SCALING_HALF);
    if (ignoreTurnLimit) minimumTurns = 0;

    const auto& otherPlayer = Context::Globals::GetPlayer(recipient);
    if (!otherPlayer.IsMajor()) {
        const PlayerTypes suzerain = otherPlayer.GetInfluence().GetSuzerain();
        if (suzerain != PlayerTypes(-1) && m_pPlayer->IsAtWarWith(suzerain)) return false;
    }

    const int warChangedTurn = GetAtWarChangeTurn(recipient);
    if (warChangedTurn == -1 || Game::DiplomaticRelations::Get().GetWarType(m_pPlayer->GetID(), recipient) ==
        WarTypes::SUZERAIN_WAR) return true;

    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const bool allowed = GetAtWarChangeTurn(recipient) + minimumTurns <= currentTurn;
    if (!allowed && results) {
        Localization::String reason = Localization::Lookup(
            "LOC_DIPLOMACY_ACTION_FAILURE_REASON_WAR_TOO_RECENT");
        reason << actionName;
        reason << minimumTurns;
        reason << (minimumTurns - currentTurn + GetAtWarChangeTurn(recipient));
        GameCore::Reporting::AddString(*results, 0xbd03bdd8u, reason);
    }
    return allowed;
}

// Linux XP2 RVA 0x2aaaba0
bool Diplomacy::IsEnforcingBorders(PlayerTypes ePlayer) const {
    const auto& other = Context::Globals::GetPlayer(ePlayer);
    if (HasOpenBordersFrom(other.GetID())) return false;
    return other.GetDiplomacy().CanEnforceBorders();
}

// Linux XP2 RVA 0x2aaae80
void Diplomacy::SetHasAllied(PlayerTypes ePlayer, AllianceTypes eNewValue) {
    m_pPlayer->GetTeam();
    Context::Globals::GetPlayer(ePlayer).GetTeam();
    IndividualSetHasAllied(ePlayer, eNewValue);
}

// Linux XP2 RVA 0x2aaaec0
void Diplomacy::IndividualSetHasAllied(PlayerTypes player, AllianceTypes newAlliance) {
    Instance* otherPlayer = Manager::EditInstance().EditValidPlayer(player);
    if (!otherPlayer) return;

    const AllianceTypes oldAlliance = GetAllianceType(player);
    if (oldAlliance == newAlliance) return;

    Game::DiplomaticRelations::Edit().SetIsAllied(GetPlayer().GetID(), player, newAlliance);
    if (!HasPermanentAlliance(player)) {
        if (newAlliance != AllianceTypes::NO_ALLIANCE &&
            oldAlliance == AllianceTypes::NO_ALLIANCE) {
            SetHasOpenBordersFrom(player, true);
            otherPlayer->EditDiplomacy().SetHasOpenBordersFrom(GetPlayer().GetID(), true);
        } else if (newAlliance == AllianceTypes::NO_ALLIANCE &&
                   oldAlliance != AllianceTypes::NO_ALLIANCE) {
            SetHasOpenBordersFrom(player, false);
            otherPlayer->EditDiplomacy().SetHasOpenBordersFrom(GetPlayer().GetID(), false);
        }
    }

    for (auto& city : EditPlayer().EditCities()) {
        Rules::Espionage::Get().DisplaceSpiesOnAlliance(&city, otherPlayer->GetID());
    }
    for (auto& city : otherPlayer->EditCities()) {
        Rules::Espionage::Get().DisplaceSpiesOnAlliance(&city, EditPlayer().GetID());
    }
    RecheckVisibilityOn(player);
}

// Linux XP2 RVA 0x2aac1c0
void Diplomacy::SetLastTurnOfferedDeal(PlayerTypes ePlayer, int iTurn) {
    if (unsigned(ePlayer) < 64) m_iOfferedDeal.edit()[static_cast<std::int64_t>(ePlayer)] = iTurn;
}

// Linux XP2 RVA 0x2aa1af0
void Diplomacy::StartTradeRouteFrom(const CityID & origin, const CityID & destination) {
    if (origin.GetOwner() == GetPlayer().GetID()) RecheckVisibilityOn(destination.GetOwner());
}

// Linux XP2 RVA 0x2aa1b40
void Diplomacy::EndTradeRouteFrom(const Instance * fromPlyr, const Instance * toPlyr, CityID cityID, CityID destinationCityID, bool successfulCompletion) {
    if (fromPlyr->GetID() == GetPlayer().GetID()) RecheckVisibilityOn(toPlyr->GetID());
}

// Linux XP2 RVA 0x2aa1db0
void Diplomacy::OnPlayerTurnStart(const Instance * player) {
    if (player != m_pPlayer.get()) return;
    ProcessPromises();
    UpdateIncursionData();
}

// Linux XP2 RVA 0x2aa2070
void Diplomacy::OnNukeUsed(const Instance * aggressor, const PlotCoord & target, const WMDTypes eWMD) {
    if (IsAtWarWith(aggressor->GetID())) ++m_iNukesUsedAgainstYou.edit()[static_cast<std::int64_t>(aggressor->GetID())];
}

// Linux XP2 RVA 0x2aab2d0
int Diplomacy::GetAlliancePointsWithPlayer(PlayerTypes otherPlayer) const {
    return unsigned(otherPlayer) < m_iAlliancePointsPerPlayer.get().size() ? m_iAlliancePointsPerPlayer.get()[unsigned(otherPlayer)] : 0;
}

// Linux XP2 RVA 0x2aab310
void Diplomacy::ChangeAlliancePointsWithPlayer(PlayerTypes otherPlayer, int xChange) {
    if (unsigned(otherPlayer) < m_iAlliancePointsPerPlayer.get().size())
        m_iAlliancePointsPerPlayer.edit()[unsigned(otherPlayer)] += xChange;
}

// Linux XP2 RVA 0x2ab1010
bool Diplomacy::IsBlockedEntry(UnitTypes eUnit) const {
    return m_abUnitsBlockedEntry.get()[static_cast<std::int64_t>(eUnit)];
}

// Linux XP2 RVA 0x2ab1030
void Diplomacy::SetBlockedEntry(UnitTypes eUnit, bool bNewValue) {
    m_abUnitsBlockedEntry.edit()[static_cast<std::int64_t>(eUnit)] = bNewValue;
    if (!bNewValue) return;

    for (auto* pkPlayer : Manager::GetInstance().EditAlive()) {
        if (pkPlayer->GetID() != GetPlayer().GetID()) {
            if (!pkPlayer->IsAlive()) continue;

            PlotCoord kExpelPlot;
            const bool bExpelledOne = pkPlayer->EditDiplomacy().ExpelFromTerritory(
                GetPlayer().GetID(), ExpelReason::POLICY_CHANGE, &kExpelPlot);
            if (bExpelledOne) {
                Localization::String szMessage, szSummary;
                szSummary = Localization::Lookup(
                    "LOC_NOTIFICATION_ROCK_BANDS_PROHIBITED_SUMMARY");
                szSummary << GetPlayer().GetName();
                szMessage = Localization::Lookup(
                    "LOC_NOTIFICATION_ROCK_BANDS_PROHIBITED_MESSAGE");
                szMessage << GetPlayer().GetName();
                Reporting::Notification::Send(
                    pkPlayer->GetID(), 0x90fa1800u, kExpelPlot,
                    szMessage, szSummary);
            }
        }
    }
}

// Linux XP2 RVA 0x2aa72f0
bool Diplomacy::GetBannedDiploActions(AI::DiplomaticActions eAction) const {
    if (int(eAction) == -1) return false;
    const auto* action = Definitions::GetDiplomaticActionDefinitions().Find(unsigned(eAction));
    if (action) return m_aiBannedDiploActions.get()[action->GetCollectionIndex()] > 0;
    return false;
}

// Linux XP2 RVA 0x2aacbf0
int Diplomacy::AdjustCityWarmongerBySize(int iWarmongerPoints, const City::Instance * pkCity) const {
    const int size = pkCity->GetPopulation();
    const int average = City::Manager::GetGameAverageCitySize();
    if (size < average) iWarmongerPoints -= int(unsigned(average - size) * unsigned(iWarmongerPoints)) / average;
    return iWarmongerPoints;
}

// Linux XP2 RVA 0x2aac7b0
int Diplomacy::ComputeCityWarmongerPoints(const City::Instance* city,
                                          PlayerTypes otherPlayer,
                                          WarTypes warType, bool raze) const {
    if (Context::Globals::GetPlayer(otherPlayer).IsFreeCities()) return 0;

    if (warType == WarTypes::NO_WAR) {
        warType = Game::DiplomaticRelations::Get().GetWarType(city->GetOwner(), otherPlayer);
        if (warType == WarTypes::NO_WAR) {
            if (!Context::Globals::GetPlayer(otherPlayer).IsMajor()) {
                int points = Context::Globals::GetParameters()
                    ->GRIEVANCES_ALL_PLAYERS_CITY_STATE_CONQUEST();
                if (raze) {
                    points = points * Context::Globals::GetParameters()
                        ->WARMONGER_RAZE_PENALTY_PERCENT() / 100;
                }
                return points;
            }
            warType = WarTypes::SURPRISE_WAR;
        }
    }

    const Definition::DiplomaticActionCollection& actions =
        Definitions::GetDiplomaticActionDefinitions();
    const uint formalWar = 0x1379da9eu;
    int iWarmongerPercent = 0;
    Definition::DiplomaticActionReference actionRef = nullptr;
    switch (warType) {
    case WarTypes::JOINT_WAR:
        actionRef = actions.Find(0x236dda8au);
        break;
    case WarTypes::SURPRISE_WAR:
        actionRef = actions.Find(0x1b4d9d8fu);
        break;
    case WarTypes::FORMAL_WAR:
        actionRef = actions.Find(formalWar);
        break;
    case WarTypes::HOLY_WAR:
        actionRef = actions.Find(0x254de4eau);
        break;
    case WarTypes::RECONQUEST_WAR:
        if (city->GetOriginalOwner() == GetPlayer().GetID())
            actionRef = actions.Find(0xb79338fau);
        else
            actionRef = actions.Find(formalWar);
        break;
    case WarTypes::LIBERATION_WAR:
        {
            const PlayerTypes originalOwner = city->GetOriginalOwner();
            if (city->GetOwner() == originalOwner && (HasDeclaredFriendship(originalOwner) || HasAllied(originalOwner)))
                actionRef = actions.Find(0x3d16f838u);
            else
                actionRef = actions.Find(formalWar);
        }
        break;
    case WarTypes::PROTECTORATE_WAR:
        actionRef = actions.Find(0x49ec28f1u);
        break;
    case WarTypes::COLONIAL_WAR:
        actionRef = actions.Find(0x79083542u);
        break;
    case WarTypes::TERRITORIAL_WAR:
        actionRef = actions.Find(0x8ae1da02u);
        break;
    case WarTypes::GOLDEN_AGE_WAR:
        actionRef = actions.Find(0x15b9a4dbu);
        break;
    case WarTypes::WAR_OF_RETRIBUTION:
        actionRef = actions.Find(0x01d50f1cu);
        break;
    case WarTypes::IDEOLOGICAL_WAR:
        actionRef = actions.Find(0x64219cd1u);
        break;
    case WarTypes::EMERGENCY_WAR: {
        ::Types::Vector<const Emergency::Instance*, ::Types::LinearAlloc::Default<1, 0>> emergencies;
        Emergency::Manager::Get().GetCurrentEmergencies(emergencies);
        bool emergencyParticipant = false;
        for (const Emergency::Instance* emergency : emergencies) {
            if (emergency->GetTarget() == otherPlayer &&
                emergency->ContainsPlayerID(GetPlayer().GetID())) {
                emergencyParticipant = true;
                break;
            }
        }
        if (!emergencyParticipant) {
            actionRef = actions.Find(formalWar);
            break;
        }
    }
        [[fallthrough]];
    case WarTypes::SUZERAIN_WAR:
    case WarTypes::DEFENSIVE_PACT:
        if (raze || city->GetOriginalOwner() != city->GetOwner()) actionRef = actions.Find(formalWar);
        break;
    default:
        break;
    }

    if (actionRef) {
        iWarmongerPercent = raze ? actionRef->GetRazeWarmongerPercent()
                                 : actionRef->GetCaptureWarmongerPercent();
    }
    const int percent = Context::Globals::GetParameters()->WARMONGER_CITY_PERCENT_OF_DOW();
    return AdjustCityWarmongerBySize(iWarmongerPercent * percent / 100, city);
}

// Linux XP2 RVA 0x2aad070
eastl::vector<PlayerTypes, eastl::allocator> Diplomacy::GetJointWarExperiencePartners(PlayerTypes eOpponent, int & iRange) const {
    eastl::vector<PlayerTypes, eastl::allocator> aReturnList;
    int iMultiplier;
    return GetJointWarPartners(eOpponent, iMultiplier, iRange);
}

// Linux XP2 RVA 0x2aad0d0
eastl::vector<PlayerTypes, eastl::allocator> Diplomacy::GetJointWarPartners(
    PlayerTypes eOpponent, int& iMultiplier, int& iRange) const {
    PlayerTypes eJointWarBuffPlayer = PlayerTypes::NO_PLAYER;
    eastl::vector<PlayerTypes, eastl::allocator> aPartners;
    Manager& kPlayerManager = Manager::GetInstance();
    if (!kPlayerManager.IsValid(eOpponent)) return aPartners;
    if (Context::Globals::GetPlayer(eOpponent).IsBarbarian()) return aPartners;

    for (auto* const& kPlayer : kPlayerManager.GetAliveMajors()) {
        if (!kPlayer->GetDiplomacy().IsAtWarWith(eOpponent)) continue;
        if (kPlayer->GetDiplomacy().GetJointWarExperienceRange() <= 0 &&
            kPlayer->GetDiplomacy().GetJointWarPlunderMultiplier() <= 0) continue;

        eJointWarBuffPlayer = kPlayer->GetID();
        iMultiplier = kPlayer->GetDiplomacy().GetJointWarPlunderMultiplier();
        iRange = kPlayer->GetDiplomacy().GetJointWarExperienceRange();
    }

    if (eJointWarBuffPlayer == PlayerTypes::NO_PLAYER) return aPartners;
    for (auto* const& kPlayer : kPlayerManager.GetAliveMajors()) {
        if (kPlayer->GetID() == eJointWarBuffPlayer) {
            aPartners.push_back(kPlayer->GetID());
            continue;
        }
        if (kPlayer->GetDiplomacy().HasAllied(eJointWarBuffPlayer) &&
            kPlayer->GetDiplomacy().IsAtWarWith(eOpponent)) {
            aPartners.push_back(kPlayer->GetID());
        }
    }
    return aPartners;
}

// Linux XP2 RVA 0x2aad2d0
eastl::vector<PlayerTypes, eastl::allocator> Diplomacy::GetJointWarPlunderPartners(PlayerTypes eOpponent, int & iMultiplier) const {
    eastl::vector<PlayerTypes, eastl::allocator> aReturnList;
    int iRange;
    return GetJointWarPartners(eOpponent, iMultiplier, iRange);
}

// Linux XP2 RVA 0x2aaf400
void Diplomacy::AddDiplomaticYieldModifier(DiplomaticYieldSources eSource, int iTurnsActive, YieldTypes eYield, int iYieldModifier, bool bStackWithOtherDiploYieldModifiers) {
    const DiplomaticYieldModifier modifier{eSource, iTurnsActive, eYield, iYieldModifier, bStackWithOtherDiploYieldModifiers};
    m_aDiplomaticYieldModifiers.edit().push_back(modifier);
}

// Linux XP2 RVA 0x2aaf440
void Diplomacy::RemoveDiplomaticYieldModifier(
    GameCore::DiplomaticYieldSources source, int turnsActive, GameCore::YieldTypes yield,
    int yieldModifier, bool stackWithOtherModifiers) {
    eastl::vector<DiplomaticYieldModifier, eastl::allocator> tempList =
        m_aDiplomaticYieldModifiers.edit();
    m_aDiplomaticYieldModifiers.edit().clear();

    for (auto& modifier : tempList) {
        if (modifier.m_eSource != source || modifier.m_iTurnsActive != turnsActive ||
            modifier.m_eYieldType != yield || modifier.m_iYieldModifier != yieldModifier ||
            modifier.m_bStackWithOtherDiploYieldModifiers != stackWithOtherModifiers) {
            m_aDiplomaticYieldModifiers.edit().push_back(modifier);
        }
    }
}

// Linux XP2 RVA 0x2aaf2a0
int Diplomacy::GetCurrentDiplomaticYieldModifier(GameCore::YieldTypes yield) const {
    int maxModifier = 0;
    int stackedModifier = 0;
    for (const auto& modifier : m_aDiplomaticYieldModifiers.get()) {
        if (modifier.m_eYieldType != yield) continue;

        const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        int lastTurn = 0;
        switch (modifier.m_eSource) {
        case DiplomaticYieldSources::LIBERATION:
            lastTurn = m_iTurnLastCityLiberated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::WAR_DECLARATION_INITIATED:
            lastTurn = m_iTurnLastWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::WAR_DECLARATION_RECEIVED:
            lastTurn = m_iTurnLastWarReceived.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::SURPRISE_WAR_INITIATED:
            lastTurn = m_iTurnLastSurpriseWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::LIBERATION_WAR_INITIATED:
            lastTurn = m_iTurnLastLiberationWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::TERRITORIAL_EXPANSION_WAR_INITIATED:
            lastTurn = m_iTurnLastTerritorialWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::CITY_CAPTURED:
            lastTurn = m_iTurnLastCityCaptured.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::PROTECTORATE_WAR_INITIATED:
            lastTurn = m_iTurnLastProtectorateWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        default:
            continue;
        }

        if (lastTurn + modifier.m_iTurnsActive < currentTurn) continue;
        if (modifier.m_bStackWithOtherDiploYieldModifiers) {
            stackedModifier += modifier.m_iYieldModifier;
        } else if (modifier.m_iYieldModifier > maxModifier) {
            maxModifier = modifier.m_iYieldModifier;
        }
    }
    return stackedModifier + maxModifier;
}

// Linux XP2 RVA 0x2aa4c10
bool Diplomacy::IsAtWarWithHumans() const {
    for (const auto* player : Manager::GetInstance().GetAlive())
        if (player->GetID() != GetPlayer().GetID() && player->IsHuman() && IsAtWarWith(player->GetID())) return true;
    return false;
}

// Linux XP2 RVA 0x2aa4cb0
bool Diplomacy::IsAtWarWithAnyMajorCiv() const {
    for (const auto* player : Manager::GetInstance().GetAliveMajors())
        if (player->GetID() != GetPlayer().GetID() && IsAtWarWith(player->GetID())) return true;
    return false;
}

// Linux XP2 RVA 0x2aa4d40
int Diplomacy::NumMajorCivWars() const {
    int count = 0;
    for (const auto* player : Manager::GetInstance().GetAliveMajors())
        if (player->GetID() != GetPlayer().GetID() && IsAtWarWith(player->GetID())) ++count;
    return count;
}

// Linux XP2 RVA 0x2aacf30
int Diplomacy::GetNumMajorsMet() const {
    int count = 0;
    for (const auto* player : Manager::GetInstance().GetAliveMajors())
        if (player->GetID() != GetPlayer().GetID() && HasMet(player->GetID())) ++count;
    return count;
}

// Linux XP2 RVA 0x2aacfd0
int Diplomacy::GetNumMinorsMet() const {
    int count = 0;
    for (const auto* player : Manager::GetInstance().GetWasEverAliveMinors())
        if (player->GetID() != GetPlayer().GetID() && HasMet(player->GetID())) ++count;
    return count;
}

// Linux XP2 RVA 0x2aa8840
PlayerTypes Diplomacy::GetPlayerWithAllianceType(AllianceTypes eAlliance) const {
    const auto self = m_pPlayer->GetID();
    const auto& ids = Manager::GetInstance().GetAliveMajorIDs();
    const auto & begin = ids.begin();
    const auto end = ids.end();
    for (auto it = begin; it != end; ++it)
        if (*it != self && Game::DiplomaticRelations::Get().GetAllianceType(self, *it) == eAlliance) return *it;
    return PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2aab1c0
int Diplomacy::GetNumAlliances() const {
    const auto self = m_pPlayer->GetID();
    int count = 0;
    const auto& ids = Manager::GetInstance().GetAliveMajorIDs();
    const auto begin = ids.begin();
    const auto end = ids.end();
    for (auto it = begin; end != it; ++it)
        if (*it != self && int(Game::DiplomaticRelations::Get().GetAllianceType(self, *it)) != -1) ++count;
    return count;
}

// Linux XP2 RVA 0x2aab950
FixedPoint Diplomacy::GetEnvoyPointsBonusFromAlliances() const {
    const auto ally = GetPlayerWithAllianceType(Types::GetIndex(AllianceTypes(0x5ede01e0u)));
    if (ally == PlayerTypes::NO_PLAYER || !m_AllianceEnvoysMultiplier.get()) return FixedPoint(0);
    const FixedPoint multiplier(m_AllianceEnvoysMultiplier.get());
    return FixedPoint(Context::Globals::GetPlayer(ally).GetInfluence().CountTributaries()) * multiplier;
}

// Linux XP2 RVA 0x2aad3b0
int Diplomacy::GetNumGossipReports(PlayerTypes ePlayer, GossipTypes eGossipType) const {
    const auto row = m_GossipReportMap.get().find(ePlayer);
    if (row == m_GossipReportMap.get().end()) return 0;
    const auto entry = row->second.find(eGossipType);
    if (entry != row->second.end()) return int(entry->second);
    return 0;
}

// Linux XP2 RVA 0x2aa9f10
void Diplomacy::SetHasMet(PlayerTypes ePlayer) {
    if (GetPlayer().IsMajor() && Context::Globals::GetPlayer(ePlayer).IsMajor()) {
        const auto iter = m_GossipReportMap.get().find(ePlayer);
        if (iter == m_GossipReportMap.get().end()) {
            const eastl::vector_map<GossipTypes, unsigned> empty;
            m_GossipReportMap.edit()[ePlayer] = empty;
        }
    }
    RecheckVisibilityOn(ePlayer);
    Game::DiplomaticRelations::Edit().SetHasMet(GetPlayer().GetID(), ePlayer);
}

// Linux XP2 RVA 0x2aa2b80
void Diplomacy::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_playerMetHandle.Unsubscribe();
    m_playerDestroyedHandle.Unsubscribe();
    m_startTradeRouteHandle.Unsubscribe();
    m_endTradeRoutedHandle.Unsubscribe();
    m_techResearchedHandle.Unsubscribe();
    m_civicCulturevatedHandle.Unsubscribe();
    m_playerTurnStartedHandle.Unsubscribe();
    m_cityBuiltHandle.Unsubscribe();
    m_nukeUsedHandle.Unsubscribe();
    m_cityOccupiedHandle.Unsubscribe();
    m_lastCityOccupiedHandle.Unsubscribe();
    m_cityLiberatedHandle.Unsubscribe();
    m_cityCededHandle.Unsubscribe();
    m_cityRazedHandle.Unsubscribe();
    m_cityReturnedHandle.Unsubscribe();
    m_playerConnectedHandle.Unsubscribe();
    m_blackboard.edit().Uninitialize();
}

// Linux XP2 RVA 0x2aa2e80
void Diplomacy::DoWarWearinessDecay() {
    const auto& others = Manager::GetInstance().GetAliveMajors();
    const auto end = others.end();
    for (auto it = others.begin(); end != it; ++it) {
        if (!HasMet((*it)->GetID()) || GetWarWearinessFrom((*it)->GetID()) <= 0) continue;
        const bool war = IsAtWarWith((*it)->GetID());
        const auto id = (*it)->GetID();
        const auto* parameters = Context::Globals::GetParameters();
        if (war)
            ChangeWarWearinessFrom(id, static_cast<int>(0u - parameters->WAR_WEARINESS_DECAY_TURN_AT_WAR()), "At War Decay");
        else
            ChangeWarWearinessFrom(id, static_cast<int>(0u - parameters->WAR_WEARINESS_DECAY_TURN_AT_PEACE()), "At Peace Decay");
    }
}

// Linux XP2 RVA 0x2aaa920
void Diplomacy::SetCanEnforceBorders(bool value) {
    if (!(m_bCanEnforceBorders != value)) return;
    m_bCanEnforceBorders = value;
    for (auto* pkPlayer : Manager::GetInstance().EditAlive()) {
        const auto id = pkPlayer->GetID();
        if (id != GetPlayer().GetID() && pkPlayer->IsAlive()) {
            PlotCoord kExpelPlot;
            const bool bExpelledOne = pkPlayer->EditDiplomacy().ExpelFromTerritory(
                GetPlayer().GetID(), ExpelReason::BORDER_CLOSED, &kExpelPlot);
            if (bExpelledOne) {
                Localization::String szMessage, szSummary;
                szSummary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_BORDERS_NOW_ENFORCED_SUMMARY"));
                szSummary << GetPlayer().GetName();
                szMessage = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_BORDERS_NOW_ENFORCED_MESSAGE"));
                szMessage << GetPlayer().GetName();
                Reporting::Notification::Send(pkPlayer->GetID(), 0x84ad28f0u, kExpelPlot, szMessage, szSummary);
            }
        }
    }
    Reporting::Event::Send(0x52e2805cu, static_cast<int>(GetPlayer().GetID()), !value);
}

// Linux XP2 RVA 0x2aaa300
bool Diplomacy::ExpelFromTerritory(PlayerTypes territoryOwner, ExpelReason eReason,
                                   PlotCoord * pkExpelPlot) {
    if (eReason != ExpelReason::WAR_DECLARED &&
        eReason != ExpelReason::PEACE_DECLARED &&
        eReason != ExpelReason::POLICY_CHANGE &&
        (HasOpenBordersFrom(territoryOwner) || IsAtWarWith(territoryOwner)))
        return false;

    bool bExpelledOneUnit = false;
    std::function<bool(const Map::Plot::Instance *, const Unit::Instance *,
                       const Definition::Unit *)> pFunc =
        // Linux XP2 RVA 0x2ab17a0
        [territoryOwner, eReason](const Map::Plot::Instance * plot,
                                  const Unit::Instance * unit,
                                  const Definition::Unit * definition) {
            bool bCanEnterTerritory = false;
            if (plot->GetOwner() == territoryOwner) {
                bCanEnterTerritory = true;
                if (definition &&
                    (definition->IsSpy() || definition->IsMakeTradeRoute() ||
                     unit->GetMovementModifiers().IsEnterForeignLands() ||
                     eReason == ExpelReason::POLICY_CHANGE))
                    bCanEnterTerritory = false;
            }
            return bCanEnterTerritory;
        };

    for (auto & unit : EditPlayer().EditUnits()) {
        if (!unit.GetPlot()) continue;
        if (unit.GetPlot()->GetOwner() != territoryOwner) continue;

        PlotCoord alternateLocation;
        const auto result = Unit::Placement::IsValidLocation(
            unit.GetFormation(), unit.GetLocation(), 0x10, &alternateLocation,
            0x7fffffff, pFunc);
        if (result != 2) continue;

        Unit::Placement::Set(unit.EditFormation(), alternateLocation, 1, 0);
        if (pkExpelPlot) *pkExpelPlot = alternateLocation;
        Unit::Operations::Manager::Edit().Clear(&unit);
        bExpelledOneUnit = true;
        Unit::Operations::Manager::Edit().SetActivityType(
            &unit, UnitActivityTypes::ACTIVITY_AWAKE);
    }
    return bExpelledOneUnit;
}

// Linux XP2 RVA 0x2aaa5e0
bool Diplomacy::ExpelForeignUnitsFromTerritory(ExpelReason reason) {
    bool bExpelledOne = false;
    if (CanEnforceBorders()) {
        for (auto* pkPlayer : Manager::GetInstance().EditAlive()) {
            if (pkPlayer->GetID() == GetPlayer().GetID()) continue;
            if (!pkPlayer->IsAlive()) continue;
            if (pkPlayer->GetDiplomacy().HasOpenBordersFrom(GetPlayer().GetID())) continue;
            PlotCoord kExpelPlot;
            bExpelledOne = pkPlayer->EditDiplomacy().ExpelFromTerritory(
                GetPlayer().GetID(), reason, &kExpelPlot);
        }
    }
    return bExpelledOne;
}

// Linux XP2 RVA 0x2aaa710
bool Diplomacy::ExpelFromTile(ExpelReason eReason, const PlotCoord kFromPlot,
                              PlotCoord * pkFirstExpelPlot) {
    bool bExpelledOneUnit = false;
    const Map::Instance & kMap = Map::GetInstance();
    Map::ComponentIDFixedVector aPlotUnits = kMap.GetUnits().GetUnits(kFromPlot);
    const PlayerTypes ePlayer = GetPlayer().GetID();
    Units & kPlayerUnits = EditPlayer().EditUnits();

    for (ComponentID kUnitID : aPlotUnits) {
        if (kUnitID.GetPlayer() != ePlayer) continue;
        Unit::Instance * pkUnit = kPlayerUnits.Find(kUnitID.GetID());
        if (pkUnit) {
            PlotCoord alternateLocation;
            if (Unit::Placement::IsValidLocation(
                    pkUnit->GetFormation(), pkUnit->GetLocation(), 0x10, &alternateLocation,
                    0x7fffffff, std::function<bool(const Map::Plot::Instance *,
                                                   const Unit::Instance *,
                                                   const Definition::Unit *)>()) != 2)
                continue;

            Unit::Placement::Set(pkUnit->EditFormation(), alternateLocation, 1, 0);
            if (!bExpelledOneUnit && pkFirstExpelPlot)
                *pkFirstExpelPlot = alternateLocation;
            bExpelledOneUnit = true;
        }
    }
    return bExpelledOneUnit;
}

// Linux XP2 RVA 0x2aa7340
bool Diplomacy::GetBannedDiploActionsSpecificCivilizations(
    AI::DiplomaticActions action, CivilizationTypes civilization) const {
    if (action == AI::DiplomaticActions(-1)) return false;
    const auto* actionDefinition = Definitions::GetDiplomaticActionDefinitions().Find(
        static_cast<unsigned>(action));
    if (!actionDefinition) return false;
    const auto* civilizationDefinition = Definitions::GetCivilizationDefinitions().Find(
        static_cast<unsigned>(civilization));
    if (civilizationDefinition) {
        for (const auto& ban : m_aBannedDiploActionsSpecificCivilizations.get()) {
            if (static_cast<unsigned>(ban.m_eDiploAction) == actionDefinition->GetCollectionIndex() &&
                static_cast<unsigned>(ban.m_eCivilization) == civilizationDefinition->GetCollectionIndex())
                return true;
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2aa87c0
int Diplomacy::GetAllianceTurnsUntilEnd(PlayerTypes otherPlayer) const {
    const int allianceLimit = Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->DIPLOMACY_ALLIANCE_TIME_LIMIT(),
        GameSpeed_ScalingTypes::SCALING_HALF);
    const int declaredTurn = Game::DiplomaticRelations::Get().GetDeclaredAllianceTurn(
        GetPlayer().GetID(), otherPlayer);
    return allianceLimit - Context::Globals::GetGame()->GetCurrentGameTurn() + declaredTurn;
}

// Linux XP2 RVA 0x2aa88e0
bool Diplomacy::IsPromiseMade(PlayerTypes otherPlayer, PromiseTypes promiseType,
                              int* outTurnPromiseMade, bool* outIsPromiseBroken,
                              bool* outIsPromiseSkipped) const {
    auto promisesItr = m_PromisesMadeMap.get().find(otherPlayer);
    if (promisesItr != m_PromisesMadeMap.get().end()) {
        auto* promise = promisesItr->second.find(promiseType);
        if (promise && promise != promisesItr->second.end()) {
            if (outTurnPromiseMade) *outTurnPromiseMade = promise->second.m_TurnMade;
            if (outIsPromiseBroken) *outIsPromiseBroken = promise->second.m_bPromiseBroken;
            if (outIsPromiseSkipped) *outIsPromiseSkipped = promise->second.m_bPromiseSkipped;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2aa8aa0
bool Diplomacy::GetLastPromiseMade(PlayerTypes otherPlayer, PromiseTypes promiseType,
                                   int* outTurnPromiseMade,
                                   bool* outIsPromiseBroken) const {
    auto promisesItr = m_LastPromisesMadeMap.get().find(otherPlayer);
    if (promisesItr != m_LastPromisesMadeMap.get().end()) {
        auto* promise = promisesItr->second.find(promiseType);
        if (promise && promise != promisesItr->second.end()) {
            if (!promise->second.m_bPromiseSkipped) {
                if (outTurnPromiseMade) *outTurnPromiseMade = promise->second.m_TurnMade;
                if (outIsPromiseBroken) *outIsPromiseBroken = promise->second.m_bPromiseBroken;
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2aad7a0
DynamicBonusList Diplomacy::GetDynamicVisibility(DiplomaticVisibilitySources source) const {
    DynamicBonusList result;
    const auto& additions = m_aDynamicBonuses.get();
    for (auto addition = additions.begin(); addition != additions.end(); ++addition) {
        if (addition->m_eSource == source) result.push_back(*addition);
    }
    return result;
}

// Linux XP2 RVA 0x2aad560
bool Diplomacy::IsVisibilitySourceActive(PlayerTypes player,
                                         DiplomaticVisibilitySources source) const {
    const auto& kSources = Definitions::GetDiplomaticVisibilitySourceDefinitions();
    const auto* kSource = kSources.At(static_cast<unsigned>(source));
    if (kSource->GetPrereqTechReference()) {
        DynamicBonusList kList = GetDynamicVisibility(source);
        if (kList.size() != 0) return true;
    } else if (kSource->IsTrader()) {
        if (GameCore::Trade::Manager::Get().CountOutgoingRoutesTo(GetPlayer().GetID(), player) > 0)
            return true;
    } else if (kSource->IsDelegate()) {
        if (HasDelegationAt(player) || HasEmbassyAt(player)) return true;
    } else if (kSource->GetTraitReference()) {
        DynamicBonusList kList = GetDynamicVisibility(source);
        if (kList.size() != 0) return true;
    } else if (kSource->IsAlly()) {
        if (HasAllied(player)) return true;
    } else if (kSource->IsSpy()) {
        if (kSource->GetLevelRequired() == 0) {
            if (Context::Globals::GetPlayer(m_pPlayer->GetID()).GetEspionage().GetSpyingOnLevel(player) > 0)
                return true;
        } else {
            if (Context::Globals::GetPlayer(m_pPlayer->GetID()).GetEspionage().GetSpyingOnLevel(player) >=
                kSource->GetLevelRequired()) return true;
        }
    } else if (kSource->GetGreatPersonIndividualReference()) {
        DynamicBonusList kList = GetDynamicVisibility(source);
        if (kList.size() != 0) return true;
    }

    const auto& kSourcesXP1 = Definitions::GetDiplomaticVisibilitySource_XP1Definitions();
    const auto* kSourceXP1 = kSourcesXP1.Find(kSource->GetTypeHash());
    if (kSourceXP1 && kSourceXP1->GetTradePostTraitReference()) {
        DynamicBonusList kList = GetDynamicVisibility(source);
        if (kList.size() != 0) {
            if (GetPlayer().GetTrade().HasTradingPostInOpponentCity(player, false)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2aa63e0
void Diplomacy::RecheckVisibilityOn(PlayerTypes player) {
    if (Context::Globals::GetPlayer(player).GetLevel() !=
        CivilizationLevelTypes::CIVILIZATION_LEVEL_FULL_CIV) {
        return;
    }

    const auto& sources = Definitions::GetDiplomaticVisibilitySourceDefinitions();
    const auto& sourcesXP1 = Definitions::GetDiplomaticVisibilitySource_XP1Definitions();
    int visibility = 0;
    DiplomaticVisibilitySources visibilitySource =
        DiplomaticVisibilitySources::NO_DIPLO_VISIBILITY_SOURCE;

    for (auto* const& source : sources) {
        const auto visibilityType = static_cast<DiplomaticVisibilitySources>(
            source->GetCollectionIndex());

        if (IsVisibilitySourceActive(player, visibilityType)) {
            const auto* definitionXP1 = sourcesXP1.Find(source->GetTypeHash());
            if (source->GetPrereqTechReference() || source->GetTraitReference() ||
                source->GetGreatPersonIndividualReference() ||
                (definitionXP1 && definitionXP1->GetTradePostTraitReference())) {
                DynamicBonusList additions = GetDynamicVisibility(visibilityType);
                if (additions.size() != 0) {
                    visibility += additions[0].m_iAmount;
                    visibilitySource = visibilityType;
                }
            } else {
                ++visibility;
                visibilitySource = visibilityType;
            }
        }
    }

    SetVisibilityOn(player, static_cast<DiplomaticVisibilityTypes>(visibility));
    SetVisibilitySource(player, static_cast<int>(visibilitySource));
}

// Linux XP2 RVA 0x2aad820
void Diplomacy::RecheckVisibilityOnAll() {
    const auto& players = Context::Globals::GetPlayerManager().GetAliveIDs();
    for (const auto player : players) RecheckVisibilityOn(player);
}

// Linux XP2 RVA 0x2aad880
void Diplomacy::RecordVisibilityLevels() {
    for (auto* pkPlayer : Manager::GetInstance().GetAliveMajors()) {
        PlayerTypes ePlayer = pkPlayer->GetID();
        if (ePlayer == GetPlayer().GetID()) continue;
        ePlayer = pkPlayer->GetID();
        if (!HasMet(ePlayer)) continue;

        Game::Gossip::TurnVisibility kTurnVis;
        kTurnVis.SetViewingPlayer(GetPlayer().GetID());
        kTurnVis.SetViewedPlayer(pkPlayer->GetID());
        kTurnVis.SetTurn(Context::Globals::GetGame()->GetCurrentGameTurn());
        kTurnVis.SetVisibility(GetVisibilityOn(ePlayer));
        kTurnVis.SetSource(GetVisibilitySource(ePlayer));
        Game::Gossip::Manager::Edit().AddTurnVisibility(kTurnVis);
    }
}

// Linux XP2 RVA 0x2aaebc0
int Diplomacy::GetCityWarWeariness(const City::Instance* city) const {
    int total = 0;
    for (const auto& allocation : m_aWarWearinessAllocations.get()) {
        if (allocation.m_cityID == city->GetID()) total += allocation.m_iAmenitiesLost;
    }
    return total;
}

// Linux XP2 RVA 0x2aaa550
int Diplomacy::GetTurnsSinceOpenBordersEnded(PlayerTypes otherPlayer) const {
    int turnsSince = 0;
    if (m_iOpenBordersFromCount.get().at(static_cast<size_t>(otherPlayer)) == 0) {
        if (m_iOpenBordersEndedTurn.get().at(static_cast<size_t>(otherPlayer)) < 0) {
            turnsSince = -1;
        } else {
            turnsSince = Context::Globals::GetGame()->GetCurrentGameTurn() -
                         m_iOpenBordersEndedTurn.get().at(static_cast<size_t>(otherPlayer));
        }
    }
    return turnsSince;
}

// Linux XP2 RVA 0x2aab250
int Diplomacy::GetAllianceLevelWithPlayer(PlayerTypes otherPlayer) const {
    const int points = GetAlliancePointsWithPlayer(otherPlayer);
    const auto* parameters = Context::Globals::GetParameters();
    int level = points >= 0;
    const int levelTwo = Rules::Economic::Get().AdjustForGameSpeed(
        parameters->ALLIANCE_LEVEL_TWO_XP());
    level += points >= levelTwo;
    const int levelThree = Rules::Economic::Get().AdjustForGameSpeed(
        parameters->ALLIANCE_LEVEL_THREE_XP());
    if (points >= levelThree) ++level;
    return level;
}

// Linux XP2 RVA 0x2aab350
FixedPoint Diplomacy::GetScienceMultiplierFromAlliances() const {
    const AllianceTypes allianceIndex = Types::GetIndex(AllianceTypes::ALLIANCE_RESEARCH);
    const PlayerTypes otherplayer = GetPlayerWithAllianceType(allianceIndex);
    if (otherplayer != PlayerTypes(-1)) {
        int amountMultiplier = m_AllianceScienceMultiplier.get();
        if (amountMultiplier != 0) {
            const Instance* pkOtherPlayer = Manager::Get().GetValidPlayer(otherplayer);
            if (pkOtherPlayer) {
                const Techs& otherTech = pkOtherPlayer->GetTechs();
                const Techs& myTech = GetPlayer().GetTechs();
                if ((myTech.GetResearchingTech() != TechTypes(-1) &&
                     otherTech.HasTech(myTech.GetResearchingTech())) ||
                    otherTech.GetResearchingTech() == myTech.GetResearchingTech() ||
                    (otherTech.GetResearchingTech() != TechTypes(-1) &&
                     myTech.HasTech(otherTech.GetResearchingTech())))
                    return FixedPoint(amountMultiplier);
            }
        }
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2aabc10
int Diplomacy::ComputeResearchAgreementTurns(PlayerTypes player, TechTypes technology) const {
    const auto& techs = Definitions::GetTechnologyDefinitions();
    const int iPercent = Context::Globals::GetParameters()
                             ->DIPLOMACY_RESEARCH_AGREEMENT_BEAKER_PERCENTAGE();
    FixedPoint xMyScience = m_pPlayer->GetTechs().GetScienceYield();
    FixedPoint xTheirScience = Context::Globals::GetPlayer(player).GetTechs().GetScienceYield();
    int iBoostAmount = 0;
    for (const auto& boost : techs.At(static_cast<unsigned>(technology))->GetBoostCollectionReference()) {
        if (boost) iBoostAmount += Boost::Manager::GetBoostValue(boost);
    }

    FixedPoint xReturnValue(100);
    if (xMyScience + xTheirScience > FixedPoint(0)) {
        FixedPoint xDivisor = FixedPoint(iPercent) * (xMyScience + xTheirScience);
        xReturnValue = (FixedPoint(100) * FixedPoint(iBoostAmount)) / xDivisor;
    }
    return xReturnValue.AsInt();
}

// Linux XP2 RVA 0x2aab450
FixedPoint Diplomacy::GetTourismFromAlliances() const {
    const AllianceTypes allianceIndex = Types::GetIndex(AllianceTypes::ALLIANCE_CULTURAL);
    const PlayerTypes otherplayer = GetPlayerWithAllianceType(allianceIndex);
    if (otherplayer != PlayerTypes(-1)) {
        int amountMultiplier = m_AllianceTourismMultiplier.get();
        if (amountMultiplier != 0) {
            FixedPoint fpAmount(amountMultiplier);
            const FixedPoint amountMultiplierFraction = fpAmount / FixedPoint(100);
            const Instance* pkOtherPlayer = Manager::Get().GetValidPlayer(otherplayer);
            if (pkOtherPlayer) {
                const Cities& otherCities = pkOtherPlayer->GetCities();
                FixedPoint outputamount(0);
                for (const auto& city : otherCities) {
                    outputamount +=
                        FixedPoint(city.GetCulture().GetTourism()) * amountMultiplierFraction;
                }
                return outputamount;
            }
        }
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2aab5b0
FixedPoint Diplomacy::GetCultureFromAlliances() const {
    const AllianceTypes allianceIndex = Types::GetIndex(AllianceTypes::ALLIANCE_CULTURAL);
    const PlayerTypes otherplayer = GetPlayerWithAllianceType(allianceIndex);
    if (otherplayer != PlayerTypes(-1)) {
        int amountMultiplier = m_AllianceCultureMultiplier.get();
        if (amountMultiplier != 0) {
            FixedPoint fpAmount(amountMultiplier);
            const FixedPoint amountMultiplierFraction = fpAmount / FixedPoint(100);
            const Instance* pkOtherPlayer = Manager::Get().GetValidPlayer(otherplayer);
            if (pkOtherPlayer) {
                const Cities& otherCities = pkOtherPlayer->GetCities();
                FixedPoint outputamount(0);
                for (const auto& city : otherCities) {
                    outputamount += FixedPoint(city.GetCulture().GetCultureYield()) *
                                    amountMultiplierFraction;
                }
                return outputamount;
            }
        }
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2aab710
FixedPoint Diplomacy::GetFaithBonusFromAlliances() const {
    const AllianceTypes allianceIndex = Types::GetIndex(AllianceTypes::ALLIANCE_RELIGIOUS);
    const PlayerTypes otherplayer = GetPlayerWithAllianceType(allianceIndex);
    if (otherplayer != PlayerTypes(-1)) {
        int amountMultiplier = m_AllianceFaithPerCitizen.get();
        if (amountMultiplier != 0) {
            FixedPoint fpAmount(amountMultiplier);
            FixedPoint outputamount(0);
            Game::ReligionData* otherReligion =
                Context::Globals::GetPlayer(otherplayer).GetReligion().GetReligionCreated();
            if (otherReligion) {
                const Cities& myCities = GetPlayer().GetCities();
                for (const auto& playerCity : myCities) {
                    outputamount += FixedPoint(playerCity.GetReligion().GetNumFollowers(
                                         otherReligion->m_eReligion)) * fpAmount;
                }
            }
            return outputamount;
        }
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2aab860
FixedPoint Diplomacy::GetReligiousPressureIncreaseFromAlliances(
    const City::Religion& cityReligion) const {
    const AllianceTypes allianceIndex = Types::GetIndex(AllianceTypes::ALLIANCE_RELIGIOUS);
    const PlayerTypes otherplayer = GetPlayerWithAllianceType(allianceIndex);
    if (otherplayer != PlayerTypes(-1)) {
        int amountMultiplier = m_AllianceReligiousPressureMultiplier.get();
        if (amountMultiplier != 0) {
            FixedPoint fpAmount(amountMultiplier);
            const FixedPoint amountMultiplierFraction = fpAmount / FixedPoint(100);
            FixedPoint outputamount(0);
            if (Context::Globals::GetPlayer(otherplayer).GetReligion().GetReligionCreated()) {
                if (cityReligion.GetNumFollowers(
                        Context::Globals::GetPlayer(otherplayer).GetReligion().GetReligionTypeCreated()) == 0)
                    outputamount += amountMultiplierFraction;
            }
            return outputamount;
        }
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2aad330
void Diplomacy::SetVisibilityOn(PlayerTypes player, DiplomaticVisibilityTypes newVisibility) {
    if (newVisibility >= DiplomaticVisibilityTypes(5)) newVisibility = DiplomaticVisibilityTypes(4);
    if (m_diplomaticVisibility.get()[static_cast<size_t>(player)] == newVisibility) return;
    m_diplomaticVisibility.edit()[static_cast<size_t>(player)] = newVisibility;
    Reporting::Event::Send(0x3b09d4beu, static_cast<int>(GetPlayer().GetID()), static_cast<int>(player));
}

// Linux XP2 RVA 0x2aa61d0
void Diplomacy::SetHasDelegationAt(PlayerTypes player, bool value) {
    m_bHasDelegation.edit()[static_cast<size_t>(player)] = value;
    if (value) {
        Context::Globals::GetGame()->GetSignals().OnDelegationEstablished.Dispatch(
            &Manager::GetInstance().GetPlayer(GetPlayer().GetID()), &Manager::GetInstance().GetPlayer(player));
    } else {
        Context::Globals::GetGame()->GetSignals().OnDelegationEnded.Dispatch(
            &Manager::GetInstance().GetPlayer(GetPlayer().GetID()), &Manager::GetInstance().GetPlayer(player));
    }
}

// Linux XP2 RVA 0x2aa7440
bool Diplomacy::IsOccupyingOriginalFriendCity(PlayerTypes player) const {
    const auto* recipient = &Context::Globals::GetPlayer(player);
    const auto& others = Context::Globals::GetGame()->GetPlayerManager().GetAliveMajors();
    auto other = others.begin();
    const auto othersEnd = others.end();
    for (; other != othersEnd; ++other) {
        if (recipient->GetDiplomacy().HasDeclaredFriendship((*other)->GetID()) ||
            recipient->GetDiplomacy().HasAllied((*other)->GetID())) {
            if (IsOccupyingOriginalCity((*other)->GetID())) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2aa7510
bool Diplomacy::IsWarOnAlliedCityState(PlayerTypes player) const {
    const auto& recipient = Context::Globals::GetPlayer(player);
    const auto& minors = Context::Globals::GetGame()->GetPlayerManager().GetAliveMinors();
    auto minor = minors.begin();
    const auto minorsEnd = minors.end();
    for (; minor != minorsEnd; ++minor) {
        if ((*minor)->GetInfluence().GetSuzerain() == m_pPlayer->GetID() &&
            recipient.IsAtWarWith((*minor)->GetID())) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2aa75c0
int Diplomacy::GetEraLeadOver(PlayerTypes player) const {
    const auto* currentDefinition = Definitions::GetEraDefinitions().At(
        static_cast<unsigned>(GetPlayer().GetEras().GetEra()));
    const int currentChronology = currentDefinition->GetChronologyIndex();
    const auto* otherDefinition = Definitions::GetEraDefinitions().At(static_cast<unsigned>(
        Context::Globals::GetPlayer(player).GetEras().GetEra()));
    return currentChronology - otherDefinition->GetChronologyIndex();
}

// Linux XP2 RVA 0x2aa7640
bool Diplomacy::AreAdjacentEmpires(PlayerTypes ePlayer) const {
    const int adjacentRange =
        Context::Globals::GetParameters()->DIPLOMACY_ADJACENT_EMPIRE_RANGE();
    const int requiredCities =
        Context::Globals::GetParameters()->DIPLOMACY_ADJACENT_EMPIRE_CITIES_REQUIRED();
    const Instance& otherPlayer = Context::Globals::GetPlayer(ePlayer);
    const auto& cities = GetPlayer().GetCities();
    int adjacentCityCount = 0;

    auto city = cities.begin();
    const auto citiesEnd = cities.end();
    for (; city != citiesEnd; ++city) {
        const auto& currentCity = *city;
        const auto& otherCities = otherPlayer.GetCities();
        int nearbyCityCount = 0;
        auto otherCity = otherCities.begin();
        const auto otherCitiesEnd = otherCities.end();
        for (; otherCity != otherCitiesEnd; ++otherCity) {
            const auto& currentOtherCity = *otherCity;
            const int distance = Context::Globals::GetMap()->GetPlotDistance(
                currentCity.GetLocation(), currentOtherCity.GetLocation());
            if (distance <= adjacentRange) ++nearbyCityCount;
        }
        if (nearbyCityCount >= 1) ++adjacentCityCount;
    }
    return adjacentCityCount >= requiredCities;
}

// Linux XP2 RVA 0x2aa77e0
bool Diplomacy::HasGoldenAgeWithCommemorationType(CommemorationTypes commemoration) const {
    auto* const pkGame = Context::Globals::GetGame();
    if (pkGame != nullptr && Game::Eras::Get().HasGoldenAge(m_pPlayer->GetID())) {
        if (Game::Eras::Get().HasActiveCommemoration(m_pPlayer->GetID(), commemoration))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2aacc20
bool Diplomacy::HasConqueredMinor() const {
    const auto& cities = GetPlayer().GetCities();
    auto city = cities.begin();
    const auto citiesEnd = cities.end();
    for (; city != citiesEnd; ++city) {
        const auto& currentCity = *city;
        if (currentCity.GetOwner() == currentCity.GetOriginalOwner()) continue;
        if (Context::Globals::GetPlayer(currentCity.GetOriginalOwner()).IsMajor()) continue;
        if (Context::Globals::GetPlayer(currentCity.GetOriginalOwner()).IsBarbarian()) continue;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2aacd00
bool Diplomacy::HasActiveDOWOnMinor() const {
    const auto& players = Manager::GetInstance().GetAlive();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        const auto* other = *player;
        if (other->GetID() == GetPlayer().GetID()) continue;
        if (!IsAtWarWith(other->GetID())) continue;
        if (other->IsBarbarian()) continue;
        if (other->IsMajor()) continue;
        if (other->IsFreeCities()) continue;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2aaba30
PlayerTypes Diplomacy::IsFightingJointWarAgainst(PlayerTypes target) const {
    const auto& players = Manager::GetInstance().GetAlive();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        const auto* other = *player;
        if (other->GetID() == GetPlayer().GetID()) continue;
        if (other->GetID() == target) continue;
        if (!other->IsAlive()) continue;
        const PlayerTypes jointWarTarget =
            Game::DiplomaticRelations::Get().GetJointWarTarget(
                GetPlayer().GetID(), other->GetID());
        if (jointWarTarget == target) return other->GetID();
    }
    return PlayerTypes(-1);
}

// Linux XP2 RVA 0x2aabdc0
void Diplomacy::CheckForEarlyResearchAgreementTrigger(TechTypes technology) {
    const auto& players = Context::Globals::GetPlayerManager().EditAliveMajors();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        auto* other = *player;
        if (GetResearchAgreementTech(other->GetID()) != technology) continue;
        if (other->GetTechs().HasBoostBeenTriggered(technology)) continue;
        other->EditTechs().TriggerBoost(technology, BOOST_SOURCE_RESEARCH_AGREEMENT);
    }
}

// Linux XP2 RVA 0x2aae920
int Diplomacy::AdjustAnyWarmongerByFriendship(int warmongerPoints, PlayerTypes opponent) const {
    const int denouncedReduction =
        Context::Globals::GetParameters()->WARMONGER_REDUCTION_IF_DENOUNCED();
    const int warReduction =
        Context::Globals::GetParameters()->WARMONGER_REDUCTION_IF_AT_WAR();
    if (IsAtWarWith(opponent)) {
        warmongerPoints -= warmongerPoints * warReduction / 100;
    } else if (HasDenounced(opponent) || HasBeenDenouncedBy(opponent)) {
        warmongerPoints -= warmongerPoints * denouncedReduction / 100;
    }
    return warmongerPoints;
}

// Linux XP2 RVA 0x2aac690
int Diplomacy::ComputeDOWWarmongerPoints(PlayerTypes warRecipient, WarTypes warType) const {
    const Definition::DiplomaticActionCollection& kActions =
        Definitions::GetDiplomaticActionDefinitions();
    Definition::DiplomaticActionReference actionRef = nullptr;
    int iWarmongerPercent = 0;
    switch (warType) {
    case WarTypes::SURPRISE_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_SURPRISE_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::FORMAL_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_FORMAL_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::HOLY_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_HOLY_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::RECONQUEST_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_RECONQUEST_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::LIBERATION_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_LIBERATION_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::PROTECTORATE_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_PROTECTORATE_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::COLONIAL_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_COLONIAL_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::TERRITORIAL_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_TERRITORIAL_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::JOINT_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_JOINT_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::GOLDEN_AGE_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_GOLDEN_AGE_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::WAR_OF_RETRIBUTION:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    case WarTypes::IDEOLOGICAL_WAR:
        actionRef = kActions.Find(static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_IDEOLOGICAL_WAR));
        if (actionRef) iWarmongerPercent = actionRef->GetWarmongerPercent();
        break;
    default:
        break;
    }
    int iMaxWarmongerPercent = GetMaxWarmongerPercent();
    int iFinalPoints = iMaxWarmongerPercent;
    if (iWarmongerPercent <= iMaxWarmongerPercent) iFinalPoints = iWarmongerPercent
                          ;
    return iFinalPoints;
}

// Linux XP2 RVA 0x2aac370
bool Diplomacy::IsOccupyingOriginalCapital(PlayerTypes player) const {
    auto city = GetPlayer().GetCities().Begin();
    for (; city != GetPlayer().GetCities().End(); ++city) {
        if (city->IsOriginalCapital() && city->GetOriginalOwner() == player) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2aac450
bool Diplomacy::CanLiberateCityTo(PlayerTypes player) const {
    if (player == m_pPlayer->GetID() || IsAtWarWith(player)) return false;

    auto& recipient = Manager::GetInstance().GetPlayer(player);
    if (!recipient.IsMajor() && !recipient.IsMinor()) return false;
    if (Context::Globals::GetConfiguration()->IsPlayByCloud() && recipient.IsHuman() &&
        !recipient.IsAlive()) return false;
    return true;
}

// Linux XP2 RVA 0x2aac240
void Diplomacy::CheckIfOccupyingCities(PlayerTypes player) {
    if (player == PlayerTypes(-1)) return;

    Instance& kPlayer = Context::Globals::GetPlayer(player);
    if (kPlayer.IsFreeCities() || kPlayer.IsBarbarian()) return;
    bool bIsOccupier = false;
    for (auto city = GetPlayer().GetCities().Begin();
         city != GetPlayer().GetCities().End(); ++city) {
        if (city->IsOccupied(true) && city->GetOwnerBeforeOccupation() == player) {
            bIsOccupier = true;
            break;
        }
    }
    m_bOccupiesOriginalCity.edit()[static_cast<std::int64_t>(player)] = bIsOccupier;
}

// Linux XP2 RVA 0x2aaf220
void Diplomacy::AddEspionageIncursion(PlayerTypes otherPlayer) {
    if (GetPlayer().IsAtWarWith(otherPlayer)) return;

    const PromiseTypes promiseType = PromiseTypes::PROMISE_DONT_SPY_ON_ME;
    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    AddIncursionData(otherPlayer, promiseType, turn);

    const auto* other = &Manager::GetInstance().GetPlayer(otherPlayer);
    Context::Globals::GetGame()->GetSignals().OnSpyDetected.Dispatch(&GetPlayer(), other);
}

// Linux XP2 RVA 0x2aaf540
int Diplomacy::GetCurrentDiplomaticMovementModifier() const {
    int modifierTotal = 0;
    for (const auto& modifier : m_aDiplomaticMovementModifiers.get()) {
        const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        int lastTurn = 0;
        switch (modifier.m_eSource) {
        case DiplomaticYieldSources::LIBERATION:
            lastTurn = m_iTurnLastCityLiberated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::WAR_DECLARATION_INITIATED:
            lastTurn = m_iTurnLastWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::WAR_DECLARATION_RECEIVED:
            lastTurn = m_iTurnLastWarReceived.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::SURPRISE_WAR_INITIATED:
            lastTurn = m_iTurnLastSurpriseWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::LIBERATION_WAR_INITIATED:
            lastTurn = m_iTurnLastLiberationWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::TERRITORIAL_EXPANSION_WAR_INITIATED:
            lastTurn = m_iTurnLastTerritorialWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::PROTECTORATE_WAR_INITIATED:
            lastTurn = m_iTurnLastProtectorateWarInitiated.get();
            if (lastTurn >= 1) {
                break;
            default:
                continue;
            }
        }
        if (lastTurn + modifier.m_iTurnsActive >= currentTurn)
            modifierTotal += modifier.m_iExtraMoves;
    }
    return modifierTotal;
}

// Linux XP2 RVA 0x2aaf660
int Diplomacy::GetCurrentDiplomaticCombatModifier(bool religiousCombat) const {
    int modifierTotal = 0;
    for (const auto& modifier : m_aDiplomaticCombatModifiers.get()) {
        if (religiousCombat != modifier.m_bReligiousOnly) continue;
        const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        int lastTurn = 0;
        switch (modifier.m_eSource) {
        case DiplomaticYieldSources::LIBERATION:
            lastTurn = m_iTurnLastCityLiberated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::WAR_DECLARATION_INITIATED:
            lastTurn = m_iTurnLastWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::WAR_DECLARATION_RECEIVED:
            lastTurn = m_iTurnLastWarReceived.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::SURPRISE_WAR_INITIATED:
            lastTurn = m_iTurnLastSurpriseWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::LIBERATION_WAR_INITIATED:
            lastTurn = m_iTurnLastLiberationWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::TERRITORIAL_EXPANSION_WAR_INITIATED:
            lastTurn = m_iTurnLastTerritorialWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        case DiplomaticYieldSources::PROTECTORATE_WAR_INITIATED:
            lastTurn = m_iTurnLastProtectorateWarInitiated.get();
            if (lastTurn <= 0) continue;
            break;
        default:
            continue;
        }
        if (lastTurn + modifier.m_iTurnsActive >= currentTurn)
            modifierTotal += modifier.m_iCombatBonus;
    }
    return modifierTotal;
}

// Linux XP2 RVA 0x2aaf820
void Diplomacy::RemoveBannedDiploActionsSpecificCivilizations(
    AI::DiplomaticActions action, CivilizationTypes civilization) {
    auto bannedActions = m_aBannedDiploActionsSpecificCivilizations.get();
    m_aBannedDiploActionsSpecificCivilizations.edit().clear();
    const auto bannedActionsEnd = bannedActions.end();
    auto bannedAction = bannedActions.begin();
    for (; bannedAction != bannedActionsEnd; ++bannedAction) {
        if (bannedAction->m_eDiploAction != action ||
            bannedAction->m_eCivilization != civilization) {
            m_aBannedDiploActionsSpecificCivilizations.edit().push_back(*bannedAction);
        }
    }
}

// Linux XP2 RVA 0x2aaf8e0
int Diplomacy::CalcFavorPerTurnFromAlliances() const {
    int allianceLevelTotal = 0;
    const auto& players = Manager::GetInstance().GetAliveMajorIDs();
    auto player = players.begin();
    const auto playersEnd = players.end();
    for (; player != playersEnd; ++player) {
        const PlayerTypes playerID = *player;
        if (!HasAllied(playerID)) continue;
        allianceLevelTotal += GetAllianceLevelWithPlayer(playerID);
    }

    const int allianceMultiplier =
        Congress::Get(GetPlayer().GetID()).GetAllianceFavorMultiplier() + 100;
    unsigned favor = static_cast<unsigned>(
        Context::Globals::GetParameters()->WORLD_CONGRESS_ALLIANCE_FAVOR_PER_TURN());
    favor *= static_cast<unsigned>(allianceLevelTotal);
    favor *= static_cast<unsigned>(allianceMultiplier);
    return static_cast<int>(favor / 100u);
}

// Linux XP2 RVA 0x2aacdc0
void Diplomacy::SetHasDeclaredFriendship(PlayerTypes player, bool value) {
    Game::DiplomaticRelations::Edit().SetHasDeclaredFriendship(GetPlayer().GetID(), player, value);
    if (value) {
        const int selfPlayer = static_cast<int>(GetPlayer().GetID());
        Reporting::Event::Send(0x04d49a86u, selfPlayer, static_cast<int>(player), -1);
    }
}

// Linux XP2 RVA 0x2aaabf0
void Diplomacy::SetHasDenounced(PlayerTypes player, bool value) {
    (void)value;
    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    m_iDenounced.edit()[static_cast<size_t>(player)] = turn;
    Context::Globals::GetGame()->GetSignals().OnPlayerDenounced.Dispatch(
        m_pPlayer.edit(), &Manager::GetInstance().GetPlayer(player));

    auto& recipientDiplomacy = Context::Globals::EditPlayer(player).EditDiplomacy();
    recipientDiplomacy.ApplyGrievancesFromPlayer(
        GetPlayer().GetID(),
        Context::Globals::GetParameters()->GRIEVANCES_FOR_DENOUNCEMENT(),
        "LOC_DIPLO_GRIEVANCE_LOG_DENOUNCED", nullptr, false);
}

// Linux XP2 RVA 0x2aa6dd0
void Diplomacy::ResetOccupiedCities(PlayerTypes opponent) {
    auto& cities = EditPlayer().EditCities();
    auto city = cities.begin();
    const auto citiesEnd = cities.end();
    for (; city != citiesEnd; ++city) {
        auto& currentCity = *city;
        if (currentCity.IsOccupied(true) && currentCity.GetOwnerBeforeOccupation() == opponent)
            currentCity.SetOccupied(false);
    }
}

// Linux XP2 RVA 0x2aa6e90
void Diplomacy::ChangeWarWearinessFrom(PlayerTypes player, int delta, const char* reason) {
    if (static_cast<unsigned>(player) >= 64u) return;

    m_iWarWeariness.edit()[static_cast<std::int64_t>(player)] += delta;
    if (m_iWarWeariness.edit()[static_cast<std::int64_t>(player)] < 0)
        m_iWarWeariness.edit()[static_cast<std::int64_t>(player)] = 0;

    auto* log = Context::Globals::GetLogging()->GetLogFile(0xa0cff10cu);
    if (log && log->IsEnabled()) {
        log->Message("%i, %i, %i, %i, %s", static_cast<int>(GetPlayer().GetID()),
                     static_cast<int>(player), delta,
                     m_iWarWeariness.get()[static_cast<std::int64_t>(player)], reason);
    }
}

// Linux XP2 RVA 0x2aae730
void Diplomacy::BreakPromise(PlayerTypes otherPlayer, PromiseTypes promiseType) {
    auto promisesItr = m_PromisesMadeMap.edit().find(otherPlayer);
    if (promisesItr != m_PromisesMadeMap.edit().end()) {
        auto* promise = promisesItr->second.find(promiseType);
        if (promise && promise != promisesItr->second.end()) {
            int GrievanceFromInfraction = 0;
            int GrievancesFromBreaking = 0;
            const auto& pDefs = Definitions::GetDiplomaticAction_XP2Definitions();
            for (auto* const& singleDef : pDefs) {
                if (singleDef->GetPromiseTypeHash() != static_cast<unsigned>(promiseType))
                    continue;
                GrievanceFromInfraction = singleDef->GetGrievancesPerIncursion();
                GrievancesFromBreaking = singleDef->GetGrievancesForRefusal();
                break;
            }

            if (promise->second.m_bPromiseSkipped) {
                if (GrievanceFromInfraction != 0) {
                    ApplyGrievancesFromPlayer(
                        otherPlayer, GrievanceFromInfraction,
                        "LOC_DIPLO_GRIEVANCE_LOG_PROMISE_BEHAVIOR_CONTINUED", nullptr, false);
                    promise->second.m_bPromiseReportRepeatOffense = true;
                }
            } else {
                int GrievancesToApply = 0;
                if (!promise->second.m_bPromiseBroken) {
                    GrievancesToApply =
                        Context::Globals::GetParameters()
                            ->GRIEVANCE_MULTIPLIER_FOR_BROKEN_PROMISE() * GrievancesFromBreaking /
                        100;
                }
                GrievancesToApply +=
                    Context::Globals::GetParameters()->GRIEVANCE_MULTIPLIER_FOR_BROKEN_PROMISE() *
                    GrievanceFromInfraction / 100;
                if (GrievancesToApply != 0) {
                    ApplyGrievancesFromPlayer(otherPlayer, GrievancesToApply,
                                              "LOC_DIPLO_GRIEVANCE_LOG_PROMISE_BROKEN", nullptr,
                                              false);
                }
            }

            if (!promise->second.m_bPromiseBroken) {
                promise->second.m_TurnBroken = Context::Globals::GetGame()->GetCurrentGameTurn();
            }
            promise->second.m_bPromiseBroken = true;
        }
    }
}

// Linux XP2 RVA 0x2aaec60
void Diplomacy::AddPromiseData(PlayerTypes otherPlayer, PromiseTypes promiseType,
                               int turnPromiseMade, bool promiseSkipped) {
    auto promisesItr = m_PromisesMadeMap.edit().find(otherPlayer);
    if (promisesItr != m_PromisesMadeMap.edit().end()) {
        auto* promise = promisesItr->second.find(promiseType);
        if (promise && promise != promisesItr->second.end()) {
            promise->second.m_TurnMade = turnPromiseMade;
            promise->second.m_bPromiseSkipped = promiseSkipped;
        } else {
            promisesItr->second[promiseType].m_TurnMade = turnPromiseMade;
            promisesItr->second[promiseType].m_bPromiseSkipped = promiseSkipped;
            promisesItr->second[promiseType].m_bPromiseBrokenNotificationSent = false;
            promisesItr->second[promiseType].m_bPromiseReportRepeatOffense = false;
        }
    } else {
        PromiseTypeMadeList newPromises;
        newPromises[promiseType].m_TurnMade = turnPromiseMade;
        newPromises[promiseType].m_bPromiseSkipped = promiseSkipped;
        newPromises[promiseType].m_bPromiseBrokenNotificationSent = false;
        newPromises[promiseType].m_bPromiseReportRepeatOffense = false;
        m_PromisesMadeMap.edit()[otherPlayer] = newPromises;
    }

    const auto& pDefs = Definitions::GetDiplomaticAction_XP2Definitions();
    for (auto* const& singleDef : pDefs) {
        if (singleDef->GetPromiseTypeHash() != static_cast<unsigned>(promiseType)) continue;
        if (!promiseSkipped) {
            Congress::Edit(otherPlayer).ChangeDiplomaticFavor(
                singleDef->GetFavorCost(), FavorChangeReason::REQUEST);
        } else {
            Congress::Edit(GetPlayer().GetID()).ChangeDiplomaticFavor(
                singleDef->GetFavorCost(), FavorChangeReason::REFUND);
            if (singleDef->GetGrievancesForRefusal() != 0) {
                ApplyGrievancesFromPlayer(
                    otherPlayer, singleDef->GetGrievancesForRefusal(),
                    "LOC_DIPLO_GRIEVANCE_LOG_PROMISE_REFUSED", nullptr, false);
            }
        }
        break;
    }
    RecordLastPromiseData(otherPlayer, promiseType, turnPromiseMade);
}

// Linux XP2 RVA 0x2aaef30
void Diplomacy::RecordLastPromiseData(PlayerTypes otherPlayer, PromiseTypes promiseType,
                                      int turn) {
    auto promisesItr = m_LastPromisesMadeMap.edit().find(otherPlayer);
    if (promisesItr != m_LastPromisesMadeMap.edit().end()) {
        auto* promise = promisesItr->second.find(promiseType);
        if (promise && promise != promisesItr->second.end()) {
            promise->second.m_TurnMade = turn;
        } else {
            promisesItr->second[promiseType].m_TurnMade = turn;
        }
    } else {
        eastl::vector_map<PromiseTypes, PromiseData, eastl::less<PromiseTypes>,
                         eastl::allocator> newPromises;
        newPromises[promiseType].m_TurnMade = turn;
        m_LastPromisesMadeMap.edit()[otherPlayer] = newPromises;
    }
}

// Linux XP2 RVA 0x2aa2c70
void Diplomacy::DoTurn() {
    m_blackboard.edit().Update();
    DoWarWearinessDecay();
    ApplyWarWeariness();

    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const int expiredDenounceTurn = currentTurn - Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->DIPLOMACY_DENOUNCE_TIME_LIMIT(),
        GameSpeed_ScalingTypes::SCALING_HALF);
    if (expiredDenounceTurn > 0) {
        for (Instance* const& player : Manager::GetInstance().GetAliveMajors()) {
            int& turn = m_iDenounced.edit()[static_cast<size_t>(player->GetID())];
            if (turn < 0 || turn >= expiredDenounceTurn) continue;
            turn = -1;
            Context::Globals::GetGame()->GetSignals().OnDenounceEnded.Dispatch(
                m_pPlayer.edit(), player);
        }
    }

    if (m_heldMessages.get().size() > 0) {
        ::Types::Vector<MessageData, ::Types::LinearAlloc::Default<1, 0>> copiedList(
            m_heldMessages.get());
        m_heldMessages.edit().clear();
        for (const MessageData& message : copiedList) {
            if (message.m_isKudo) {
                SendKudoTo(message.m_recipient, message.m_messageHash,
                           message.m_isHiddenAgenda);
            } else {
                SendWarningTo(message.m_recipient, message.m_messageHash,
                              message.m_isHiddenAgenda);
            }
        }
    }

    UpdateAvailableCasusBelli();
}

// Linux XP2 RVA 0x2aa2b20
void Diplomacy::OnPlayerConnected(GameCore::PlayerTypes player) {
    if (player != m_pPlayer->GetID()) return;
    if (!m_pPlayer->IsHuman()) return;
    m_heldMessages.edit().clear();
}

// Linux XP2 RVA 0x2aa1df0
void Diplomacy::OnCityBuilt(const City::Instance* city, bool) {
    const IdList& regions = GetPlayer().GetGrandStrategicAI().GetPrimaryRegions();
    const AI::CivKnowledge& knowledge = GetPlayer().GetTargets().GetKnowledgeBase();
    (void)knowledge;
    const Map::Instance* map = Context::Globals::GetMap();

    const PlayerTypes owningPlayer = city->GetOwner();
    if (owningPlayer == GetPlayer().GetID()) return;
    if (city->IsOriginalCapital()) return;
    if (GetPlayer().IsAtWarWith(city->GetOwner())) return;
    if (HasAllied(city->GetOwner())) return;
    if (city->IsOccupied(true)) return;
    if (city->GetTurnCityFounded() != Context::Globals::GetGame()->GetCurrentGameTurn()) return;

    for (const unsigned int& region : regions) {
        if (region == static_cast<unsigned int>(-1)) continue;
        const Map::Plot::Instance* plot = city->GetPlot();
        if (!plot) continue;
        const Map::Region::Instance* cityRegion = plot->GetRegion();
        if (!cityRegion) continue;
        const unsigned int cityRegionID = cityRegion->GetID();
        if (cityRegionID != region) continue;

        for (const City::Instance& myCity : GetPlayer().GetCities()) {
            if (map->GetPlotDistance(city->GetLocation(), myCity.GetLocation()) >
                Context::Globals::GetParameters()->CITY_MIN_DISTANCE_FOR_INCURSION()) {
                continue;
            }
            const PlayerTypes otherPlayer = GetPlayer().GetID();
            const PlayerTypes owningCityPlayer = city->GetOwner();
            const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
            EditPlayer().EditDiplomacy().AddIncursionData(
                city->GetOwner(), PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME, currentTurn);
            EditPlayer().EditDiplomacy().UpdatePromise(
                city->GetOwner(), PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME);
            (void)otherPlayer;
            (void)owningCityPlayer;
            return;
        }
        return;
    }
}

// Linux XP2 RVA 0x2aa20c0
void Diplomacy::OnCityOccupied(PlayerTypes oldOwner, const City::Instance* city) {
    m_iTurnLastCityCaptured = Context::Globals::GetGame()->GetCurrentGameTurn();

    if (!HasMet(city->GetOwner())) return;
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;

    const PlayerTypes declarer = city->GetOwner();
    const int oldGrievances =
        Game::DiplomaticRelations::Get().GetGrievanceScore(declarer, oldOwner);
    int warmongerChange = Context::Globals::GetPlayer(declarer)
                              .GetDiplomacy()
                              .ComputeCityWarmongerPoints(city, oldOwner, WarTypes::NO_WAR,
                                                          false);

    if (GetPlayer().GetID() != oldOwner) {
        if (0 < oldGrievances) {
            warmongerChange = warmongerChange *
                              Context::Globals::GetParameters()
                                  ->SHARE_WAR_GRIEVANCES_DEFENSIVE_PERCENT() /
                              100;
        }

        if (HasAllied(oldOwner)) {
            warmongerChange = warmongerChange *
                              Context::Globals::GetParameters()->SHARE_WAR_GRIEVANCES_ALLY() /
                              100;
        } else if (HasDeclaredFriendship(oldOwner)) {
            warmongerChange =
                warmongerChange * Context::Globals::GetParameters()
                                      ->SHARE_WAR_GRIEVANCES_DECLARED_FRIENDS() /
                100;
        } else {
            warmongerChange = 0;
        }
    }

    City::Instance* pkCity = Context::Globals::GetPlayer(declarer).GetCities().Find(city->GetID());
    if (!pkCity) return;
    pkCity->SetLastWarmongerPenalty(GetPlayer().GetID(), warmongerChange);

    if (!GetPlayer().IsMajor() || warmongerChange == 0) return;
    ApplyGrievancesFromPlayer(declarer, warmongerChange,
                              "LOC_DIPLO_GRIEVANCE_LOG_CITY_OCCUPIED", pkCity->GetName(), false);
}

// Linux XP2 RVA 0x2aa22c0
void Diplomacy::OnLastCityOccupied(PlayerTypes oldOwner, const City::Instance* city) {
    if (GetPlayer().GetID() == city->GetOwner())
        m_iTurnLastCityCaptured = Context::Globals::GetGame()->GetCurrentGameTurn();
    if (GetPlayer().IsMajor()) {
        if (!HasMet(city->GetOwner())) return;

        if (!Context::Globals::GetPlayer(oldOwner).IsMajor() &&
            !Context::Globals::GetPlayer(oldOwner).IsFreeCities()) {
            const int grievances =
                Context::Globals::GetParameters()->GRIEVANCES_ALL_PLAYERS_CITY_STATE_CONQUEST();
            if (grievances != 0) {
                if (HasMet(oldOwner)) {
                    ApplyGrievancesFromPlayer(city->GetOwner(), grievances,
                                              "LOC_DIPLO_GRIEVANCE_LOG_CITY_STATE_CONQUERED",
                                              city->GetName(), false);
                }
            }
            return;
        }

        if (Context::Globals::GetPlayer(city->GetOwner())
                .GetDiplomacy()
                .IsFightingJointWarAgainst(oldOwner) == m_pPlayer->GetID()) {
            return;
        }

        const int baseWarmonger = Context::Globals::GetPlayer(city->GetOwner())
                                      .GetDiplomacy()
                                      .ComputeCityWarmongerPoints(city, oldOwner,
                                                                  WarTypes::SURPRISE_WAR, false);
        const int finalCityMultiplier =
            Context::Globals::GetParameters()->WARMONGER_FINAL_MAJOR_CITY_MULTIPLIER();
        const int warmongerChange =
            AdjustAnyWarmongerByFriendship(baseWarmonger * finalCityMultiplier / 100, oldOwner);
        if (warmongerChange != 0) {
            ApplyGrievancesFromPlayer(city->GetOwner(), warmongerChange,
                                      "LOC_DIPLO_GRIEVANCE_LOG_LAST_CITY_OCCUPIED", city->GetName(),
                                      false);
        }

        auto* ownerCity =
            Context::Globals::GetPlayer(city->GetOwner()).GetCities().Find(city->GetID());
        if (ownerCity) ownerCity->SetLastWarmongerPenalty(GetPlayer().GetID(), warmongerChange);
    }
}

// Linux XP2 RVA 0x2aa27f0
void Diplomacy::OnCityRazed(PlayerTypes oldOwner, City::Instance* city) {
    const PlayerTypes declarer = city->GetOwner();
    if (declarer == GetPlayer().GetID())
        m_iTurnLastCityCaptured = Context::Globals::GetGame()->GetCurrentGameTurn();
    if (!HasMet(city->GetOwner())) return;
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;

    if (!Context::Globals::GetPlayer(oldOwner).IsMajor() &&
        !Context::Globals::GetPlayer(oldOwner).IsFreeCities()) {
        const int grievances =
            Context::Globals::GetParameters()->GRIEVANCES_ALL_PLAYERS_CITY_STATE_CONQUEST();
        const int warmongerChange =
            grievances * Context::Globals::GetParameters()->WARMONGER_RAZE_PENALTY_PERCENT() / 100;
        if (warmongerChange != 0) {
            ApplyGrievancesFromPlayer(city->GetOwner(), warmongerChange,
                                      "LOC_DIPLO_GRIEVANCE_LOG_CITY_STATE_RAZED",
                                      city->GetName(), false);
        }
        return;
    }

    const PlayerTypes cityOwner = city->GetOwner();
    const int oldGrievances =
        Game::DiplomaticRelations::Get().GetGrievanceScore(cityOwner, oldOwner);
    int warmongerChange = Context::Globals::GetPlayer(cityOwner)
                              .GetDiplomacy()
                              .ComputeCityWarmongerPoints(city, oldOwner, WarTypes::NO_WAR, true);
    if (GetPlayer().GetID() != oldOwner && Context::Globals::GetPlayer(oldOwner).IsAlive()) {
        if (0 < oldGrievances) {
            warmongerChange = warmongerChange *
                              Context::Globals::GetParameters()
                                  ->SHARE_WAR_GRIEVANCES_DEFENSIVE_PERCENT() /
                              100;
        }
        if (HasAllied(oldOwner)) {
            warmongerChange = warmongerChange *
                              Context::Globals::GetParameters()->SHARE_WAR_GRIEVANCES_ALLY() / 100;
        } else if (HasDeclaredFriendship(oldOwner)) {
            warmongerChange = warmongerChange *
                              Context::Globals::GetParameters()
                                  ->SHARE_WAR_GRIEVANCES_DECLARED_FRIENDS() /
                              100;
        } else {
            warmongerChange = 0;
        }
    }

    if (GetPlayer().IsMajor() && warmongerChange != 0) {
        ApplyGrievancesFromPlayer(cityOwner, warmongerChange,
                                  "LOC_DIPLO_GRIEVANCE_LOG_CITY_RAZED", city->GetName(), false);
    }
}

// Linux XP2 RVA 0x2aa2500
void Diplomacy::OnCityLiberated(PlayerTypes liberator, const City::Instance* city) {
    if (liberator == m_pPlayer->GetID()) {
        m_iTurnLastCityLiberated = Context::Globals::GetGame()->GetCurrentGameTurn();

        if (city->GetOriginalOwner() != m_pPlayer->GetID()) {
            const Instance& owner = Manager::GetInstance().GetPlayer(city->GetOwner());
            const bool ownerIsMajor = owner.IsMajor();
            if (ownerIsMajor) {
                Congress::Edit(liberator).ChangeDiplomaticFavor(Context::Globals::GetParameters()->FAVOR_FOR_LIBERATE_PLAYER_CITY(),
                                               FavorChangeReason::DIPLO_VICTORY);
                if (owner.GetCities().GetCount() == 1 &&
                    !m_pPlayer->GetStats().GetHasRevivedPlayer(owner.GetID())) {
                    Congress::Edit(liberator).ChangeDiplomaticFavor(
                        Context::Globals::GetParameters()->FAVOR_FOR_REVIVE_PLAYER(),
                        FavorChangeReason::DIPLO_VICTORY);
                    m_pPlayer->EditStats().ChangePlayerRevived(owner.GetID(), true);
                }
            } else {
                Congress::Edit(liberator).ChangeDiplomaticFavor(Context::Globals::GetParameters()->FAVOR_FOR_LIBERATE_CITY_STATE(),
                                               FavorChangeReason::DIPLO_VICTORY);
            }
        }
    }

    const PlayerTypes owner = city->GetOwner();
    if (owner == m_pPlayer->GetID()) {
        const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        AddIncursionData(liberator, PromiseTypes::INCURSION_LIBERATED_CITY, currentTurn);
    }

    if (HasMet(liberator) && Context::Globals::GetPlayer(liberator).IsMajor()) {
        const int warmongerChange = Context::Globals::GetParameters()->WARMONGER_LIBERATE_POINTS();
        ForgiveGrievancesFromPlayer(liberator, warmongerChange,
                                    "LOC_DIPLO_GRIEVANCE_LOG_CITY_LIBERATED", city->GetName(), false);
    }
}

// Linux XP2 RVA 0x2aa1c40
void Diplomacy::CivicCulturevated(const Instance* player, CivicTypes civic) {
    if (GetPlayer().GetID() != player->GetID()) return;

    const auto& kActions = Definitions::GetDiplomaticActionDefinitions();
    const auto& kCivics = Definitions::GetCivicDefinitions();
    for (auto* const& kAction : kActions) {
        if (!kAction->GetInitiatorObsoleteCivic()) continue;
        if (Utilities::MakeHash(kAction->GetInitiatorObsoleteCivic()) !=
            kCivics.At(static_cast<unsigned>(civic))->GetTypeHash()) {
            continue;
        }
        if (!kAction->IsNoCurrentDelegation()) continue;

        for (auto* pkPlayer : Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() == GetPlayer().GetID()) continue;
            SetHasDelegationAt(pkPlayer->GetID(), false);
            RecheckVisibilityOn(pkPlayer->GetID());
        }
    }
}

// Linux XP2 RVA 0x2aa1a50
void Diplomacy::OnPlayerDestroyed(GameCore::Player::Instance* player) {
    if (player == m_pPlayer.get()) return;

    Game::DiplomaticRelations::Edit().SetAtWar(
        GetPlayer().GetID(), player->GetID(), WarTypes::NO_WAR);
    ClearPromiseData(player->GetID());
    ClearLastPromiseData(player->GetID());
    ClearIncursionData(player->GetID());
}

// Linux XP2 RVA 0x2aa39f0
void Diplomacy::SendKudoTo(GameCore::PlayerTypes player, uint kudoHash, bool hiddenAgenda) {
    if (IsAtWarWith(player)) return;

    GameCore::Diplomacy::AI::AiStateInformation stateInfo;
    stateInfo.iStatementReasonHash =
        GameCore::Diplomacy::AI::AiReasonTypes::Type::MODIFIER_KUDO;
    stateInfo.iModifierHash = kudoHash;
    const GameCore::PlayerTypes fromPlayer = m_pPlayer->GetID();
    auto* statement = GameCore::Diplomacy::Statement::Warning::Create(
        hiddenAgenda
            ? GameCore::Diplomacy::Statement::Types::Type::DIPLOMATIC_HIDDEN_AGENDA_KUDO
            : GameCore::Diplomacy::Statement::Types::Type::DIPLOMATIC_KUDO,
        fromPlayer, player, &stateInfo);
    if (GameCore::Diplomacy::Manager::RequestSession(statement)) {
        const GameCore::Player::Instance* myPlayer = &GetPlayer();
        const GameCore::Player::Instance* theirPlayer = &Context::Globals::GetPlayer(player);
        Context::Globals::GetGame()->GetSignals().OnKudoSent.Dispatch(
            myPlayer, theirPlayer, kudoHash);
    } else {
        GameCore::Player::MessageData& heldMessage = m_heldMessages.edit().emplace_back();
        heldMessage.m_isKudo = true;
        heldMessage.m_recipient = player;
        heldMessage.m_messageHash = kudoHash;
        heldMessage.m_isHiddenAgenda = hiddenAgenda;
    }
}

// Linux XP2 RVA 0x2aa3ae0
void Diplomacy::SendWarningTo(GameCore::PlayerTypes player, uint warningHash,
                              bool hiddenAgenda) {
    if (HasAllied(player) || IsAtWarWith(player)) return;

    GameCore::Diplomacy::AI::AiStateInformation stateInfo;
    stateInfo.iStatementReasonHash =
        GameCore::Diplomacy::AI::AiReasonTypes::Type::MODIFIER_WARNING;
    stateInfo.iModifierHash = warningHash;
    if (!HasFavorFor(warningHash)) return;

    const GameCore::PlayerTypes fromPlayer = m_pPlayer->GetID();
    auto* statement = GameCore::Diplomacy::Statement::Warning::Create(
        hiddenAgenda
            ? GameCore::Diplomacy::Statement::Types::Type::DIPLOMATIC_HIDDEN_AGENDA_WARNING
            : GameCore::Diplomacy::Statement::Types::Type::DIPLOMATIC_WARNING,
        fromPlayer, player, &stateInfo);
    if (GameCore::Diplomacy::Manager::RequestSession(statement)) {
        const GameCore::Player::Instance* myPlayer = &GetPlayer();
        const GameCore::Player::Instance* theirPlayer = &Context::Globals::GetPlayer(player);
        Context::Globals::GetGame()->GetSignals().OnWarningSent.Dispatch(
            myPlayer, theirPlayer, warningHash);
    } else {
        GameCore::Player::MessageData& heldMessage = m_heldMessages.edit().emplace_back();
        heldMessage.m_isKudo = false;
        heldMessage.m_recipient = player;
        heldMessage.m_messageHash = warningHash;
        heldMessage.m_isHiddenAgenda = hiddenAgenda;
    }
}

// Linux XP2 RVA 0x2aa1980
void Diplomacy::OnPlayersMet(GameCore::Player::Instance* player1,
                             GameCore::Player::Instance* player2) {
    const GameCore::Player::Instance* thisPlayer = m_pPlayer.get();
    if (player1 != thisPlayer || !player2) return;

    m_iEraPlayerMet.edit()[static_cast<std::int64_t>(player2->GetID())] =
        static_cast<int>(m_pPlayer->GetEras().GetEra());
    player2->EditDiplomacy().m_iEraPlayerMet.edit()[static_cast<std::int64_t>(m_pPlayer->GetID())] =
        static_cast<int>(player2->GetEras().GetEra());
}

// Linux XP2 RVA 0x2aabe60
void Diplomacy::SetHasCityConvertedBy(GameCore::PlayerTypes player, bool value,
                                      const GameCore::City::Instance& city) {
    m_bConvertedCity.edit()[static_cast<std::int64_t>(player)] = value;

    auto& convertedSignal = Context::Globals::GetGame()->GetSignals().OnCityConverted;
    GameCore::Player::Instance* otherPlayer = &Context::Globals::GetPlayer(player);
    GameCore::Player::Instance* thisPlayer = m_pPlayer.edit();
    convertedSignal.Dispatch(otherPlayer, thisPlayer, city);

    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    if (value) {
        AddIncursionData(player, PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES, currentTurn);
        UpdatePromise(player, PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES);
    }
}

// Linux XP2 RVA 0x2aa1b90
void Diplomacy::TechResearched(const GameCore::Player::Instance* player, GameCore::TechTypes) {
    if (player->GetID() != GetPlayer().GetID()) return;

    for (GameCore::Player::Instance* otherPlayer : Manager::GetInstance().GetAliveMajors()) {
        if (otherPlayer->GetID() == GetPlayer().GetID()) continue;
        RecheckVisibilityOn(otherPlayer->GetID());
    }
}

// Linux XP2 RVA 0x2aa2730
void Diplomacy::OnCityCeded(GameCore::PlayerTypes,
                            const GameCore::City::Instance* city) {
    if (!HasMet(city->GetOwner())) return;
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;

    const int warmongerChange = city->GetLastWarmongerPenalty(GetPlayer().GetID());
    const bool playerIsMajor = GetPlayer().IsMajor();
    if (warmongerChange == 0 || !playerIsMajor) return;

    ApplyGrievancesFromPlayer(city->GetOwner(), warmongerChange,
                              "LOC_DIPLO_GRIEVANCE_LOG_CITY_CEDED", city->GetName(), false);
}

// Linux XP2 RVA 0x2aa2a70
void Diplomacy::OnCityReturned(GameCore::PlayerTypes conqueror,
                               const GameCore::City::Instance* city) {
    if (!HasMet(conqueror)) return;
    if (!Context::Globals::GetPlayer(conqueror).IsMajor()) return;

    const int warmongerChange = city->GetLastWarmongerPenalty(GetPlayer().GetID());
    const int refundPercent = Context::Globals::GetParameters()->
        WARMONGER_STOP_OCCUPYING_REFUND_PERCENT();
    const int grievanceRefund = (warmongerChange * refundPercent) / -100;
    ForgiveGrievancesFromPlayer(conqueror, grievanceRefund,
                                "LOC_DIPLO_GRIEVANCE_LOG_CITY_RETURNED", city->GetName(), false);
}

// Linux XP2 RVA 0x2aadb50
void Diplomacy::ProcessPromises() {
    for (auto promisesItr = m_PromisesMadeMap.edit().begin();
         promisesItr != m_PromisesMadeMap.edit().end(); promisesItr++) {
        eastl::vector<PromiseTypes, eastl::allocator> promisesToCleanup;
        eastl::vector_map<PromiseTypes, PromiseData, eastl::less<PromiseTypes>,
                          eastl::allocator>& PromiseList = promisesItr->second;
        for (auto* promiseItr = PromiseList.begin(); promiseItr != PromiseList.end();
             ++promiseItr) {
            PromiseData& promise = promiseItr->second;
            if (promise.m_bPromiseBroken && !promise.m_bPromiseSkipped &&
                !promise.m_bPromiseBrokenNotificationSent) {
                promise.m_bPromiseBrokenNotificationSent = true;
                OnPromiseBroken(promisesItr->first, promiseItr->first);
            } else if (promise.m_bPromiseBroken && promise.m_bPromiseReportRepeatOffense) {
                OnPromiseBehaviorRepeated(promisesItr->first, promiseItr->first);
                promise.m_bPromiseReportRepeatOffense = false;
            } else if (!promise.m_bPromiseBroken && !promise.m_bPromiseSkipped &&
                       Context::Globals::GetGame()->GetCurrentGameTurn() - promise.m_TurnMade >=
                           GameCore::Player::GetPromiseCompletionTurns(promiseItr->first)) {
                OnPromiseKept(promisesItr->first, promiseItr->first);
            }

            if (Context::Globals::GetGame()->GetCurrentGameTurn() - promise.m_TurnMade >=
                GameCore::Player::GetPromiseCompletionTurns(promiseItr->first)) {
                promisesToCleanup.push_back(promiseItr->first);
            }
        }
        for (PromiseTypes promiseType : promisesToCleanup) {
            ClearPromiseData(promisesItr->first, promiseType);
        }
    }
}

// Linux XP2 RVA 0x2aac130
void Diplomacy::UpdatePromise(GameCore::PlayerTypes otherPlayer, GameCore::PromiseTypes promiseType) {
    int turnPromiseMade = -1;
    if (!IsPromiseMade(otherPlayer, promiseType, &turnPromiseMade, nullptr, nullptr)) return;

    const int turnsSinceMade = Context::Globals::GetGame()->GetCurrentGameTurn() - turnPromiseMade;
    if (turnsSinceMade > GetPromiseComplianceAllowanceTurns(promiseType)) {
        BreakPromise(otherPlayer, promiseType);
    }
}

// Linux XP2 RVA 0x2aad450
void Diplomacy::IncrementGossipReports(PlayerTypes player, GossipTypes gossipType) {
    auto playerReports = m_GossipReportMap.edit().find(player);
    if (playerReports == m_GossipReportMap.get().end()) {
        if (GetPlayer().GetID() == player) return;
        const auto* otherPlayer = Manager::GetInstance().GetValidPlayer(player);
        if (otherPlayer) otherPlayer->IsMajor();
        return;
    }

    auto* report = playerReports->second.find(gossipType);
    if (report != playerReports->second.end()) {
        ++report->second;
    } else {
        playerReports->second.insert(eastl::pair<GossipTypes, unsigned int>(
            static_cast<const GossipTypes&>(gossipType),
            static_cast<const unsigned int&>(1u)));
    }
}

// Linux XP2 RVA 0x2aa6270
void Diplomacy::SetHasEmbassyAt(PlayerTypes player, bool value) {
    m_bHasEmbassy.edit()[static_cast<size_t>(player)] = value;
    if (value) {
        auto& visibility = Context::Globals::EditPlayerVisibility();
        const auto* capital = Context::Globals::GetPlayer(player).GetCities().GetCapitalCity();
        if (capital) {
            const PlotCoord location = capital->GetLocation();
            const int plotIndex = Context::Globals::GetMap()->GetPlotIndex(location);
            visibility.ChangeRadiusVisibilityCount(m_pPlayer->GetID(), plotIndex, 1, 0);
        }
        Context::Globals::GetGame()->GetSignals().OnEmbassyEstablished.Dispatch(
            &Manager::GetInstance().GetPlayer(GetPlayer().GetID()),
            &Manager::GetInstance().GetPlayer(player));
    } else {
        Context::Globals::GetGame()->GetSignals().OnEmbassyEnded.Dispatch(
            &Manager::GetInstance().GetPlayer(GetPlayer().GetID()),
            &Manager::GetInstance().GetPlayer(player));
    }
}

// Linux XP2 RVA 0x2aa89a0
int Diplomacy::GetIncursionsSince(PlayerTypes otherPlayer, PromiseTypes promiseType,
                                  int turnNum, IncursionsList* outIncursions) const {
    int count = 0;
    const auto player = m_IncursionsMadeMap.get().find(otherPlayer);
    if (player != m_IncursionsMadeMap.get().end()) {
        const auto promise = player->second.find(promiseType);
        if (promise != player->second.end()) {
            for (const auto& incursion : promise->second) {
                const IncursionData item = incursion;
                const int turnMade = item.m_TurnMade;
                if (turnMade > turnNum) {
                    ++count;
                    if (outIncursions) outIncursions->push_back(item);
                }
            }
        }
    }
    return count;
}

// Linux XP2 RVA 0x2aabf20
void Diplomacy::AddIncursionData(PlayerTypes otherPlayer, PromiseTypes promiseType,
                                 int turnMade) {
    auto incursionsItr = m_IncursionsMadeMap.edit().find(otherPlayer);
    if (incursionsItr != m_IncursionsMadeMap.edit().end()) {
        auto* incursionListItr = incursionsItr->second.find(promiseType);
        if (incursionListItr && incursionListItr != incursionsItr->second.end()) {
            IncursionsList& incursionList = incursionListItr->second;
            IncursionData newIncursionData;
            newIncursionData.m_TurnMade = turnMade;
            incursionList.push_back(newIncursionData);
        } else {
            IncursionsList newIncursions;
            IncursionData newIncursion;
            newIncursion.m_TurnMade = turnMade;
            newIncursions.push_back(newIncursion);
            incursionsItr->second[promiseType] = newIncursions;
        }
    } else {
        IncursionMadeList newIncursionsMade;
        IncursionsList newIncursions;
        IncursionData newIncursion;
        newIncursion.m_TurnMade = turnMade;
        newIncursions.push_back(newIncursion);
        newIncursionsMade[promiseType] = newIncursions;
        m_IncursionsMadeMap.edit()[otherPlayer] = newIncursionsMade;
    }
}

// Linux XP2 RVA 0x2aadd90
void Diplomacy::UpdateIncursionData() {
    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    for (auto incursionPlayerItr = m_IncursionsMadeMap.edit().begin();
         incursionPlayerItr != m_IncursionsMadeMap.edit().end(); ++incursionPlayerItr) {
        auto& incursionSet = incursionPlayerItr->second;
        for (auto incursionListItr = incursionSet.begin();
             incursionListItr != incursionSet.end(); ++incursionListItr) {
            auto& incursionList = incursionListItr->second;
            for (int i = incursionList.size() - 1; i >= 0; --i) {
                const int rememberedTurns = GetNumberOfTurnsIncurionIsRemembered(
                    incursionListItr->first);
                if (rememberedTurns >= 0 &&
                    currentTurn - incursionList.at(i).m_TurnMade > rememberedTurns) {
                    incursionList.erase(&incursionList.at(i));
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2aad9d0
void Diplomacy::ClearPromiseData(PlayerTypes otherPlayer) {
    auto promise = m_PromisesMadeMap.edit().find(otherPlayer);
    if (promise != m_PromisesMadeMap.edit().end()) promise->second.clear();
}

// Linux XP2 RVA 0x2aada50
void Diplomacy::ClearLastPromiseData(PlayerTypes otherPlayer) {
    auto promise = m_LastPromisesMadeMap.edit().find(otherPlayer);
    if (promise != m_LastPromisesMadeMap.edit().end()) promise->second.clear();
}

// Linux XP2 RVA 0x2aadad0
void Diplomacy::ClearIncursionData(PlayerTypes otherPlayer) {
    auto incursion = m_IncursionsMadeMap.edit().find(otherPlayer);
    if (incursion != m_IncursionsMadeMap.edit().end()) incursion->second.clear();
}

// Linux XP2 RVA 0x2aaf080
void Diplomacy::ClearPromiseData(PlayerTypes otherPlayer, PromiseTypes promiseType) {
    auto promisesItr = m_PromisesMadeMap.edit().find(otherPlayer);
    if (promisesItr != m_PromisesMadeMap.edit().end()) {
        auto* promise = promisesItr->second.find(promiseType);
        if (promise && promise != promisesItr->second.end())
            promisesItr->second.erase(promiseType);
    }
}

// Linux XP2 RVA 0x2aaf140
void Diplomacy::ClearIncursionData(PlayerTypes otherPlayer, PromiseTypes promiseType) {
    auto incursionItr = m_IncursionsMadeMap.edit().find(otherPlayer);
    if (incursionItr != m_IncursionsMadeMap.edit().end()) {
        auto* incursion = incursionItr->second.find(promiseType);
        if (incursion && incursion != incursionItr->second.end())
            incursionItr->second.erase(promiseType);
    }
}

// Linux XP2 RVA 0x2aaeab0
bool Diplomacy::HasFavorFor(uint warningHash) const {
    const auto statementType = GameCore::Diplomacy::Statement::Types::Type(warningHash);
    if (GameCore::Diplomacy::Statement::Warning::GetPromiseType(statementType) != PromiseTypes(-1)) {
        const PromiseTypes promiseType =
            GameCore::Diplomacy::Statement::Warning::GetPromiseType(statementType);
        const auto& actionDefs = Definitions::GetDiplomaticAction_XP2Definitions();
        int favorNeeded = 0;
        for (auto* const& singleActionDef : actionDefs) {
            if (singleActionDef->GetPromiseTypeHash() == static_cast<uint>(promiseType))
                favorNeeded += singleActionDef->GetFavorCost();
        }
        if (Congress::Get(m_pPlayer.get()).GetDiplomaticFavor() < favorNeeded) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2aafd10
void Diplomacy::OnPromiseBroken(PlayerTypes eOtherPlayer, PromiseTypes ePromiseType) {
    Instance& otherPlayer = Context::Globals::GetPlayer(eOtherPlayer);
    const Instance& owningPlayer = GetPlayer();
    DiplomacyBlackboard& blackboard = Context::Globals::EditPlayer(owningPlayer.GetID())
                                          .EditDiplomacy()
                                          .GetBlackboard();
    bool bPledge = false;

    Localization::String szPromiseType;
    switch (ePromiseType) {
    case PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_ON_BORDER");
        bPledge = true;
        break;
    case PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_SETTLING");
        break;
    case PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_ARTIFACTS");
        break;
    case PromiseTypes::PROMISE_DONT_SPY_ON_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_SPYING");
        break;
    case PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_RELIGIOUS");
        break;
    default:
        break;
    }

    if (bPledge) {
        blackboard.ChangeBrokenPledgesOn(eOtherPlayer, 1);
        Localization::String szToMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_TO_BROKEN_MESSAGE");
        Localization::String szToSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_TO_BROKEN_SUMMARY");
        szToSummary << owningPlayer.GetCivilizationDescription();
        szToSummary << szPromiseType;
        Reporting::Notification::Send(otherPlayer.GetID(), 0xea548becu,
            ComponentID(otherPlayer.GetID(), 0, ComponentID::PLAYER), szToMessage, szToSummary);

        Localization::String szFromMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_FROM_BROKEN_MESSAGE");
        Localization::String szFromSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_FROM_BROKEN_SUMMARY");
        szFromSummary << otherPlayer.GetCivilizationDescription();
        szFromSummary << szPromiseType;
        Reporting::Notification::Send(owningPlayer.GetID(), 0x1c2e5926u,
            ComponentID(owningPlayer.GetID(), 0, ComponentID::PLAYER), szFromMessage, szFromSummary);
    } else {
        blackboard.ChangeBrokenPromisesOn(eOtherPlayer, 1);
        Localization::String szToMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_TO_BROKEN_MESSAGE");
        Localization::String szToSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_TO_BROKEN_SUMMARY");
        szToSummary << owningPlayer.GetCivilizationDescription();
        szToSummary << szPromiseType;
        Reporting::Notification::Send(otherPlayer.GetID(), 0x333ddd8fu,
            ComponentID(otherPlayer.GetID(), 0, ComponentID::PLAYER), szToMessage, szToSummary);

        Localization::String szFromMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_FROM_BROKEN_MESSAGE");
        Localization::String szFromSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_FROM_BROKEN_SUMMARY");
        szFromSummary << otherPlayer.GetCivilizationDescription();
        szFromSummary << szPromiseType;
        Reporting::Notification::Send(owningPlayer.GetID(), 0xd0f64ceau,
            ComponentID(owningPlayer.GetID(), 0, ComponentID::PLAYER), szFromMessage, szFromSummary);

        Context::Globals::GetGame()->GetSignals().OnPromiseBroken.Dispatch(
            &GetPlayer(), &Context::Globals::GetPlayer(eOtherPlayer), ePromiseType);
        GameCore::Game::DiplomaticRelations::Edit().LogPromiseBroken(
            &GetPlayer(), &otherPlayer, ePromiseType, true);
    }
}

// Linux XP2 RVA 0x2ab03b0
void Diplomacy::OnPromiseBehaviorRepeated(PlayerTypes eOtherPlayer,
                                          PromiseTypes ePromiseType) {
    Instance& otherPlayer = Context::Globals::GetPlayer(eOtherPlayer);
    const Instance& owningPlayer = GetPlayer();
    const DiplomacyBlackboard& blackboard =
        Context::Globals::GetPlayer(owningPlayer.GetID()).GetDiplomacy().GetBlackboard();
    (void)blackboard;
    Localization::String szPromiseType;
    switch (ePromiseType) {
    case PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_SETTLING");
        break;
    case PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_ARTIFACTS");
        break;
    case PromiseTypes::PROMISE_DONT_SPY_ON_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_SPYING");
        break;
    case PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_RELIGIOUS");
        break;
    default:
        break;
    }

    Localization::String szToMessage =
        Localization::Lookup("LOC_NOTIFICATION_DIPLO_NO_PROMISE_TO_BUT_REPEATED_MESSAGE");
    Localization::String szToSummary =
        Localization::Lookup("LOC_NOTIFICATION_DIPLO_NO_PROMISE_TO_BUT_REPEATED_SUMMARY");
    szToSummary << owningPlayer.GetCivilizationDescription();
    szToSummary << szPromiseType;
    Reporting::Notification::Send(otherPlayer.GetID(), 0x333ddd8fu,
        ComponentID(otherPlayer.GetID(), 0, ComponentID::PLAYER), szToMessage, szToSummary);

    Localization::String szFromMessage =
        Localization::Lookup("LOC_NOTIFICATION_DIPLO_NO_PROMISE_FROM_BUT_REPEATED_MESSAGE");
    Localization::String szFromSummary =
        Localization::Lookup("LOC_NOTIFICATION_DIPLO_NO_PROMISE_FROM_BUT_REPEATED_SUMMARY");
    szFromSummary << otherPlayer.GetCivilizationDescription();
    szFromSummary << szPromiseType;
    Reporting::Notification::Send(owningPlayer.GetID(), 0xd0f64ceau,
        ComponentID(owningPlayer.GetID(), 0, ComponentID::PLAYER), szFromMessage, szFromSummary);

    Context::Globals::GetGame()->GetSignals().OnPromiseBroken.Dispatch(
        &GetPlayer(), &Context::Globals::GetPlayer(eOtherPlayer), ePromiseType);
    GameCore::Game::DiplomaticRelations::Edit().LogPromiseBroken(
        &GetPlayer(), &otherPlayer, ePromiseType, false);
}

// Linux XP2 RVA 0x2ab0800
void Diplomacy::OnPromiseKept(PlayerTypes eOtherPlayer, PromiseTypes ePromiseType) {
    Instance& otherPlayer = Context::Globals::GetPlayer(eOtherPlayer);
    Instance& owningPlayer = EditPlayer();
    DiplomacyBlackboard& blackboard = owningPlayer.EditDiplomacy().EditBlackboard();
    bool bPledge = false;

    Localization::String szPromiseType;
    switch (ePromiseType) {
    case PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_ON_BORDER");
        bPledge = true;
        break;
    case PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_SETTLING");
        break;
    case PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_ARTIFACTS");
        break;
    case PromiseTypes::PROMISE_DONT_SPY_ON_ME:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_SPYING");
        break;
    case PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES:
        szPromiseType = Localization::Lookup("LOC_NOTIFICATION_PROMISE_TYPE_RELIGIOUS");
        break;
    default:
        break;
    }

    if (bPledge) {
        Localization::String szToMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_TO_KEPT_MESSAGE");
        Localization::String szToSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_TO_KEPT_SUMMARY");
        szToSummary << owningPlayer.GetCivilizationDescription();
        szToSummary << szPromiseType;
        Reporting::Notification::Send(otherPlayer.GetID(), 0x56f0fe85u,
            ComponentID(otherPlayer.GetID(), 0, ComponentID::PLAYER), szToMessage, szToSummary);

        Localization::String szFromMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_FROM_KEPT_MESSAGE");
        Localization::String szFromSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PLEDGE_FROM_KEPT_SUMMARY");
        szFromSummary << otherPlayer.GetCivilizationDescription();
        szFromSummary << szPromiseType;
        Reporting::Notification::Send(owningPlayer.GetID(), 0xaeef8a78u,
            ComponentID(owningPlayer.GetID(), 0, ComponentID::PLAYER), szFromMessage, szFromSummary);
        blackboard.ChangeKeptPledgesOn(otherPlayer.GetID(), 1);
    } else {
        Localization::String szToMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_TO_KEPT_MESSAGE");
        Localization::String szToSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_TO_KEPT_SUMMARY");
        szToSummary << owningPlayer.GetCivilizationDescription();
        szToSummary << szPromiseType;
        Reporting::Notification::Send(otherPlayer.GetID(), 0x8a2e01b6u,
            ComponentID(otherPlayer.GetID(), 0, ComponentID::PLAYER), szToMessage, szToSummary);

        Localization::String szFromMessage =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_FROM_KEPT_MESSAGE");
        Localization::String szFromSummary =
            Localization::Lookup("LOC_NOTIFICATION_DIPLO_PROMISE_FROM_KEPT_SUMMARY");
        szFromSummary << otherPlayer.GetCivilizationDescription();
        szFromSummary << szPromiseType;
        Reporting::Notification::Send(owningPlayer.GetID(), 0x7786dc1bu,
            ComponentID(owningPlayer.GetID(), 0, ComponentID::PLAYER), szFromMessage, szFromSummary);
        blackboard.ChangeKeptPromisesOn(otherPlayer.GetID(), 1);
        Context::Globals::GetGame()->GetSignals().OnPromiseKept.Dispatch(
            &GetPlayer(), &otherPlayer, ePromiseType);
        GameCore::Game::DiplomaticRelations::Edit().LogPromiseKept(
            &GetPlayer(), &otherPlayer, ePromiseType);
    }
}

// Linux XP2 RVA 0x2aadee0
void Diplomacy::OnWarDeclared(const Instance* declarer, const Instance* receiver,
                              WarTypes eWarType, bool) {
    if (declarer->GetID() == m_pPlayer->GetID() && declarer->IsMajor() &&
        receiver->IsMajor()) {
        m_iTurnLastWarInitiated = Context::Globals::GetGame()->GetCurrentGameTurn();
        ++m_iNumWarsDeclared;
        switch (eWarType) {
        case WarTypes::SURPRISE_WAR:
            ++m_iNumSurpriseWarsDeclared;
            m_iTurnLastSurpriseWarInitiated =
                Context::Globals::GetGame()->GetCurrentGameTurn();
            break;
        case WarTypes::PROTECTORATE_WAR:
            m_iTurnLastProtectorateWarInitiated =
                Context::Globals::GetGame()->GetCurrentGameTurn();
            break;
        case WarTypes::TERRITORIAL_WAR:
            m_iTurnLastTerritorialWarInitiated =
                Context::Globals::GetGame()->GetCurrentGameTurn();
            break;
        case WarTypes::LIBERATION_WAR:
            m_iTurnLastLiberationWarInitiated =
                Context::Globals::GetGame()->GetCurrentGameTurn();
            break;
        default:
            break;
        }
    }
    if (receiver->GetID() == m_pPlayer->GetID() && declarer->IsMajor() &&
        receiver->IsMajor()) {
        m_iTurnLastWarReceived = Context::Globals::GetGame()->GetCurrentGameTurn();
    }

    if (declarer->GetID() == m_pPlayer->GetID() || eWarType == WarTypes::DEFENSIVE_PACT ||
        eWarType == WarTypes::EMERGENCY_WAR) {
        return;
    }

    if (declarer->IsMajor() && HasDefensivePact(receiver->GetID()) &&
        !IsAtWarWith(declarer->GetID())) {
        DeclareWarOn(declarer->GetID(), WarTypes::DEFENSIVE_PACT, false, false, false);
    }

    if (eWarType == WarTypes::PROTECTORATE_WAR) {
        if (HasMet(declarer->GetID()) && !IsAtWarWith(declarer->GetID())) {
            EditPlayer().EditStats().ChangeMetCityStateWarCounts(declarer->GetID(), 1);
        }
    } else {
        if (HasMet(declarer->GetID()) && !IsAtWarWith(declarer->GetID())) {
            if (receiver->GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) {
                EditPlayer().EditStats().ChangeMetCityStateWarCounts(declarer->GetID(), -1);
            }
        }
    }

    if (HasMet(declarer->GetID()) && declarer->IsMajor()) {
        const int grievanceScore =
            Game::DiplomaticRelations::Get().GetGrievanceScore(declarer->GetID(), receiver->GetID());
        int warmongerPoints =
            declarer->GetDiplomacy().ComputeDOWWarmongerPoints(receiver->GetID(), eWarType);
        if (GetPlayer().GetID() != receiver->GetID()) {
            if (receiver->IsMajor()) {
                if (grievanceScore < 0) {
                    warmongerPoints = warmongerPoints *
                        Context::Globals::GetParameters()->SHARE_WAR_GRIEVANCES_DEFENSIVE_PERCENT() /
                        100;
                }
                if (HasAllied(receiver->GetID())) {
                    warmongerPoints = warmongerPoints *
                        Context::Globals::GetParameters()->SHARE_WAR_GRIEVANCES_ALLY() / 100;
                } else if (HasDeclaredFriendship(receiver->GetID())) {
                    warmongerPoints = warmongerPoints *
                        Context::Globals::GetParameters()
                            ->SHARE_WAR_GRIEVANCES_DECLARED_FRIENDS() /
                        100;
                } else {
                    warmongerPoints = 0;
                }
            } else if (receiver->IsMinor()) {
                if (receiver->GetInfluence().GetSuzerain() == GetPlayer().GetID()) {
                    warmongerPoints =
                        Context::Globals::GetParameters()->GRIEVANCES_SUZERAIN_CITY_STATE_DOW();
                } else if (receiver->GetInfluence().GetTokensReceived(GetPlayer().GetID()) > 0) {
                    warmongerPoints =
                        Context::Globals::GetParameters()->GRIEVANCES_HAVE_ENVOYS_CITY_STATE_DOW();
                } else {
                    warmongerPoints = 0;
                }
            }
        }

        if (receiver->IsMajor() && warmongerPoints != 0) {
            const char* descriptionKey = "LOC_DIPLO_GRIEVANCE_LOG_WAR_DECLARED";
            const char* descriptionArgument = nullptr;
            if (GetPlayer().GetID() != receiver->GetID() && HasAllied(receiver->GetID())) {
                descriptionKey = "LOC_DIPLO_GRIEVANCE_LOG_WAR_DECLARED_ALLY";
                descriptionArgument = Context::Globals::GetConfiguration()
                    ->GetPlayerConfiguration(static_cast<unsigned int>(receiver->GetID()))
                    .GetCivilizationShortDescription();
            } else if (GetPlayer().GetID() != receiver->GetID() &&
                       HasDeclaredFriendship(receiver->GetID())) {
                descriptionKey = "LOC_DIPLO_GRIEVANCE_LOG_WAR_DECLARED_FRIEND";
                descriptionArgument = Context::Globals::GetConfiguration()
                    ->GetPlayerConfiguration(static_cast<unsigned int>(receiver->GetID()))
                    .GetCivilizationShortDescription();
            }
            ApplyGrievancesFromPlayer(declarer->GetID(), warmongerPoints, descriptionKey,
                                      descriptionArgument, false);
        } else if (receiver->IsMinor() && warmongerPoints != 0) {
            const char* descriptionArgument = Context::Globals::GetConfiguration()
                ->GetPlayerConfiguration(static_cast<unsigned int>(receiver->GetID()))
                .GetCivilizationShortDescription();
            ApplyGrievancesFromPlayer(declarer->GetID(), warmongerPoints,
                                      "LOC_DIPLO_GRIEVANCE_LOG_CITY_STATE_WAR_DECLARED",
                                      descriptionArgument, false);
        }

        if (GetPlayer().GetID() != receiver->GetID() && warmongerPoints != 0) {
            Localization::String szMessage =
                Localization::Lookup("LOC_DIPLOACTION_INTEL_GRIEVANCES");
            Localization::String szSummary =
                Localization::Lookup("LOC_NOTIFICATION_GRIEVANCES_AGAINST_YOU_SUMMARY");
            szSummary << declarer->GetCivilizationDescription();
            szSummary << receiver->GetCivilizationDescription();
            szSummary << warmongerPoints;
            Reporting::Value value(0xf06a2af2u, static_cast<int32>(declarer->GetID()));
            Reporting::Notification::Send(GetPlayer().GetID(), 0x83c34d2au,
                                           szMessage, szSummary, value);
        }
    }

    if (GetPlayer().GetID() == receiver->GetID()) {
        bool promiseBroken = false;
        if (IsPromiseMade(declarer->GetID(), PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME,
                          nullptr, &promiseBroken, nullptr) && !promiseBroken) {
            BreakPromise(declarer->GetID(), PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME);
        }
    }
}

// Linux XP2 RVA 0x2aa8b60
static unsigned int ConvertAIDiplomaticActionID(GameCore::AI::DiplomaticActions action) {
    using Action = GameCore::Diplomacy::Deal::Item::ActionTypes;
    switch (static_cast<Action>(Types::GetHash(action))) {
    case Action::RESIDENT_EMBASSY:
        return 0xe7bac8f1u;
    case Action::DECLARE_FRIENDSHIP:
        return 0xc0b4a8bfu;
    case Action::DIPLOMATIC_DELEGATION:
        return 0xc08d3473u;
    case Action::ALLIANCE:
        return 0xcae88246u;
    case Action::MAKE_PEACE:
    case Action::DECLARE_WAR_MINOR_CIV:
    case Action::DECLARE_SURPRISE_WAR:
    case Action::DECLARE_FORMAL_WAR:
    case Action::DECLARE_HOLY_WAR:
    case Action::DECLARE_LIBERATION_WAR:
    case Action::DECLARE_RECONQUEST_WAR:
    case Action::DECLARE_PROTECTORATE_WAR:
    case Action::DECLARE_COLONIAL_WAR:
    case Action::DECLARE_TERRITORIAL_WAR:
    case Action::DECLARE_GOLDEN_AGE_WAR:
    case Action::DECLARE_WAR_OF_RETRIBUTION:
    case Action::DECLARE_IDEOLOGICAL_WAR:
        return 0x44001a67u;
    case Action::DENOUNCE:
        return 0x95fde458u;
    case Action::DEFENSIVE_PACT:
    case Action::JOINT_WAR:
    case Action::RESEARCH_AGREEMENT:
    case Action::DEMAND_TRIBUTE:
    case Action::REQUEST_ASSISTANCE:
    case Action::GIFT_UNIT:
    case Action::MILITARY_REQUEST:
    case Action::PROPOSE_TRADE:
    case Action::THIRD_PARTY_WAR:
        return 0x84e9dc8au;
    case Action::OPEN_BORDERS:
        return 0xb4f9542du;
    case Action::GRANT_INFLUENCE_TOKEN:
        return 0xffffffffu;
    default:
        return 0xffffffffu;
    }
}

// Linux XP2 RVA 0x2aa3bf0
void Diplomacy::UpdateAvailableCasusBelli() {
    bool bValid = false;
    Localization::String szMessage;
    szMessage = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_MESSAGE");
    Localization::String szSummary;
    for (auto* const& curPlayer : Manager::GetInstance().GetAliveMajors()) {
        const auto & kGameConfig = Context::Globals::GetContext()->GetConfiguration();
        const LeaderTypes eLeader =
            kGameConfig.GetPlayerConfiguration(static_cast<unsigned>(curPlayer->GetID()))
                .GetLeaderTypeID();
        const auto & kLeaders = Definitions::GetLeaderDefinitions();
        const auto * leader = kLeaders.Find(static_cast<unsigned>(eLeader));
        if (!HasMet(curPlayer->GetID())) continue;

        bValid = IsDiplomaticActionValid(
            AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR, curPlayer->GetID(), false, false, false,
            nullptr, true);
        if (bValid && !IsAtWarWith(curPlayer->GetID()) &&
            !m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bColonialWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_COLONIAL");
            szSummary << leader->GetName();
            Reporting::Notification::Send(m_pPlayer->GetID(), 0xa31e220bu,
                                          PlotCoord(), szMessage, szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bColonialWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR, curPlayer->GetID(),
                                         false, false, false, nullptr, true);
        if (bValid && !IsAtWarWith(curPlayer->GetID()) &&
            !m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bHolyWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_HOLY");
            szSummary << leader->GetName();
            Reporting::Notification::Send(m_pPlayer->GetID(), 0xa31e220bu,
                                          PlotCoord(), szMessage, szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bHolyWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR,
                                         curPlayer->GetID(), false, false, false, nullptr, true);
        if (bValid && !IsAtWarWith(curPlayer->GetID()) &&
            !m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bLiberationWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_LIBERATION");
            szSummary << leader->GetName();
            Reporting::Notification::Send(m_pPlayer->GetID(), 0xa31e220bu,
                                          PlotCoord(), szMessage, szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bLiberationWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR,
                                         curPlayer->GetID(), false, false, false, nullptr, true);
        if (bValid && !IsAtWarWith(curPlayer->GetID()) &&
            !m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bProtectorateWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_PROTECTORATE");
            szSummary << leader->GetName();
            Reporting::Notification::Send(m_pPlayer->GetID(), 0xa31e220bu,
                                          PlotCoord(), szMessage, szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bProtectorateWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR,
                                         curPlayer->GetID(), false, false, false, nullptr, true);
        if (bValid &&
            !m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bReconquestWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_RECONQUEST");
            szSummary << leader->GetName();
            Reporting::Notification::Send(m_pPlayer->GetID(), 0xa31e220bu,
                                          PlotCoord(), szMessage, szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bReconquestWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR,
                                         curPlayer->GetID(), false, false, false, nullptr, true);
        if (bValid && !IsAtWarWith(curPlayer->GetID()) &&
            !m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bTerritorialWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_TERRITORIAL_EXPANSION");
            szSummary << leader->GetName();
            Reporting::Notification::Send(m_pPlayer->GetID(), 0xa31e220bu,
                                          PlotCoord(), szMessage, szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bTerritorialWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR,
                                         curPlayer->GetID(), false, false, false, nullptr, true);
        if (bValid && !IsAtWarWith(curPlayer->GetID()) &&
            !m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bGoldenAgeWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_GOLDEN_AGE");
            szSummary << leader->GetName();
            Reporting::Notification::Send(m_pPlayer->GetID(), 0xa31e220bu,
                                          PlotCoord(), szMessage, szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bGoldenAgeWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION,
                                         curPlayer->GetID(), false, false, false, nullptr, true);
        if (bValid && !IsAtWarWith(curPlayer->GetID()) &&
            !m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bRetributionWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_RETRIBUTION");
            szSummary << leader->GetName();
            Reporting::Notification::Send(m_pPlayer->GetID(), 0xa31e220bu,
                                          PlotCoord(), szMessage, szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bRetributionWar = bValid;

        bValid = IsDiplomaticActionValid(AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR,
                                         curPlayer->GetID(), false, false, false, nullptr, true);
        if (bValid && !IsAtWarWith(curPlayer->GetID()) &&
            !m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bIdeologicalWar) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_CASUS_BELLI_GAINED_SUMMARY");
            szSummary << Localization::Lookup("LOC_NOTIFICATION_WAR_TYPE_IDEOLOGICAL");
            szSummary << leader->GetName();
            Reporting::Notification::Send(m_pPlayer->GetID(), 0xa31e220bu,
                                          PlotCoord(), szMessage, szSummary);
        }
        m_aCasusBelliAvailable.edit()[static_cast<std::int64_t>(curPlayer->GetID())].m_bIdeologicalWar = bValid;
    }
}

// Linux XP2 RVA 0x2aa5010
bool Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes eRecipient, GameCore::WarTypes warType,
                                bool assumeDenouncement, bool assumeCause,
                                int denounceTurnsNeeded, Data::TypedVariantMap * pkResults) const {
    if (warType != WarTypes::SUZERAIN_WAR && IsAtWarWith(eRecipient)) return false;
    if (warType == WarTypes::SUZERAIN_WAR &&
        Manager::GetInstance().GetPlayer(eRecipient).IsFreeCities()) return false;

    if (Rules::Players::Get().AreOnSameTeam(m_pPlayer->GetID(), eRecipient)) return false;

    const char* szWarName = "";
    const char* szCasusBelliDescription = "";
    AI::DiplomaticActions action = AI::DiplomaticActions::NO_DIPLOMATIC_ACTION;
    switch (warType) {
    case WarTypes::SURPRISE_WAR:
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_SURPRISE_WAR;
        break;
    case WarTypes::FORMAL_WAR:
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_FORMAL_WAR;
        break;
    case WarTypes::JOINT_WAR:
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_FORMAL_WAR;
        break;
    case WarTypes::HOLY_WAR:
        szCasusBelliDescription = "LOC_CASUS_BELLI_HOLY_WAR_DESCRIPTION";
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_HOLY_WAR;
        break;
    case WarTypes::RECONQUEST_WAR:
        szCasusBelliDescription = "LOC_CASUS_BELLI_RECONQUEST_WAR_DESCRIPTION";
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_RECONQUEST_WAR;
        break;
    case WarTypes::LIBERATION_WAR:
        szCasusBelliDescription = "LOC_CASUS_BELLI_LIBERATION_WAR_DESCRIPTION";
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_LIBERATION_WAR;
        break;
    case WarTypes::PROTECTORATE_WAR:
        szCasusBelliDescription = "LOC_CASUS_BELLI_PROTECTORATE_WAR_DESCRIPTION";
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_PROTECTORATE_WAR;
        break;
    case WarTypes::COLONIAL_WAR:
        szCasusBelliDescription = "LOC_CASUS_BELLI_COLONIAL_WAR_DESCRIPTION";
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_COLONIAL_WAR;
        break;
    case WarTypes::TERRITORIAL_WAR:
        szCasusBelliDescription = "LOC_CASUS_BELLI_TERRITORIAL_WAR_DESCRIPTION";
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_TERRITORIAL_WAR;
        break;
    case WarTypes::GOLDEN_AGE_WAR:
        szCasusBelliDescription = "LOC_CASUS_BELLI_GOLDEN_AGE_WAR_DESCRIPTION";
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
        break;
    case WarTypes::WAR_OF_RETRIBUTION:
        szCasusBelliDescription = "LOC_CASUS_BELLI_WAR_OF_RETRIBUTION_DESCRIPTION";
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
        break;
    case WarTypes::IDEOLOGICAL_WAR:
        szCasusBelliDescription = "LOC_CASUS_BELLI_IDEOLOGICAL_WAR_DESCRIPTION";
        action = AI::DiplomaticActions::DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
        break;
    default:
        break;
    }

    if (action != AI::DiplomaticActions::NO_DIPLOMATIC_ACTION) {
        const auto* actionRef =
            Definitions::GetDiplomaticActionDefinitions().Find(static_cast<unsigned>(action));
        if (actionRef) {
            if (denounceTurnsNeeded < 0)
                denounceTurnsNeeded = actionRef->GetDenouncementTurnsRequired();
            szWarName = actionRef->GetName();
        }
    }

    if (Context::Globals::GetParameters()->DIPLOMACY_EARLIEST_MAJOR_DOW_TURN() >
            Context::Globals::GetGame()->GetCurrentGameTurn() &&
        Manager::GetInstance().GetPlayer(eRecipient).IsMajor()) {
        if (pkResults) {
            Localization::String szString =
                Localization::Lookup("LOC_DIPLOMACY_ACTION_FAILURE_REASON_WAR_TOO_EARLY");
            szString << szWarName;
            szString << Context::Globals::GetParameters()->DIPLOMACY_EARLIEST_MAJOR_DOW_TURN();
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
        }
        return false;
    }

    if (AreTeamsFriendly(eRecipient)) {
        if (pkResults) {
            Localization::String szString =
                Localization::Lookup("LOC_DIPLOMACY_ACTION_FAILURE_REASON_FRIENDLY_TEAM_MEMBERS");
            szString << szWarName;
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
        }
        return false;
    }

    int denouncementCutoff = Context::Globals::GetGame()->GetCurrentGameTurn() -
        Rules::Economic::Get().AdjustForGameSpeed(
            Context::Globals::GetParameters()->DIPLOMACY_DENOUNCE_WAR_DELAY(),
            GameSpeed_ScalingTypes::SCALING_HALF);
    if (denounceTurnsNeeded >= 0) {
        denouncementCutoff = Context::Globals::GetGame()->GetCurrentGameTurn() - denounceTurnsNeeded;
    }
    if (!assumeDenouncement && WarTypeNeedsDenouncement(warType) &&
        !HasBeenDenouncedBy(eRecipient) &&
        (!HasDenounced(eRecipient) ||
         m_iDenounced.get()[static_cast<std::int64_t>(eRecipient)] > denouncementCutoff)) {
        if (pkResults) {
            Localization::String szString;
            if (!HasBeenDenouncedBy(eRecipient) && !HasDenounced(eRecipient)) {
                szString = Localization::Lookup(
                    "LOC_DIPLOMACY_ACTION_FAILURE_REASON_NO_DENOUNCEMENT");
                szString << szWarName;
            } else {
                szString = Localization::Lookup(
                    "LOC_DIPLOMACY_ACTION_FAILURE_REASON_DENOUNCEMENT_TOO_RECENT");
                szString << szWarName;
                szString << denounceTurnsNeeded;
                szString << m_iDenounced.get()[static_cast<std::int64_t>(eRecipient)] - denouncementCutoff;
            }
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
        }
        return false;
    }

    if (HasDefensivePact(eRecipient)) {
        if (pkResults) {
            Localization::String szString =
                Localization::Lookup("LOC_DIPLOMACY_ACTION_FAILURE_REASON_DEFENSIVE_PACT");
            szString << szWarName;
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
        }
        return false;
    }
    if (!Manager::GetInstance().GetPlayer(eRecipient).IsMajor() &&
        static_cast<int>(AI::INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV) < 0) return false;
    if (GetBannedDiploActions(action) == true) return false;
    if (GetBannedDiploActionsSpecificCivilizations(
            action, Manager::GetInstance().GetPlayer(eRecipient).GetCivilizationType())) return false;

    bool meetsCause = assumeCause;
    int minimumPeaceTurns = Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->DIPLOMACY_PEACE_MIN_TURNS(),
        GameSpeed_ScalingTypes::SCALING_HALF);
    const GameCore::Player::Instance & opponent = Manager::GetInstance().GetPlayer(eRecipient);
    if (!meetsCause) {
        switch (warType) {
        case WarTypes::NO_WAR:
        case WarTypes::EMERGENCY_WAR:
        case WarTypes::DEFENSIVE_PACT:
        case WarTypes::JOINT_WAR:
        case WarTypes::SURPRISE_WAR:
        case WarTypes::FORMAL_WAR:
            meetsCause = true;
            break;
        case WarTypes::HOLY_WAR:
            meetsCause = HasCityConvertedBy(opponent.GetID());
            break;
        case WarTypes::RECONQUEST_WAR:
            meetsCause = opponent.GetDiplomacy().IsOccupyingOriginalCity(m_pPlayer->GetID());
            break;
        case WarTypes::LIBERATION_WAR:
            meetsCause = opponent.GetDiplomacy().IsOccupyingOriginalFriendCity(m_pPlayer->GetID());
            break;
        case WarTypes::PROTECTORATE_WAR:
            meetsCause = IsWarOnAlliedCityState(opponent.GetID());
            break;
        case WarTypes::COLONIAL_WAR: {
            const auto& actions = Definitions::GetDiplomaticActionDefinitions();
            const Definition::DiplomaticActionReference colonialAction = actions.Find(
                Utilities::MakeHash("DIPLOACTION_DECLARE_COLONIAL_WAR"));
            const int minimumLead = colonialAction->GetRequiresLeadXEras();
            meetsCause = GetEraLeadOver(opponent.GetID()) >= minimumLead;
            break;
        }
        case WarTypes::TERRITORIAL_WAR:
            meetsCause = AreAdjacentEmpires(opponent.GetID());
            break;
        case WarTypes::SUZERAIN_WAR: {
            if (GetPlayer().GetInfluence().HasSuzerain()) {
                const Instance& suzerain = Manager::GetInstance().GetPlayer(GetPlayer().GetInfluence().GetSuzerain());
                meetsCause = suzerain.GetDiplomacy().IsAtWarWith(eRecipient);
                minimumPeaceTurns = 0;
            }
            break;
        }
        case WarTypes::GOLDEN_AGE_WAR: {
            const auto* actionRefXP1 = Definitions::GetDiplomaticAction_XP1Definitions().Find(
                static_cast<unsigned>(action));
            if (actionRefXP1) {
                const auto* type = actionRefXP1->GetRequiresGoldenAgeCommemorationTypeReference();
                if (type)
                    meetsCause = HasGoldenAgeWithCommemorationType(
                        static_cast<CommemorationTypes>(type->GetCollectionIndex()));
            }
            break;
        }
        case WarTypes::WAR_OF_RETRIBUTION: {
            const auto& actions = Definitions::GetDiplomaticActionDefinitions();
            Definition::DiplomaticActionReference retributionAction = actions.Find(
                static_cast<unsigned>(AI::DiplomaticActions::DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION));
            if (retributionAction && GetBlackboard().GetBrokenPromiseTurn(eRecipient) >= 0) {
                const int turnsAgo = Context::Globals::GetGame()->GetCurrentGameTurn() -
                    GetBlackboard().GetBrokenPromiseTurn(eRecipient);
                meetsCause = turnsAgo < Rules::Economic::Get().AdjustForGameSpeed(
                    retributionAction->GetDuration(), GameSpeed_ScalingTypes::SCALING_HALF);
            }
            break;
        }
        case WarTypes::IDEOLOGICAL_WAR: {
            const GovernmentTypes myGovernment = GetPlayer().GetCulture().GetCurrentGovernment();
            const GovernmentTypes opponentGovernment = opponent.GetCulture().GetCurrentGovernment();
            if (myGovernment != opponentGovernment && myGovernment != GovernmentTypes(-1) &&
                opponentGovernment != GovernmentTypes(-1)) {
                const auto& governments = Definitions::GetGovernmentDefinitions();
                const auto* myGov = governments.Find(static_cast<unsigned>(myGovernment));
                const auto* oppGov = governments.Find(static_cast<unsigned>(opponentGovernment));
                if (myGov && oppGov && myGov->GetTier() && oppGov->GetTier()) {
                    if (std::strcmp(myGov->GetTier(), "Tier3") == 0 &&
                        std::strcmp(oppGov->GetTier(), "Tier3") == 0)
                        meetsCause = true;
                }
            }
            break;
        }
        default:
            break;
        }
    }
    if (!meetsCause) {
        if (pkResults) {
            Localization::String szString =
                Localization::Lookup("LOC_DIPLOMACY_ACTION_FAILURE_REASON_CASUS_BELLI_NOT_MET");
            szString << szWarName;
            szString << szCasusBelliDescription;
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
        }
        return false;
    }

    if (GetAtWarChangeTurn(eRecipient) == -1) return true;
    const int currentGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const bool allowed = GetAtWarChangeTurn(eRecipient) + minimumPeaceTurns <= currentGameTurn;
    if (!allowed && pkResults) {
        Localization::String szString =
            Localization::Lookup("LOC_DIPLOMACY_ACTION_FAILURE_REASON_PEACE_TOO_RECENT");
        szString << szWarName;
        szString << minimumPeaceTurns;
        szString << GetAtWarChangeTurn(eRecipient) + minimumPeaceTurns - currentGameTurn;
        Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
    }
    return allowed;
}

// Linux XP2 RVA 0x2aa5c00
void Diplomacy::IndividualDeclareWarOn(GameCore::PlayerTypes eRecipient,
                                       GameCore::WarTypes warType, bool isTeamWar,
                                       bool bIsJointWar) {
    if (!isTeamWar && !CanDeclareWarOn(eRecipient, warType, false, false, -1, nullptr)) return;

    Instance & recipient = Context::Globals::GetPlayer(eRecipient);
    Game::DiplomaticRelations::Edit().SetAtWar(GetPlayer().GetID(), eRecipient, warType);

    SetHasDelegationAt(eRecipient, false);
    recipient.EditDiplomacy().SetHasDelegationAt(GetPlayer().GetID(), false);
    SetHasEmbassyAt(eRecipient, false);
    recipient.EditDiplomacy().SetHasEmbassyAt(GetPlayer().GetID(), false);
    RecheckVisibilityOn(eRecipient);
    recipient.EditDiplomacy().RecheckVisibilityOn(GetPlayer().GetID());

    Governors & kGovernors = Governors::Edit(m_pPlayer->GetID());
    Cities & recipientCities = recipient.EditCities();
    for (auto& city : recipientCities) {
        Governor::Instance * governor = kGovernors.EditAssignedGovernor(&city);
        if (governor && governor->GetOwner() == m_pPlayer->GetID())
            kGovernors.UnassignGovernor(governor, false, true);
    }

    Governors & kRecipientGovernors = Governors::Edit(recipient);
    Cities & playerCities = m_pPlayer->EditCities();
    for (auto& city : playerCities) {
        Governor::Instance * governor = kRecipientGovernors.EditAssignedGovernor(&city);
        if (governor && governor->GetOwner() == recipient.GetID())
            kRecipientGovernors.UnassignGovernor(governor, false, true);
    }

    if (recipient.GetInfluence().CanReceiveInfluence())
        recipient.EditInfluence().BlockInfluenceFrom(GetPlayer().GetID());

    Context::Globals::GetGame()->GetSignals().OnWarDeclared.Dispatch(
        m_pPlayer.edit(), &recipient, warType, bIsJointWar);

    Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_DECLARE_WAR_MESSAGE");
    Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_DECLARE_WAR_SUMMARY");
    szSummary << GetPlayer().GetName();
    szSummary << recipient.GetName();

    for (Instance * curPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
        const PlayerTypes playerID = curPlayer->GetID();
        if (playerID != GetPlayer().GetID() && playerID != eRecipient &&
            (!curPlayer->GetDiplomacy().HasMet(GetPlayer().GetID()) ||
             !curPlayer->GetDiplomacy().HasMet(eRecipient))) continue;

        Reporting::Notification::Type eType(0x2e66c50cu);
        if (!recipient.IsMajor() || !m_pPlayer->IsMajor())
            eType = Reporting::Notification::Type(0xb3eff359u);

        Reporting::Notification::Send(playerID, eType, szMessage, szSummary,
            Reporting::Value(0xf06a2af2u, static_cast<int>(GetPlayer().GetID())),
            Reporting::Value(0x876d1a64u, static_cast<int>(eRecipient)));
    }

    Reporting::Event::Send(0x7dddaff1u,
                           static_cast<int>(GetPlayer().GetID()), static_cast<int>(eRecipient));
}

// Linux XP2 RVA 0x2aa2f80
void Diplomacy::ApplyWarWeariness() {
    int iExcessAmenityLosses = 0;
    m_aWarWearinessAllocations.edit().clear();
    if (Context::Globals::GetParameters()->WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS() <= 0) return;

    eastl::vector<PlayerTypes> aCivsAtWarWith;
    eastl::vector<PlayerTypes> aNoLongerFightingCivs;
    for (auto* const& player : Manager::GetInstance().GetAliveMajors()) {
        if (player->GetID() == GetPlayer().GetID()) continue;
        if (IsAtWarWith(player->GetID())) {
            if (GetWarWearinessFrom(player->GetID()) > 0)
                aCivsAtWarWith.push_back(player->GetID());
        } else {
            if (GetWarWearinessFrom(player->GetID()) > 0)
                aNoLongerFightingCivs.push_back(player->GetID());
        }
    }

    eastl::sort(aCivsAtWarWith.begin(), aCivsAtWarWith.end(),
                [this](PlayerTypes a, PlayerTypes b) {
                    return GetWarWearinessFrom(a) > GetWarWearinessFrom(b);
                });
    eastl::sort(aNoLongerFightingCivs.begin(), aNoLongerFightingCivs.end(),
                [this](PlayerTypes a, PlayerTypes b) {
                    return GetWarWearinessFrom(a) > GetWarWearinessFrom(b);
                });

    for (PlayerTypes ePlayer : aCivsAtWarWith) {
        const int iWeariness = GetWarWearinessFrom(ePlayer);
        int iLoss = iWeariness / Context::Globals::GetParameters()->WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS();
        if (iLoss > 0) {
            eastl::vector<unsigned int> aFormerCities;
            for (const City::Instance& city : GetPlayer().GetCities()) {
                if (city.GetOriginalOwner() == ePlayer) aFormerCities.push_back(city.GetID());
            }
            eastl::sort(aFormerCities.begin(), aFormerCities.end(),
                        [this](unsigned int a, unsigned int b) {
                            return GetPlayer().GetCities().Find(a)->GetPopulation() >
                                   GetPlayer().GetCities().Find(b)->GetPopulation();
                        });

            for (unsigned int cityID : aFormerCities) {
                const int iPopulation = GetPlayer().GetCities().Find(cityID)->GetPopulation();
                const int iRequiredAmenities = Rules::Economic::Get().GetAmenitiesNeeded(iPopulation);
                if (iRequiredAmenities > 0) {
                    CityWarWeariness record;
                    record.m_cityID = cityID;
                    record.m_iAmenitiesLost = (std::min)(iRequiredAmenities +
                        Context::Globals::GetParameters()->WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_AT_WAR_CITY(), iLoss);
                    m_aWarWearinessAllocations.edit().push_back(record);
                    iLoss -= record.m_iAmenitiesLost;
                    if (iLoss <= 0) break;
                }
            }
            iExcessAmenityLosses += iLoss;
        }
    }

    for (PlayerTypes ePlayer : aNoLongerFightingCivs) {
        const int iWeariness = GetWarWearinessFrom(ePlayer);
        int iLoss = iWeariness / Context::Globals::GetParameters()->WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS();
        if (iLoss > 0) {
            eastl::vector<unsigned int> aFormerCities;
            for (const City::Instance& city : GetPlayer().GetCities()) {
                if (city.GetOriginalOwner() == ePlayer) aFormerCities.push_back(city.GetID());
            }
            eastl::sort(aFormerCities.begin(), aFormerCities.end(),
                        [this](unsigned int a, unsigned int b) {
                            return GetPlayer().GetCities().Find(a)->GetPopulation() >
                                   GetPlayer().GetCities().Find(b)->GetPopulation();
                        });

            for (unsigned int cityID : aFormerCities) {
                const int iPopulation = GetPlayer().GetCities().Find(cityID)->GetPopulation();
                const int iRequiredAmenities = Rules::Economic::Get().GetAmenitiesNeeded(iPopulation);
                if (iRequiredAmenities > 0) {
                    CityWarWeariness record;
                    record.m_cityID = cityID;
                    record.m_iAmenitiesLost = (std::min)(iRequiredAmenities +
                        Context::Globals::GetParameters()->WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_NONFOUNDED_CITY(), iLoss);
                    m_aWarWearinessAllocations.edit().push_back(record);
                    iLoss -= record.m_iAmenitiesLost;
                    if (iLoss <= 0) break;
                }
            }
            iExcessAmenityLosses += iLoss;
        }
    }

    if (iExcessAmenityLosses <= 0) return;

    eastl::vector<unsigned int> aNonOriginalCities;
    for (const City::Instance& city : GetPlayer().GetCities()) {
        const PlayerTypes eOriginalOwner = city.GetOriginalOwner();
        if (eOriginalOwner == GetPlayer().GetID()) continue;
        if (eastl::find(aCivsAtWarWith.begin(), aCivsAtWarWith.end(), eOriginalOwner) !=
            aCivsAtWarWith.end()) continue;
        if (eastl::find(aNoLongerFightingCivs.begin(), aNoLongerFightingCivs.end(), eOriginalOwner) !=
            aNoLongerFightingCivs.end()) continue;
        aNonOriginalCities.push_back(city.GetID());
    }
    eastl::sort(aNonOriginalCities.begin(), aNonOriginalCities.end(),
                [this](unsigned int a, unsigned int b) {
                    return GetPlayer().GetCities().Find(a)->GetPopulation() >
                           GetPlayer().GetCities().Find(b)->GetPopulation();
                });

    for (unsigned int cityID : aNonOriginalCities) {
        const int iPopulation = GetPlayer().GetCities().Find(cityID)->GetPopulation();
        const int iRequiredAmenities = Rules::Economic::Get().GetAmenitiesNeeded(iPopulation);
        if (iRequiredAmenities > 0) {
            CityWarWeariness record;
            record.m_cityID = cityID;
            record.m_iAmenitiesLost = (std::min)(iRequiredAmenities +
                Context::Globals::GetParameters()->WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_NONFOUNDED_CITY(), iExcessAmenityLosses);
            m_aWarWearinessAllocations.edit().push_back(record);
            iExcessAmenityLosses -= record.m_iAmenitiesLost;
            if (iExcessAmenityLosses <= 0) break;
        }
    }

    if (iExcessAmenityLosses <= 0) return;

    eastl::vector<unsigned int> aOriginalCities;
    for (const City::Instance& city : GetPlayer().GetCities()) {
        if (city.GetOriginalOwner() == GetPlayer().GetID()) aOriginalCities.push_back(city.GetID());
    }
    eastl::sort(aOriginalCities.begin(), aOriginalCities.end(),
                [this](unsigned int a, unsigned int b) {
                    return GetPlayer().GetCities().Find(a)->GetPopulation() >
                           GetPlayer().GetCities().Find(b)->GetPopulation();
                });

    for (unsigned int cityID : aOriginalCities) {
        const int iPopulation = GetPlayer().GetCities().Find(cityID)->GetPopulation();
        const int iRequiredAmenities = Rules::Economic::Get().GetAmenitiesNeeded(iPopulation);
        if (iRequiredAmenities > 0) {
            CityWarWeariness record;
            record.m_cityID = cityID;
            record.m_iAmenitiesLost = (std::min)(iRequiredAmenities +
                Context::Globals::GetParameters()->WAR_WEARINESS_LOSS_OVER_REQ_AMENITIES_FOUNDED_CITY(), iExcessAmenityLosses);
            m_aWarWearinessAllocations.edit().push_back(record);
            iExcessAmenityLosses -= record.m_iAmenitiesLost;
            if (iExcessAmenityLosses <= 0) break;
        }
    }
}

// Linux XP2 RVA 0x2aa7970
bool Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions action,
                                        GameCore::PlayerTypes eTargetPlayer, bool,
                                        bool assumeDenouncement, bool assumeCorrectState,
                                        Data::TypedVariantMap * pkResults,
                                        bool checkNotifications) const {
    action = Types::GetIndex(action);
    const Game::Instance& kGame = Game::GetInstance();
    if (GetPlayer().IsHuman() && kGame.IsPaused() && checkNotifications) return false;

    const Instance& opponent = Context::Globals::GetPlayer(eTargetPlayer);
    const auto & diplomaticActionDefinitions = Definitions::GetDiplomaticActionDefinitions();
    const auto & diplomaticActionXP1Definitions = Definitions::GetDiplomaticAction_XP1Definitions();
    const auto & diplomaticActionXP2Definitions = Definitions::GetDiplomaticAction_XP2Definitions();
    const auto * actionRef =
        diplomaticActionDefinitions.Find(static_cast<unsigned>(action));
    if (!actionRef) return false;

    const auto * actionRefXP1 =
        diplomaticActionXP1Definitions.Find(actionRef->GetDiplomaticActionTypeHash());
    const auto * actionRefXP2 =
        diplomaticActionXP2Definitions.Find(actionRef->GetDiplomaticActionTypeHash());
    const auto & civicDefinitions = Definitions::GetCivicDefinitions();
    const auto & technologyDefinitions = Definitions::GetTechnologyDefinitions();

    if (actionRef->GetInitiatorPrereqCivic()) {
        const auto * civicRef = civicDefinitions.Find(
            Utilities::MakeHash(actionRef->GetInitiatorPrereqCivic()));
        if (!GetPlayer().GetCulture().HasCivic(static_cast<CivicTypes>(civicRef->GetCollectionIndex()))) {
            CivicTypes eOverrideCivic = static_cast<CivicTypes>(-1);
            TechTypes eOverrideTech = static_cast<TechTypes>(-1);
            const auto eAction = static_cast<AI::DiplomaticActions>(actionRef->GetCollectionIndex());
            if (!GetDiploActionPrereqOverride(eAction, eOverrideCivic, eOverrideTech)) return false;
            if (eOverrideCivic == static_cast<CivicTypes>(-1) ||
                !GetPlayer().GetCulture().HasCivic(eOverrideCivic)) return false;
        }
    }

    if (actionRef->GetTargetPrereqCivic()) {
        const auto * civicRef = civicDefinitions.Find(
            Utilities::MakeHash(actionRef->GetTargetPrereqCivic()));
        if (!opponent.GetCulture().HasCivic(static_cast<CivicTypes>(civicRef->GetCollectionIndex())))
            return false;
    }

    if (actionRef->GetInitiatorObsoleteCivic()) {
        const auto * civicRef = civicDefinitions.Find(
            Utilities::MakeHash(actionRef->GetInitiatorObsoleteCivic()));
        if (GetPlayer().GetCulture().HasCivic(static_cast<CivicTypes>(civicRef->GetCollectionIndex())))
            return false;
    }

    if (actionRef->GetInitiatorPrereqTech()) {
        const auto * techRef = technologyDefinitions.Find(
            Utilities::MakeHash(actionRef->GetInitiatorPrereqTech()));
        if (!GetPlayer().GetTechs().HasTech(static_cast<TechTypes>(techRef->GetCollectionIndex()))) {
            CivicTypes eOverrideCivic = static_cast<CivicTypes>(-1);
            TechTypes eOverrideTech = static_cast<TechTypes>(-1);
            const auto eAction = static_cast<AI::DiplomaticActions>(actionRef->GetCollectionIndex());
            if (!GetDiploActionPrereqOverride(eAction, eOverrideCivic, eOverrideTech)) return false;
            if (eOverrideTech == static_cast<TechTypes>(-1) ||
                !GetPlayer().GetTechs().HasTech(eOverrideTech)) return false;
        }
    }

    if (actionRef->GetTargetPrereqTech()) {
        const auto * techRef = technologyDefinitions.Find(
            Utilities::MakeHash(actionRef->GetTargetPrereqTech()));
        if (!opponent.GetTechs().HasTech(static_cast<TechTypes>(techRef->GetCollectionIndex())))
            return false;
    }

    if (actionRef->IsNoCurrentDelegation() && HasDelegationAt(eTargetPlayer)) return false;
    if (actionRef->IsNoCurrentEmbassy() && HasEmbassyAt(eTargetPlayer)) return false;
    if (actionRef->IsNoCurrentOpenBorders() &&
        opponent.GetDiplomacy().HasOpenBordersFrom(GetPlayer().GetID())) return false;
    if (actionRef->IsNoCurrentDenunciation() && HasDenounced(eTargetPlayer)) return false;
    if (actionRef->IsNoCurrentDOF() && HasDeclaredFriendship(eTargetPlayer)) return false;
    if (actionRef->IsNoCurrentResearchAgreement() &&
        GetResearchAgreementTech(eTargetPlayer) != static_cast<TechTypes>(-1)) return false;
    if (actionRef->IsNoCurrentDefensivePact() &&
        (HasDefensivePact(eTargetPlayer) ||
         GetPlayer().GetTeam() == Context::Globals::GetPlayer(eTargetPlayer).GetTeam())) return false;
    if (actionRef->IsRequiresAlliance() && !HasAllied(eTargetPlayer)) return false;
    if (actionRefXP1 && actionRefXP1->IsRequiresAllianceSoonToEnd() &&
        GetAllianceTurnsUntilEnd(eTargetPlayer) > 5) return false;
    if (HasAllied(eTargetPlayer) && actionRefXP1 && actionRefXP1->GetAllianceType()) return false;
    if (actionRef->IsRequiresTeamMembership() &&
        GetPlayer().GetTeam() != Context::Globals::GetPlayer(eTargetPlayer).GetTeam()) return false;

    const int iCost = Rules::Economic::Get().GetDiplomaticActionCost(
        actionRef->GetDiplomaticActionTypeHash());
    if (GetPlayer().GetTreasury().GetGoldBalance().AsInt() < iCost) {
        if (!pkResults) return false;
        Localization::String szString = Localization::Lookup(
            "LOC_DIPLOMACY_ACTION_FAILURE_REASON_INSUFFICIENT_GOLD");
        szString << actionRef->GetName();
        szString << iCost;
        Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
        return false;
    }

    using Action = AI::DiplomaticActions;
    WarTypes warType = WarTypes::NO_WAR;
    switch (static_cast<Action>(actionRef->GetTypeHash())) {
    case Action::DIPLOACTION_DECLARE_WAR_MINOR_CIV:
    case Action::DIPLOACTION_DECLARE_SURPRISE_WAR:
        warType = WarTypes::SURPRISE_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_COLONIAL_WAR:
        warType = WarTypes::COLONIAL_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION:
        warType = WarTypes::WAR_OF_RETRIBUTION;
        break;
    case Action::DIPLOACTION_DECLARE_LIBERATION_WAR:
        warType = WarTypes::LIBERATION_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_RECONQUEST_WAR:
        warType = WarTypes::RECONQUEST_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_FORMAL_WAR:
        warType = WarTypes::FORMAL_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_PROTECTORATE_WAR:
        warType = WarTypes::PROTECTORATE_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_HOLY_WAR:
        warType = WarTypes::HOLY_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_GOLDEN_AGE_WAR:
        warType = WarTypes::GOLDEN_AGE_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_TERRITORIAL_WAR:
        warType = WarTypes::TERRITORIAL_WAR;
        break;
    case Action::DIPLOACTION_DECLARE_IDEOLOGICAL_WAR:
        warType = WarTypes::IDEOLOGICAL_WAR;
        break;
    default:
        break;
    }
    const int denouncementTurnsNeeded = actionRef->GetDenouncementTurnsRequired();
    if (warType != WarTypes::NO_WAR && !CanDeclareWarOn(eTargetPlayer, warType, assumeDenouncement,
                                                       false, denouncementTurnsNeeded, pkResults)) return false;

    bool validInState = false;
    const int eState = m_pPlayer->GetDiplomaticAI().GetDiplomaticStateIndex(eTargetPlayer);
    if (eState < 0) return false;
    if (static_cast<Action>(actionRef->GetTypeHash()) != Action::DIPLOACTION_VIEW_TRADE &&
        static_cast<Action>(actionRef->GetTypeHash()) != Action::DIPLOACTION_VIEW_DEMAND_TRIBUTE) {
        const auto& state = Definitions::GetDiplomaticStateDefinitions().At(static_cast<unsigned>(eState));
        const auto& stateActions = state->GetValidActions();
        for (const auto* stateAction : stateActions) {
            if (stateAction->GetDiplomaticActionReference()->GetCollectionIndex() ==
                static_cast<unsigned>(action)) {
                if (!stateAction->IsTeamOnly() || HasPermanentAlliance(eTargetPlayer)) {
                    validInState = true;
                    break;
                }
            }
        }
        if (!validInState && !assumeCorrectState &&
            m_pPlayer->IsMajor() == opponent.IsMajor()) return false;
    }

    if (actionRefXP1 && actionRefXP1->GetAllianceType()) {
        const AllianceTypes eAlliance = static_cast<AllianceTypes>(
            actionRefXP1->GetAllianceReference()->GetCollectionIndex());
        if (GetPlayerWithAllianceType(eAlliance) != PlayerTypes::NO_PLAYER) {
            if (!pkResults) return false;
            Localization::String szString = Localization::Lookup(
                "LOC_DIPLOACTION_INVALID_REASON_YOU_HAVE_THIS_ALLIANCE");
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
            return false;
        }
        if (opponent.GetDiplomacy().GetPlayerWithAllianceType(eAlliance) != PlayerTypes::NO_PLAYER) {
            if (!pkResults) return false;
            Localization::String szString = Localization::Lookup(
                "LOC_DIPLOACTION_INVALID_REASON_THEY_HAVE_THIS_ALLIANCE");
            szString << opponent.GetName();
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
            return false;
        }
    }

    if (static_cast<Action>(actionRef->GetTypeHash()) == Action::DIPLOACTION_MAKE_PEACE ||
        static_cast<Action>(actionRef->GetTypeHash()) == Action::DIPLOACTION_PROPOSE_PEACE_DEAL)
        return CanMakePeaceWith(eTargetPlayer, false, pkResults);

    if (actionRef->IsRequiresConvertedCity() &&
        !HasCityConvertedBy(opponent.GetID())) return false;
    if (actionRef->IsRequiresOccupiedCity() &&
        !opponent.GetDiplomacy().IsOccupyingOriginalCity(GetPlayer().GetID())) return false;
    if (actionRef->IsRequiresOccupiedFriendlyCity() &&
        !opponent.GetDiplomacy().IsOccupyingOriginalFriendCity(GetPlayer().GetID())) return false;
    if (actionRef->IsRequiresWarOnAlliedCityState() && !IsWarOnAlliedCityState(opponent.GetID()))
        return false;
    if (actionRef->GetRequiresLeadXEras() > 0) {
        const int requiredLead = actionRef->GetRequiresLeadXEras();
        if (GetEraLeadOver(eTargetPlayer) < requiredLead) return false;
    }
    if (actionRef->IsRequiresAdjacentEmpires() && !AreAdjacentEmpires(eTargetPlayer)) return false;

    const auto * actionRefForGoldenAge =
        Definitions::GetDiplomaticAction_XP1Definitions().Find(actionRef->GetTypeHash());
    const auto * goldenAgeType = actionRefForGoldenAge
        ? actionRefForGoldenAge->GetRequiresGoldenAgeCommemorationTypeReference() : nullptr;
    if (goldenAgeType &&
        !HasGoldenAgeWithCommemorationType(static_cast<CommemorationTypes>(
            goldenAgeType->GetCollectionIndex()))) return false;

    if (GetBannedDiploActions(action)) return false;
    if (GetBannedDiploActionsSpecificCivilizations(action, opponent.GetCivilizationType()))
        return false;

    int iTurnPromiseMade = -1;
    bool bPromiseBroken = false;
    PromiseTypes ePromiseType = PromiseTypes::NO_PROMISE;
    switch (static_cast<Action>(actionRef->GetTypeHash())) {
    case Action::DIPLOACTION_KEEP_PROMISE_DONT_SPY:
        ePromiseType = PromiseTypes::PROMISE_DONT_SPY_ON_ME;
        break;
    case Action::DIPLOACTION_KEEP_PROMISE_DONT_CONVERT:
        ePromiseType = PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES;
        break;
    case Action::DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS:
        ePromiseType = PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS;
        break;
    case Action::DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR:
        ePromiseType = PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME;
        break;
    default:
        break;
    }
    if (ePromiseType != PromiseTypes::NO_PROMISE) {
        const bool bPromiseMade = IsPromiseMade(eTargetPlayer, ePromiseType, &iTurnPromiseMade,
                                                &bPromiseBroken, nullptr);
        if (bPromiseMade) {
            if (GetIncursionsSince(eTargetPlayer, ePromiseType, iTurnPromiseMade, nullptr) <= 0) return false;
        } else {
            GetLastPromiseMade(eTargetPlayer, ePromiseType, &iTurnPromiseMade, nullptr);
            if (GetIncursionsSince(eTargetPlayer, ePromiseType, iTurnPromiseMade, nullptr) <= 0) return false;
        }
    }

    if (actionRefXP2) {
        if (actionRefXP2->GetFavorCost() > Congress::Get(GetPlayer().GetID()).GetDiplomaticFavor()) {
            if (!pkResults) return false;
            Localization::String szString = Localization::Lookup(
                "LOC_DIPLOMACY_ACTION_FAILURE_REASON_INSUFFICIENT_FAVOR");
            szString << actionRef->GetName();
            szString << actionRefXP2->GetFavorCost();
            Reporting::AddString(*pkResults, 0xbd03bdd8u, szString);
            return false;
        }
        if (actionRefXP2->GetRequiredPromise()) {
            int iPromiseTurn = 0;
            bool isBroken = false;
            bool isSkipped = false;
            if (!IsPromiseMade(eTargetPlayer,
                               static_cast<PromiseTypes>(actionRefXP2->GetRequiredPromiseHash()),
                               &iPromiseTurn, &isBroken, &isSkipped) &&
                (isSkipped || isBroken)) return false;
        }
    }

    if (!GameCore::Diplomacy::Manager::IsActionAllowed(
            static_cast<GameCore::Diplomacy::Action::Types::Type>(
                ConvertAIDiplomaticActionID(action)), {}))
        return false;
    if (checkNotifications && HasPendingNotificationForAction(action, eTargetPlayer)) return false;
    return true;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab13a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::IncursionData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {
Diplomacy::~Diplomacy() = default;
}

namespace GameCore::Player {

void Diplomacy::ChangeYieldPerEmbassy(int iAmount, YieldTypes eYield) {
    if (int(eYield) == -1) return;
    const int index = Definitions::GetYieldDefinitions().Find(unsigned(eYield))->GetCollectionIndex();
    m_aYieldPerEmbassy.edit()[index] = iAmount;
}

void Diplomacy::ChangeYieldPerDelegation(int iAmount, YieldTypes eYield) {
    if (int(eYield) == -1) return;
    const int index = Definitions::GetYieldDefinitions().Find(unsigned(eYield))->GetCollectionIndex();
    m_aYieldPerDelegation.edit()[index] = iAmount;
}

} // namespace GameCore::Player

namespace Serialization {
const int CurrentGossipTypeCountListVersion = 1;
const int CurrentOldPromiseTypeMadeListVersion = 1;
const int CurrentPromiseTypeMadeListVersion = 1;
const int CurrentIncursionMadeListVersion = 1;

// Linux XP2 RVA 0x2a9e540
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::GossipTypeCountList::value_type& readFrom) {
    Serialization::operator<<(saveTo, readFrom.first);
    saveTo.operator<<(readFrom.second);
    return saveTo;
}

// Linux XP2 RVA 0x2a9e570
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::GossipTypeCountList::value_type& writeTo) {
    Serialization::operator>>(loadFrom, writeTo.first);
    loadFrom.operator>>(writeTo.second);
    return loadFrom;
}

// Linux XP2 RVA 0x2a9e5a0
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::GossipTypeCountList& readFrom) {
    saveTo.operator<<(Serialization::CurrentGossipTypeCountListVersion);
    const unsigned int count = readFrom.size();
    saveTo.operator<<(count);
    auto current = readFrom.begin();
    const auto end = readFrom.end();
    while (current != end) {
        Serialization::operator<<(saveTo, *current);
        ++current;
    }
    return saveTo;
}

// Linux XP2 RVA 0x2a9e620
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::GossipTypeCountList& writeTo) {
    int version;
    loadFrom.operator>>(version);
    unsigned int count;
    loadFrom.operator>>(count);
    while (count--) {
        GameCore::Player::GossipTypeCountList::value_type value;
        Serialization::operator>>(loadFrom, value);
        writeTo.insert(value);
    }
    return loadFrom;
}

// Linux XP2 RVA 0x2a9e6a0
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::OldPromiseTypeMadeList::value_type& readFrom) {
    Serialization::operator<<(saveTo, readFrom.first);
    Serialization::operator<<(saveTo, readFrom.second);
    return saveTo;
}

// Linux XP2 RVA 0x2a9e6d0
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::OldPromiseTypeMadeList::value_type& writeTo) {
    Serialization::operator>>(loadFrom, writeTo.first);
    Serialization::operator>>(loadFrom, writeTo.second);
    return loadFrom;
}

// Linux XP2 RVA 0x2a9e700
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::OldPromiseTypeMadeList& readFrom) {
    saveTo.operator<<(Serialization::CurrentOldPromiseTypeMadeListVersion);
    const unsigned int count = readFrom.size();
    saveTo.operator<<(count);
    auto current = readFrom.begin();
    const auto end = readFrom.end();
    while (current != end) {
        Serialization::operator<<(saveTo, *current);
        ++current;
    }
    return saveTo;
}

// Linux XP2 RVA 0x2a9e780
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::OldPromiseTypeMadeList& writeTo) {
    int version;
    loadFrom.operator>>(version);
    unsigned int count;
    loadFrom.operator>>(count);
    while (count--) {
        GameCore::Player::OldPromiseTypeMadeList::value_type value;
        Serialization::operator>>(loadFrom, value);
        writeTo.insert(value);
    }
    return loadFrom;
}

// Linux XP2 RVA 0x2a9e800
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::PromiseTypeMadeList::value_type& readFrom) {
    Serialization::operator<<(saveTo, readFrom.first);
    Serialization::operator<<(saveTo, readFrom.second);
    return saveTo;
}

// Linux XP2 RVA 0x2a9e830
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::PromiseTypeMadeList::value_type& writeTo) {
    Serialization::operator>>(loadFrom, writeTo.first);
    Serialization::operator>>(loadFrom, writeTo.second);
    return loadFrom;
}

// Linux XP2 RVA 0x2a9e860
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::PromiseTypeMadeList& readFrom) {
    saveTo.operator<<(Serialization::CurrentPromiseTypeMadeListVersion);
    const unsigned int count = readFrom.size();
    saveTo.operator<<(count);
    auto current = readFrom.begin();
    const auto end = readFrom.end();
    while (current != end) {
        Serialization::operator<<(saveTo, *current);
        ++current;
    }
    return saveTo;
}

// Linux XP2 RVA 0x2a9e8e0
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::PromiseTypeMadeList& writeTo) {
    int version;
    loadFrom.operator>>(version);
    unsigned int count;
    loadFrom.operator>>(count);
    while (count--) {
        GameCore::Player::PromiseTypeMadeList::value_type value;
        Serialization::operator>>(loadFrom, value);
        writeTo.insert(value);
    }
    return loadFrom;
}

// Linux XP2 RVA 0x2a9e960
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::IncursionMadeList::value_type& readFrom) {
    Serialization::operator<<(saveTo, readFrom.first);
    Serialization::operator<<(saveTo, readFrom.second);
    return saveTo;
}

// Linux XP2 RVA 0x2a9e990
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::IncursionMadeList::value_type& writeTo) {
    Serialization::operator>>(loadFrom, writeTo.first);
    Serialization::operator>>(loadFrom, writeTo.second);
    return loadFrom;
}

// Linux XP2 RVA 0x2a9e9c0
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::IncursionMadeList& readFrom) {
    saveTo.operator<<(Serialization::CurrentIncursionMadeListVersion);
    const unsigned int count = readFrom.size();
    saveTo.operator<<(count);
    auto current = readFrom.begin();
    const auto end = readFrom.end();
    while (current != end) {
        Serialization::operator<<(saveTo, *current);
        ++current;
    }
    return saveTo;
}

// Linux XP2 RVA 0x2a9ea40
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::IncursionMadeList& writeTo) {
    int version;
    loadFrom.operator>>(version);
    unsigned int count;
    loadFrom.operator>>(count);
    while (count--) {
        GameCore::Player::IncursionMadeList::value_type value;
        Serialization::operator>>(loadFrom, value);
        writeTo.insert(value);
    }
    return loadFrom;
}

} // namespace Serialization

// Linux XP2 RVA 0x2ab1350
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::PromiseData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ab13f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::MessageData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ab1440
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiploVisibilityAddition & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ab1490
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityWarWeariness & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ab14e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CasusBelliData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ab1530
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomaticYieldModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ab1580
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomaticMovementModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ab15d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiplomaticCombatModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ab1620
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DiploActionPrereqOverride & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ab1670
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::BannedDiploActionsSpecificCivilizations & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace Types {

using Discussions = GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>;

// Linux XP2 RVA 0x2ab4490
template bool* StaticArray<bool, 64>::end();
// Linux XP2 RVA 0x2ab4480
template bool* StaticArray<bool, 64>::begin();
// Linux XP2 RVA 0x2adf380
template const FixedPointT<8>* StaticArray<FixedPointT<8>, 64>::end() const;
// Linux XP2 RVA 0x2adf370
template const FixedPointT<8>* StaticArray<FixedPointT<8>, 64>::begin() const;
// Linux XP2 RVA 0x2acc480
template const GameCore::Player::CasusBelliData* StaticArray<GameCore::Player::CasusBelliData, 64>::end() const;
// Linux XP2 RVA 0x2acc470
template const GameCore::Player::CasusBelliData* StaticArray<GameCore::Player::CasusBelliData, 64>::begin() const;
// Linux XP2 RVA 0x2ad6350
template const Discussions* StaticArray<Discussions, 64>::end() const;
// Linux XP2 RVA 0x2ad6340
template const Discussions* StaticArray<Discussions, 64>::begin() const;
// Linux XP2 RVA 0x2ac0fc0
template const bool* StaticArray<bool, 64>::end() const;
// Linux XP2 RVA 0x2ac0fb0
template const bool* StaticArray<bool, 64>::begin() const;
// Linux XP2 RVA 0x2adf4a0
template const unsigned* StaticArray<unsigned, 64>::end() const;
// Linux XP2 RVA 0x2adf490
template const unsigned* StaticArray<unsigned, 64>::begin() const;
// Linux XP2 RVA 0x2af5730
template GameCore::UnitPromotionTypes& Vector<GameCore::UnitPromotionTypes, LinearAlloc::Default<1, 0>>::back();
// Linux XP2 RVA 0x2af5700
template unsigned Vector<GameCore::UnitPromotionTypes, LinearAlloc::Default<1, 0>>::push_back();
// Linux XP2 RVA 0x2131870
template pair<String::Basic, String::Basic>::pair(pair&&);
// Linux XP2 RVA 0x21317c0
template pair<String::Basic, String::Basic>::pair();

} // namespace Types

// Linux XP2 RVA 0x2ae4aa0
template const GameCore::District::Instance* RecycledIDContainer<GameCore::District::Instance, 8, 16>::BeginIndex(int*) const;
// Linux XP2 RVA 0x2ae4ab0
template const GameCore::District::Instance* RecycledIDContainer<GameCore::District::Instance, 8, 16>::NextIndex(int*) const;
// Linux XP2 RVA 0x2b058b0
template const GameCore::Formation::Instance* RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::BeginIndex(int*) const;
// Linux XP2 RVA 0x2b058c0
template const GameCore::Formation::Instance* RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::NextIndex(int*) const;
// Linux XP2 RVA 0x2b058a0
template uint RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::Size() const;
// Linux XP2 RVA 0x2428080
template const RecycledIDContainer<GameCore::Governor::Instance, 8, 16>::const_iterator RecycledIDContainer<GameCore::Governor::Instance, 8, 16>::const_iterator::operator++(int);

namespace Serialization {

// Linux XP2 RVA 0x2a9c210
IStream& operator>>(IStream& stream, GameCore::Player::DiplomaticYieldModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eSource;
    stream >> value.m_iTurnsActive;
    stream >> value.m_eYieldType;
    stream >> value.m_iYieldModifier;
    ReadVersioned(stream, value.m_bStackWithOtherDiploYieldModifiers, version, 2, false);
    return stream;
}

// Linux XP2 RVA 0x2a9be90
IStream& operator>>(IStream& stream, GameCore::Player::PromiseData& value) {
    int version;
    stream >> version;
    stream >> value.m_TurnMade;
    stream >> value.m_bPromiseSkipped;
    stream >> value.m_bPromiseBroken;
    ReadVersioned(stream, value.m_bPromiseBrokenNotificationSent, version, 43, false);
    ReadVersioned(stream, value.m_bPromiseReportRepeatOffense, version, 44, false);
    stream >> value.m_TurnBroken;
    return stream;
}

} // namespace Serialization

// Linux XP2 RVA 0x2ab1280
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::PromiseTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2ab12c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GossipTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa7920
void Diplomacy::NeverMakePeaceWith(GameCore::PlayerTypes eRecipient) {
    EditPlayer().GetDiplomaticAI().SetExcludedItem(eRecipient, 0x8bbf84ccu, 0x209afa81u);
}

// Linux XP2 RVA 0x2aa7950
bool Diplomacy::IsDiplomaticActionValidIgnoringNotifications(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eTargetPlayer, bool forcePathUpdate, bool assumeDenouncement, bool assumeCorrectState, ::Data::TypedVariantMap * pkResults) const {
    return IsDiplomaticActionValid(action, eTargetPlayer, false, assumeDenouncement, assumeCorrectState, pkResults, false);
}

// Linux XP2 RVA 0x2aa8680
bool Diplomacy::GetDiploActionPrereqOverride(AI::DiplomaticActions action,
                                             CivicTypes& civic, TechTypes& technology) const {
    for (const auto& override : m_aDiploActionOverrides.get()) {
        if (override.m_eDiploAction != action) continue;
        civic = override.m_eCivicType;
        technology = override.m_eTechType;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2aace80
int Diplomacy::GetNumPlayersMet() const {
    int count = 0;
    for (const auto* player : Manager::GetInstance().GetAlive())
        if (player->GetID() != GetPlayer().GetID() && HasMet(player->GetID()) && !player->IsBarbarian()) ++count;
    return count;
}

// Linux XP2 RVA 0x2aae9e0
void Diplomacy::RemoveDynamicVisibility(DiplomaticVisibilitySources source) {
    eastl::vector<DiploVisibilityAddition, eastl::allocator> dynamicBonuses;
    dynamicBonuses = m_aDynamicBonuses.get();
    m_aDynamicBonuses.edit().clear();
    auto bonus = dynamicBonuses.begin();
    while (bonus != dynamicBonuses.end()) {
        if (bonus->m_eSource != source) m_aDynamicBonuses.edit().push_back(*bonus);
        ++bonus;
    }
}

// Linux XP2 RVA 0x2aaec30
GameCore::AI::DiplomaticStates Diplomacy::GetDiplomaticState(GameCore::PlayerTypes eOtherPlayer) const {
    return static_cast<AI::DiplomaticStates>(m_pPlayer->GetDiplomaticAI().GetDiplomaticStateIndex(eOtherPlayer));
}

// Linux XP2 RVA 0x2aaf200
int GetNumberOfTurnsIncurionIsRemembered(GameCore::PromiseTypes ePromiseType) {
    return ePromiseType == PromiseTypes::INCURSION_AGENDA_WITH_SHIELD_OR_ON_IT_AT_WAR_BONUS_APPLIED
        ? -1 : 50;
}

// Linux XP2 RVA 0x2aaf9a0
int GetPromiseComplianceAllowanceTurns(GameCore::PromiseTypes ePromiseType) {
    return ePromiseType == PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME ? 5 : 0;
}

// Linux XP2 RVA 0x2aaf9b0
int GetPromiseCompletionTurns(GameCore::PromiseTypes ePromiseType) {
    switch (ePromiseType) {
    case PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES:
    case PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME:
    case PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS:
    case PromiseTypes::PLEDGE_KEEP_TROOPS_AWAY_FROM_ME:
    case PromiseTypes::PROMISE_DONT_SPY_ON_ME:
        return 30;
    default:
        return 7;
    }
}

// Linux XP2 RVA 0x2aaf9f0
int Diplomacy::GetYieldPerDelegation(YieldTypes eYield) const {
    if (int(eYield) == -1) return 0;
    const auto* yield = Definitions::GetYieldDefinitions().Find(unsigned(eYield));
    const int index = yield->GetCollectionIndex();
    return m_aYieldPerDelegation.get()[index];
}

// Linux XP2 RVA 0x2aafa40
int Diplomacy::CalculateYieldPerDelegation(YieldTypes eYield) const {
    if (int(eYield) == -1) return 0;
    const int index = Definitions::GetYieldDefinitions().Find(unsigned(eYield))->GetCollectionIndex();
    const int rate = GetYieldPerDelegation(YieldTypes(index));
    if (rate <= 0) return 0;
    int count = 0;
    const auto& players = Manager::GetInstance().GetAliveMajors();
    const auto begin = players.begin();
    const auto end = players.end();
    for (auto it = begin; it != end; ++it)
        if ((*it)->GetID() != GetPlayer().GetID() && (*it)->GetDiplomacy().HasDelegationAt(GetPlayer().GetID()))
            ++count;
    return count * rate;
}

// Linux XP2 RVA 0x2aafb80
int Diplomacy::GetYieldPerEmbassy(YieldTypes eYield) const {
    if (int(eYield) == -1) return 0;
    const auto* yield = Definitions::GetYieldDefinitions().Find(unsigned(eYield));
    const int index = yield->GetCollectionIndex();
    return m_aYieldPerEmbassy.get()[index];
}

// Linux XP2 RVA 0x2aafbd0
int Diplomacy::CalculateYieldPerEmbassy(YieldTypes eYield) const {
    if (int(eYield) == -1) return 0;
    const int index = Definitions::GetYieldDefinitions().Find(unsigned(eYield))->GetCollectionIndex();
    const int rate = GetYieldPerEmbassy(YieldTypes(index));
    if (rate <= 0) return 0;
    int count = 0;
    const auto& players = Manager::GetInstance().GetAliveMajors();
    const auto begin = players.begin();
    const auto end = players.end();
    for (auto it = begin; it != end; ++it)
        if ((*it)->GetID() != GetPlayer().GetID() && (*it)->GetDiplomacy().HasEmbassyAt(GetPlayer().GetID()))
            ++count;
    return count * rate;
}

// Linux XP2 RVA 0x2ab0e90
int Diplomacy::CalculateFavorPerDelegation() const {
    const int rate = GetFavorPerDelegation();
    if (rate <= 0) return 0;
    int count = 0;
    const auto& players = Manager::GetInstance().GetAliveMajors();
    const auto begin = players.begin();
    const auto end = players.end();
    for (auto it = begin; it != end; ++it)
        if ((*it)->GetID() != GetPlayer().GetID() && (*it)->GetDiplomacy().HasDelegationAt(GetPlayer().GetID()))
            ++count;
    return count * rate;
}

// Linux XP2 RVA 0x2ab0f50
int Diplomacy::CalculateFavorPerEmbassy() const {
    const int rate = GetFavorPerEmbassy();
    if (rate <= 0) return 0;
    int count = 0;
    const auto& players = Manager::GetInstance().GetAliveMajors();
    const auto begin = players.begin();
    const auto end = players.end();
    for (auto it = begin; it != end; ++it)
        if ((*it)->GetID() != GetPlayer().GetID() && (*it)->GetDiplomacy().HasEmbassyAt(GetPlayer().GetID()))
            ++count;
    return count * rate;
}

} // namespace GameCore::Player
