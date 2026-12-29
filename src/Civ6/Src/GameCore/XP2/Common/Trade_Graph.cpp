#include "CivTech/Libs/Serialization/Common/Serialization_HeapStreams.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Reconstruction/inc/Serialization/MemoryIStream.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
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
#include "Reconstruction/src/Serialization/MemoryOStream.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Telemetry/src/Telemetry.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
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
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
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
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Edge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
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
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/Allocator.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Reconstruction/src/Types/BitwiseHash.inl"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Reconstruction/inc/FAutoVariableBase.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Trade_MovementPathfinder.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/VertexToIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Portal_Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/PathfinderCachingJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Graph.auto.inl"
#include "Reconstruction/src/Platform/JobManager.hpp"
#include "Reconstruction/src/Platform/CompareExchange.hpp"

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf83c0
void Edge::Read(Serialization::IStream& loadFrom) {
    int iVersion;
    loadFrom >> iVersion;
    loadFrom >> m_iID;
    loadFrom >> m_kMostRecentRoute;
    loadFrom >> m_bHasActiveRoute;
    loadFrom >> m_iRoutesStarted;
    loadFrom >> m_iRoutesCompleted;
    loadFrom >> m_vMostRecentPath;
    if (iVersion == 2) {
        PlotIndexFixedArray kCachingJobResult;
        Serialization::ReadVersioned(loadFrom, kCachingJobResult, iVersion, 2, kCachingJobResult);
    }
    loadFrom >> m_iPathTraversalIndex;
    loadFrom >> m_bPathTraversalGoingForward;
    loadFrom >> m_kFromVertex;
    loadFrom >> m_kToVertex;
}

// Linux XP2 RVA 0x2bf8780
Edge::Edge()
    : m_syncArchive(*this, AutoVariableString("Trade::Edge"), AutoVariable::GetSyncManager()),
      m_iID(AutoVariableString("m_iID"), m_syncArchive, -1, false),
      m_kMostRecentRoute(AutoVariableString("m_kMostRecentRoute"), m_syncArchive),
      m_bHasActiveRoute(AutoVariableString("m_bHasActiveRoute"), m_syncArchive, false, false),
      m_iRoutesStarted(AutoVariableString("m_iRoutesStarted"), m_syncArchive, 0, false),
      m_iRoutesCompleted(AutoVariableString("m_iRoutesCompleted"), m_syncArchive, 0, false),
      m_vMostRecentPath(AutoVariableString("m_vMostRecentPath"), m_syncArchive),
      m_iPathTraversalIndex(AutoVariableString("m_iPathTraversalIndex"), m_syncArchive, 0, false),
      m_bPathTraversalGoingForward(AutoVariableString("m_bPathTraversalGoingForward"), m_syncArchive, false, false),
      m_kFromVertex(AutoVariableString("m_kFromVertex"), m_syncArchive),
      m_kToVertex(AutoVariableString("m_kToVertex"), m_syncArchive) {
    m_kFromVertex.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(&Manager::EdgeVertexesChanged));
    m_kToVertex.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(&Manager::EdgeVertexesChanged));
}

// Linux XP2 RVA 0x2bf8cc0
Edge::Edge(const GameCore::Trade::Edge& rhs)
    : m_syncArchive(*this, AutoVariableString("Trade::Edge"), AutoVariable::GetSyncManager()),
      m_iID(AutoVariableString("m_iID"), m_syncArchive, -1, false),
      m_kMostRecentRoute(AutoVariableString("m_kMostRecentRoute"), m_syncArchive),
      m_bHasActiveRoute(AutoVariableString("m_bHasActiveRoute"), m_syncArchive, false, false),
      m_iRoutesStarted(AutoVariableString("m_iRoutesStarted"), m_syncArchive, 0, false),
      m_iRoutesCompleted(AutoVariableString("m_iRoutesCompleted"), m_syncArchive, 0, false),
      m_vMostRecentPath(AutoVariableString("m_vMostRecentPath"), m_syncArchive),
      m_iPathTraversalIndex(AutoVariableString("m_iPathTraversalIndex"), m_syncArchive, 0, false),
      m_bPathTraversalGoingForward(AutoVariableString("m_bPathTraversalGoingForward"), m_syncArchive, false, false),
      m_kFromVertex(AutoVariableString("m_kFromVertex"), m_syncArchive),
      m_kToVertex(AutoVariableString("m_kToVertex"), m_syncArchive) {
    *this = rhs;
}

// Linux XP2 RVA 0x2bf92f0
void Edge::Initialize(int iID, const Vertex & fromVertex, const Vertex & toVertex) {
    m_iID = iID;
    m_kFromVertex = fromVertex;
    m_kToVertex = toVertex;
    AttachAutoArchive();
}

// Linux XP2 RVA 0x2bf9350
void Edge::AddNewRoute(const Route & tradeRoute) {
    if (m_bHasActiveRoute.get()) return;
    m_kMostRecentRoute = tradeRoute;
    m_iPathTraversalIndex = 0;
    m_bHasActiveRoute = true;
    m_bPathTraversalGoingForward = true;
    ++m_iRoutesStarted;
}

// Linux XP2 RVA 0x2bf9400
void Edge::RemoveCurrentRoute() {
    if (!m_bHasActiveRoute.get()) return;
    m_bHasActiveRoute = false;
    ++m_iRoutesCompleted;
}

// Linux XP2 RVA 0x2bf94a0
void Edge::AddNewPathFromCacheResult(const Pathfinder::ResultNodeArray & kReversePath) {
    auto& path = m_vMostRecentPath.edit();
    path.clear();
    if (kReversePath.size() <= 1) return;
    path.reserve(kReversePath.size() - 1);
    const auto& map = Map::GetInstance();
    for (int i = static_cast<int>(kReversePath.size() - 1); i >= 0; --i) {
        const auto location = kReversePath.at(i).GetLocation();
        if (map.IsPlot(location)) path.push_back(map.GetPlotIndex(location));
    }
}

// Linux XP2 RVA 0x2bf9210
int Edge::AdvancePathToNextPlot() {
    if (!IsValid() || !m_bHasActiveRoute.get()) return -1;
    if (m_vMostRecentPath.get().empty() || m_iPathTraversalIndex.get() < 0) return -1;
    if (static_cast<unsigned>(m_iPathTraversalIndex.get()) == m_vMostRecentPath.get().size() - 1)
        m_bPathTraversalGoingForward = false;
    if (!m_iPathTraversalIndex.get()) m_bPathTraversalGoingForward = true;
    const int pathDelta = m_bPathTraversalGoingForward.get() ? 1 : -1;
    m_iPathTraversalIndex += pathDelta;
    return m_vMostRecentPath.get().at(m_iPathTraversalIndex.get());
}

// Linux XP2 RVA 0x2bf8150
void Edge::Write(Serialization::OStream& out) const {
    const int version = 3;
    out << version;
    out << m_iID;
    out << m_kMostRecentRoute;
    out << m_bHasActiveRoute;
    out << m_iRoutesStarted;
    out << m_iRoutesCompleted;
    out << m_vMostRecentPath;
    out << m_iPathTraversalIndex;
    out << m_bPathTraversalGoingForward;
    out << m_kFromVertex;
    out << m_kToVertex;
}

// Linux XP2 RVA 0x2bf9110
Edge& Edge::Assign(const Edge& rhs) {
    Serialization::HeapMemoryOStream<Platform::c_eMPoolGameCore, 0, 1024> out;
    rhs.Write(out);
    Serialization::MemoryIStream in;
    in.Open(out.GetBytes(), out.GetOffset());
    Read(in);
    return *this;
}

} // namespace GameCore::Trade

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Trade {
Edge::~Edge() = default;
}

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2bf7fe0
OStream& operator<<(OStream& stream, const GameCore::Trade::Graph& value) {
    stream << CurrentVersion;
    stream << value.m_iTotalEdgesCreated;
    stream << static_cast<int>(value.m_kOriginMap.size());

    for (auto outer = value.m_kOriginMap.begin(); outer != value.m_kOriginMap.end(); ++outer) {
        outer->first.Write(stream);
        stream << static_cast<int>(outer->second.size());
        for (auto edge = outer->second.begin(); edge != outer->second.end(); ++edge) {
            edge.key().Write(stream);
            edge.value()->Write(stream);
        }
    }
    return stream;
}

// Linux XP2 RVA 0x2bf8210
IStream& operator>>(IStream& stream, GameCore::Trade::Graph& value) {
    int version;
    stream >> version;
    stream >> value.m_iTotalEdgesCreated;

    int outerCount;
    stream >> outerCount;
    for (int i = 0; i < outerCount; ++i) {
        GameCore::Trade::Vertex origin;
        origin.Read(stream);
        auto* originEntry = value.m_kOriginMap.insert(origin).first.operator->();

        int edgeCount;
        stream >> edgeCount;
        for (int j = 0; j < edgeCount; ++j) {
            GameCore::Trade::Vertex destination;
            destination.Read(stream);

            GameCore::Trade::Edge* edge = value.m_kEdgeAlloc.Alloc();
            edge->Read(stream);
            edge->AttachAutoArchive();
            value.m_kEdgeMap.Set(edge->GetID(), edge);
            originEntry->second.Set(destination, edge);
            value.m_kDestinationMap.insert(destination).first->second.Set(origin, edge);
        }
    }
    return stream;
}

} // namespace Serialization

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf8680
PlayerTypes Vertex::GetPlayer() const {
    if (m_eType == VertexTypes::VERTEX_CITY || m_eType == VertexTypes::VERTEX_UNIT)
        return static_cast<PlayerTypes>(m_iData1);
    if (m_eType == VertexTypes::VERTEX_PLOT) {
        const auto* plot = Context::Globals::GetMap()->GetPlotAtHex(m_iData1, m_iData2);
        if (plot) return plot->GetOwner();
    }
    return PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2bf86d0
Player::CityID Vertex::AsCityID() const {
    return Player::CityID(static_cast<PlayerTypes>(m_iData1), m_iData2);
}

// Linux XP2 RVA 0x2bf86f0
Player::UnitID Vertex::AsUnitID() const {
    return Player::UnitID(static_cast<PlayerTypes>(m_iData1), m_iData2);
}

// Linux XP2 RVA 0x2bf8710
PlotCoord Vertex::AsPlotCoord() const {
    return PlotCoord(m_iData1, m_iData2);
}

// Linux XP2 RVA 0x2bf8730
bool Vertex::HasActiveTradingPost(PlayerTypes ePlayer) const {
    if (m_eType != VertexTypes::VERTEX_CITY) return false;
    const auto* city = City::CManager::GetCity(AsCityID());
    return city && city->GetTrade().HasActiveTradingPost(ePlayer);
}

// Linux XP2 RVA 0x2bf7f10
void Vertex::Write(::Serialization::OStream & saveTo) const {
    const int version = 1;
    saveTo << version;
    saveTo << static_cast<int>(m_eType);
    saveTo << m_iData1;
    saveTo << m_iData2;
}

// Linux XP2 RVA 0x2bf7f90
void Vertex::Read(::Serialization::IStream & loadFrom) {
    int version, type;
    loadFrom >> version;
    loadFrom >> type;
    m_eType = static_cast<VertexTypes>(type);
    loadFrom >> m_iData1;
    loadFrom >> m_iData2;
}

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2bfc9c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Trade::Vertex & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#ifdef _MSC_VER
namespace Types {

// Linux XP2 0x2c04380. Preserve the probe sequence, including empty slots.
// The graph owns the edges, so copies of the index share their edge pointers.
template<>
HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0>::HashMap(
    const HashMap& rhs) : BASE_TYPE(), m_fMaxLoadFactor(rhs.m_fMaxLoadFactor) {
    m_nCapacity = rhs.m_nCapacity;
    m_nElements = rhs.m_nElements;
    m_nMaxProbe = rhs.m_nMaxProbe;
    if (!m_nCapacity) return;
    const char* file = C6_SRC_TYPES("Types_HashTable.h");
    std::unique_ptr<INTERNAL_VALUE_T[]> values(new (Platform::GetMemBlockType(), file,
        1793, 51, 0) INTERNAL_VALUE_T[m_nCapacity]);
    m_pHashes = new (Platform::GetMemBlockType(), file, 1794, 51, 0) uint[m_nCapacity];
    m_pValues = values.release();
    for (uint j = 0; j < m_nCapacity; ++j) m_pHashes[j] = rhs.m_pHashes[j];
    for (uint j = 0; j < m_nCapacity; ++j) m_pValues[j] = rhs.m_pValues[j];
}

} // namespace Types
#endif

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf9740
Graph::Graph()
    : m_syncArchive(*this, AutoVariableString("Trade::Graph"), AutoVariable::GetSyncManager()),
      m_iTotalEdgesCreated(AutoVariableString("m_iTotalEdgesCreated"), m_syncArchive, 0, false),
      m_kEdgeAlloc(Platform::StaticHeapAllocator<51, 0>()),
      m_kEdgeMap(),
      m_kOriginMap(51, eastl::hash<Vertex>(), eastl::equal_to<Vertex>(), eastl::allocator("EASTL hash_map")),
      m_kDestinationMap(51, eastl::hash<Vertex>(), eastl::equal_to<Vertex>(), eastl::allocator("EASTL hash_map")),
      m_kJobs(),
      m_kJobList(0) {
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes(-1), 0, Player::ComponentID::GAME_TRADEGRAPH).GetBits());
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x2bf99a0
void Graph::Initialize() {
    Clear();
    m_kJobList = Platform::JobManager::CreateJobList();
}

// Linux XP2 RVA 0x2bf9aa0
void Graph::Uninitialize() {
    Clear();
    Platform::JobManager::FreeJobList(m_kJobList);
    m_kJobList = 0;
}

// Linux XP2 RVA 0x2bfa910
void Graph::IterateOutgoingRoutes(Player::CityID fromCity, const std::function<void (const Route &)> & fnCallback) const {
    auto it = m_kOriginMap.find(Vertex(fromCity));
    if (!(it != m_kOriginMap.end())) return;
    for (auto entry = it->second.begin(); entry != it->second.end(); ++entry) {
        const auto* edge = entry.value();
        if (edge->m_bHasActiveRoute.get() && it->first.m_eType == Vertex::VertexTypes::VERTEX_CITY &&
            entry.key().m_eType == Vertex::VertexTypes::VERTEX_CITY)
            fnCallback(edge->m_kMostRecentRoute.get());
    }
}

// Linux XP2 RVA 0x2bfaa70
void Graph::IterateIncomingRoutes(Player::CityID toCity, const std::function<void (const Route &)> & fnCallback) const {
    auto it = m_kDestinationMap.find(Vertex(toCity));
    if (!(it != m_kDestinationMap.end())) return;
    for (auto entry = it->second.begin(); entry != it->second.end(); ++entry) {
        const auto* edge = entry.value();
        if (edge->m_bHasActiveRoute.get() && it->first.m_eType == Vertex::VertexTypes::VERTEX_CITY &&
            entry.key().m_eType == Vertex::VertexTypes::VERTEX_CITY)
            fnCallback(edge->m_kMostRecentRoute.get());
    }
}

// Linux XP2 RVA 0x2bfabd0
int Graph::CountOutgoingRoutes(Player::CityID fromCity) const {
    return CountOutgoingRoutes(Vertex(fromCity));
}

// Linux XP2 RVA 0x2bfad00
int Graph::CountIncomingRoutes(Player::CityID toCity) const {
    return CountIncomingRoutes(Vertex(toCity));
}

// Linux XP2 RVA 0x2bfae30
FixedPoint Graph::CountOutgoingRoutesYield(Player::CityID fromCity, YieldTypes yield) const {
    return CountOutgoingRoutesYield(Vertex(fromCity), yield);
}

// Linux XP2 RVA 0x2bfafb0
FixedPoint Graph::CountIncomingRoutesYield(Player::CityID toCity, YieldTypes yield) const {
    return CountIncomingRoutesYield(Vertex(toCity), yield);
}

// Linux XP2 RVA 0x2bfb130
void Graph::UpdatePathsFromCity(Player::CityID fromCity) {
    UpdatePaths(Vertex(fromCity), fromCity.GetOwner());
}

// Linux XP2 RVA 0x2bfa340
uint64 Graph::GetPlotRouteConnectivity(PlotCoord kPlot) const {
    uint64 nConnectivityMask = 0;
    const Map::Instance * pkMap = Context::Globals::GetMap();
    int iMapWidth = pkMap->GetGridWidth();
    int iMapHeight = pkMap->GetGridHeight();
    bool bMapWrapX = pkMap->IsWrapX();
    bool bMapWrapY = pkMap->IsWrapY();
    int nPlotIndex = Context::Globals::GetMap()->GetPlotIndex(kPlot);

    for (Edge * pEdge : m_kEdgeMap) {
        const PlotIndexArray & path = pEdge->m_vMostRecentPath.get();
        for (uint iPlot = 0; iPlot < path.size(); ++iPlot) {
            if (path[iPlot] != nPlotIndex) continue;
            if (pEdge->m_iRoutesCompleted == 0) {
                if (!pEdge->m_bHasActiveRoute.get()) continue;
                if (pEdge->m_bPathTraversalGoingForward.get() &&
                    iPlot >= static_cast<uint>(pEdge->m_iPathTraversalIndex.get())) continue;
            }

            if (iPlot == 0 && path.size() != 1) {
                PlotCoord kNextCoord = pkMap->GetPlotXY(path[iPlot + 1]);
                const DirectionTypes eDirOut = pkMap->GetDirectionToPlot(kPlot, kNextCoord);
                nConnectivityMask |= static_cast<uint64>((static_cast<int>(eDirOut) + 1) & 7) << 60;
                if (pEdge->m_bHasActiveRoute.get()) nConnectivityMask |= uint64(1) << 63;
            } else if (iPlot == path.size() - 1 && path.size() != 1) {
                PlotCoord kNextCoord = pkMap->GetPlotXY(path[iPlot - 1]);
                const DirectionTypes eDirOut = pkMap->GetDirectionToPlot(kPlot, kNextCoord);
                nConnectivityMask |= static_cast<uint64>((static_cast<int>(eDirOut) + 1) & 7) << 60;
                if (pEdge->m_bHasActiveRoute.get()) nConnectivityMask |= uint64(1) << 63;
            } else {
                // XP2 assumes a matching path contains at least two plots.
                PlotCoord kPrevCoord = pkMap->GetPlotXY(path[iPlot - 1]);
                PlotCoord kNextCoord = pkMap->GetPlotXY(path[iPlot + 1]);
                DirectionTypes eDirIn = pkMap->GetDirectionToPlot(kPlot, kPrevCoord);
                DirectionTypes eDirOut = pkMap->GetDirectionToPlot(kPlot, kNextCoord);
                const bool bPrevAdjacent = Map::IsAdjacentPlotCoord(
                    kPrevCoord, kPlot, iMapWidth, iMapHeight, bMapWrapX, bMapWrapY);
                const bool bNextAdjacent = Map::IsAdjacentPlotCoord(
                    kPlot, kNextCoord, iMapWidth, iMapHeight, bMapWrapX, bMapWrapY);
                const Map::Route::Manager & kRouteManager = Map::Route::Manager::Get();

                if (!bPrevAdjacent) {
                    const Map::Route::Portal::Instance * pkFromPortal = kRouteManager.GetPortalAtPlot(kPrevCoord);
                    const Map::Route::Portal::Instance * pkToPortal = kRouteManager.GetPortalAtPlot(kPlot);
                    if (pkFromPortal && pkToPortal) {
                        const Map::Area::Instance * pkArea = kRouteManager.GetSharedArea(kPrevCoord, kPlot);
                        if (pkArea) {
                            const int srcplot = kRouteManager.GetSourcePlotInArea(pkArea, pkFromPortal->GetSourcePlots());
                            const PlotCoord kTunnelCoord = pkMap->GetPlotXY(srcplot);
                            eDirIn = pkMap->GetDirectionToPlot(kPlot, kTunnelCoord);
                        }
                    }
                }

                if (!bNextAdjacent) {
                    const Map::Route::Portal::Instance * pkFromPortal = kRouteManager.GetPortalAtPlot(kPlot);
                    if (pkFromPortal && kRouteManager.GetPortalAtPlot(kNextCoord)) {
                        const Map::Area::Instance * pkArea = kRouteManager.GetSharedArea(kPlot, kNextCoord);
                        if (pkArea) {
                            const int srcplot = kRouteManager.GetSourcePlotInArea(pkArea, pkFromPortal->GetSourcePlots());
                            const PlotCoord kTunnelCoord = pkMap->GetPlotXY(srcplot);
                            eDirOut = pkMap->GetDirectionToPlot(kPlot, kTunnelCoord);
                        }
                    }
                }

                if (eDirIn != eDirOut) {
                    const uint64 nFlag = pEdge->m_bHasActiveRoute.get() ? 1u : 3u;
                    const uint nDirInOffset = static_cast<uint>(eDirIn) * 10;
                    const uint nDirOutOffset = (static_cast<uint>(eDirOut) - (eDirIn < eDirOut)) * 2;
                    // With two distinct hex directions the offset is at most 58.
                    nConnectivityMask |= nFlag << (nDirInOffset + nDirOutOffset);
                }
            }
        }
    }
    return nConnectivityMask;
}

// Linux XP2 RVA 0x2bfb180
void Graph::UpdatePaths(Vertex fromVertex, PlayerTypes fromPlayer) {
    if (fromVertex.m_eType != Vertex::VertexTypes::VERTEX_CITY || fromPlayer == PlayerTypes::NO_PLAYER) return;

    Player::CityID kOriginCityID = fromVertex.AsCityID();
    const City::Instance *const pkOriginCity = City::CManager::GetCity(kOriginCityID);
    if (!pkOriginCity) return;

    Movement & kTradeMovement = Movement::Edit();
    uint uiPathFinderCount = kTradeMovement.GetMaxPathFinders();
    using WorkEntryArray = ::Types::Vector<PathfinderCachingJob::WorkEntry, ::Types::LinearAlloc::Default<1, 0>>;
    using WorkEntryInUseArray = ::Types::Vector<std::int64_t, ::Types::LinearAlloc::Default<1, 0>>;
    using PathfinderCachingJobVector = ::Types::Vector<PathfinderCachingJob, ::Types::LinearAlloc::Default<1, 0>>;
    WorkEntryArray aWorkEntries;
    WorkEntryInUseArray aAvailableEntries;
    PathfinderCachingJob kThisThreadJob;
    kThisThreadJob.Initialize(&aWorkEntries, &aAvailableEntries);

    for (Player::Instance *const pkDestinationPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
        if (pkDestinationPlayer) {
            for (const City::Instance & kDestinationCity : pkDestinationPlayer->GetCities().GetList()) {
                const Player::CityID kDestinationCityID = kDestinationCity.GetComponentID();
                if (kOriginCityID != kDestinationCityID) {
                    Edge * pkEdge = EditEdge(kOriginCityID, kDestinationCityID);
                    if (!pkEdge) {
                        pkEdge = AddEdge(kOriginCityID, kDestinationCityID);
                        if (!pkEdge) continue;
                    }
                    if (!pkEdge->m_bHasActiveRoute.get()) {
                        PathfinderCachingJob::WorkEntry kEntry;
                        kEntry.m_eOriginPlayer = fromPlayer;
                        kEntry.m_kOrigin = pkOriginCity->GetLocation();
                        kEntry.m_kDestination = kDestinationCity.GetLocation();
                        kEntry.m_pkEdge = pkEdge;
                        if (uiPathFinderCount == 1) {
                            MovementPathFinder * pkPathfinder = kTradeMovement.AcquirePathFinder();
                            if (pkPathfinder) {
                                kThisThreadJob.Execute(pkPathfinder, kEntry);
                                pkPathfinder->ReleaseLock();
                            }
                        } else {
                            aWorkEntries.push_back(kEntry);
                        }
                    }
                }
            }
        }
    }

    const uint uiWorkSize = aWorkEntries.size();
    if (!uiWorkSize) return;
    if (uiWorkSize > 1) {
        aAvailableEntries.resize(uiWorkSize, 0L);
        PathfinderCachingJobVector aJobs;
        const uint uiJobCount = std::min(uiPathFinderCount - 1, uiWorkSize - 1);
        aJobs.resize(uiJobCount);
        for (auto & kJob : aJobs) kJob.Initialize(&aWorkEntries, &aAvailableEntries);
        for (auto & kJob : aJobs) SubmitJob(kJob, "Trade Graph Update");
        RunJobs();
        kThisThreadJob.Execute(0);
        WaitForJobs();
    } else {
        MovementPathFinder * pkPathfinder = kTradeMovement.AcquirePathFinder();
        if (pkPathfinder && aAvailableEntries.size()) {
            (void)aAvailableEntries[0];
            kThisThreadJob.Execute(0);
            pkPathfinder->ReleaseLock();
        }
    }
}

// Linux XP2 RVA 0x2bfb680
void Graph::AddRouteToCity(Player::CityID fromCity, Player::CityID toCity, const Route & tradeRoute) {
    AddRoute(Vertex(fromCity), Vertex(toCity), tradeRoute);
}

// Linux XP2 RVA 0x2bfb740
bool Graph::HasRouteToCity(Player::CityID fromCity, Player::CityID toCity) const {
    return HasRoute(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfb7c0
bool Graph::HasRouteToCity(Player::CityID fromCity, Player::CityID toCity, Player::UnitID traderUnit) const {
    return HasRoute(Vertex(fromCity), Vertex(toCity), traderUnit);
}

// Linux XP2 RVA 0x2bfb890
Route * Graph::EditRoute(Player::CityID fromCity, Player::CityID toCity) {
    return EditRoute(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfb930
const Route * Graph::GetRoute(Player::CityID fromCity, Player::CityID toCity) const {
    return GetRoute(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfbaf0
void Graph::AddPathToCity(Player::CityID fromCity, Player::CityID toCity, const PlotIndexArray & pathPlots) {
    AddPath(Vertex(fromCity), Vertex(toCity), pathPlots);
}

// Linux XP2 RVA 0x2bfbbe0
const PlotIndexArray * Graph::GetPathToCity(Player::CityID fromCity, Player::CityID toCity) const {
    return GetPath(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfbc80
FAutoArchive * Graph::CreateEdge(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    Edge edge;
    edge.GetAutoArchive().load(archiveData);
    const Vertex originVertex = edge.m_kFromVertex.get();
    const Vertex destinationVertex = edge.m_kToVertex.get();
    InnerMap & innerOriginMap = m_kOriginMap[originVertex];
    InnerMap & innerDestMap = m_kDestinationMap[destinationVertex];
    innerOriginMap.Find(destinationVertex);
    innerDestMap.Find(originVertex);
    Edge * pEdge = m_kEdgeAlloc.Alloc();
    pEdge->Assign(edge);
    innerOriginMap.Set(destinationVertex, pEdge);
    innerDestMap.Set(originVertex, pEdge);
    m_kEdgeMap.Set(pEdge->GetID(), pEdge);
    (void)archiveHeader;
    return &pEdge->GetAutoArchive();
}

// Linux XP2 RVA 0x2bfc1d0
const Edge * Graph::GetEdge(Player::CityID fromCity, Player::CityID toCity) const {
    return GetEdge(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfc2d0
Edge * Graph::EditEdge(Player::CityID fromCity, Player::CityID toCity) {
    return EditEdge(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bf99c0
void Graph::Clear() {
    for (auto* edge : m_kEdgeMap) m_kEdgeAlloc.Free(edge);
    m_kEdgeMap.Clear();
    m_kOriginMap.clear();
    m_kDestinationMap.clear();
    m_iTotalEdgesCreated = 0;
}

// Linux XP2 RVA 0x2bfbdc0
bool Graph::DestroyEdge(FAutoArchiveHeader & destroyArchive) {
    return RemoveEdgeByID(Player::ComponentID(destroyArchive.GetID()).GetID());
}

// Linux XP2 RVA 0x2bfbec0
void Graph::EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase) {
    FAutoVariable<Vertex, Edge> * autoVariable = static_cast<FAutoVariable<Vertex, Edge> *>(desyncedVariableBase);
    Player::ComponentID edgeCompID(autoVariable->GetOwnerID());
    m_kOriginMap.clear();
    m_kDestinationMap.clear();
    for (auto * pEdge : m_kEdgeMap) {
        m_kOriginMap[pEdge->m_kFromVertex.get()].Set(pEdge->m_kToVertex.get(), pEdge);
        m_kDestinationMap[pEdge->m_kToVertex.get()].Set(pEdge->m_kFromVertex.get(), pEdge);
    }

    std::uint64_t globalTimestampEnable = 1;
    std::uint64_t globalDisplayAssertEnable = 1;
    char szTmp[0x117];
    const uint uiMaxBufferSize = 0x117;
    Platform::DateTime time;
    Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
    if (globalTimestampEnable) {
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
        const uint uiLen = Platform::vscprintf_dargs(
            "EdgeVertexesChanged couldn't find edge (%llu)\r\n", edgeCompID.GetBits());
        const uint uiTimestampLength = Platform::snprintf(
            szTmp, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year,
            time.Month, time.Day, time.Hour, time.Minute, time.Second);
        const uint uiFullLength = uiLen + uiTimestampLength;
        if (uiFullLength >= 0x118) {
            const uint uiTotalLength = uiFullLength + 1;
            const std::uint64_t bufferSize = uiTotalLength;
            char * szHeapTmp = static_cast<char *>(Platform::Malloc(
                bufferSize, C6_SRC_XP2_COMMON("Trade_Graph.cpp"),
                0x3e3, 3, 0));
            char * szHeapTmp2 = static_cast<char *>(Platform::Malloc(
                bufferSize, C6_SRC_XP2_COMMON("Trade_Graph.cpp"),
                0x3e3, 3, 0));
            Platform::memset(szHeapTmp, 0, bufferSize);
            Platform::memset(szHeapTmp2, 0, bufferSize);
            Platform::snprintf(szHeapTmp, uiFullLength,
                               "EdgeVertexesChanged couldn't find edge (%llu)\r\n", edgeCompID.GetBits());
            Platform::strncat(szHeapTmp2, szTmp, uiFullLength);
            Platform::strncat(szHeapTmp2, szHeapTmp, uiFullLength);
            Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiFullLength);
            Platform::Free(szHeapTmp);
            Platform::Free(szHeapTmp2);
        } else {
            char szTmp2[0x100];
            Platform::snprintf(szTmp2, sizeof(szTmp2),
                               "EdgeVertexesChanged couldn't find edge (%llu)\r\n", edgeCompID.GetBits());
            Platform::strncat(szTmp, szTmp2, uiMaxBufferSize - uiTimestampLength);
            Platform::LogEvent(L"net_message_debug.log", szTmp, uiFullLength);
        }
    } else {
        const int uiLen = Platform::snprintf(
            szTmp, uiMaxBufferSize,
            "EdgeVertexesChanged couldn't find edge (%llu)\r\n", edgeCompID.GetBits());
        Platform::LogEvent(L"net_message_debug.log", szTmp, static_cast<uint>(uiLen));
    }
}

// Linux XP2 RVA 0x2bfc240
const Edge * Graph::GetEdge(Vertex fromVertex, Vertex toVertex) const {
    auto it = m_kOriginMap.find(fromVertex);
    if (it != m_kOriginMap.end()) {
        Edge* edge = nullptr;
        it->second.Find(toVertex, &edge);
        return edge;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2bfb700
void Graph::AddRoute(Vertex fromVertex, Vertex toVertex, const Route & tradeRoute) {
    auto* edge = EditEdge(fromVertex, toVertex);
    if (edge && !edge->m_vMostRecentPath.get().empty()) edge->AddNewRoute(tradeRoute);
}

// Linux XP2 RVA 0x2bfb900
Route * Graph::EditRoute(Vertex fromVertex, Vertex toVertex) {
    auto* edge = EditEdge(fromVertex, toVertex);
    return edge && edge->m_bHasActiveRoute.get() ? &edge->m_kMostRecentRoute.edit() : nullptr;
}

// Linux XP2 RVA 0x2bfb9a0
const Route * Graph::GetRoute(Vertex fromVertex, Vertex toVertex) const {
    const auto* edge = GetEdge(fromVertex, toVertex);
    return edge && edge->m_bHasActiveRoute.get() ? &edge->m_kMostRecentRoute.get() : nullptr;
}

// Linux XP2 RVA 0x2bfb7b0
bool Graph::HasRoute(Vertex fromVertex, Vertex toVertex) const {
    return GetRoute(fromVertex, toVertex) != nullptr;
}

// Linux XP2 RVA 0x2bfb850
bool Graph::HasRoute(Vertex fromVertex, Vertex toVertex, Player::UnitID traderUnit) const {
    const auto* route = GetRoute(fromVertex, toVertex);
    if (route && route->GetTraderUnit() == traderUnit) return true;
    return false;
}

// Linux XP2 RVA 0x2bfba40
int Graph::CountRouteStarts(Vertex fromVertex, Vertex toVertex) const {
    const auto* edge = GetEdge(fromVertex, toVertex);
    return edge ? edge->m_iRoutesStarted.get() : 0;
}

// Linux XP2 RVA 0x2bfbad0
int Graph::CountRouteCompletions(Vertex fromVertex, Vertex toVertex) const {
    const auto* edge = GetEdge(fromVertex, toVertex);
    return edge ? edge->m_iRoutesCompleted.get() : 0;
}

// Linux XP2 RVA 0x2bfbb70
void Graph::AddPath(Vertex fromVertex, Vertex toVertex, const PlotIndexArray & pathPlots) {
    auto* edge = EditEdge(fromVertex, toVertex);
    if (!edge) edge = AddEdge(fromVertex, toVertex);
    if (edge) edge->AddNewPath(pathPlots);
}

// Linux XP2 RVA 0x2bfbc50
const PlotIndexArray * Graph::GetPath(Vertex fromVertex, Vertex toVertex) const {
    const auto* edge = GetEdge(fromVertex, toVertex);
    if (!edge || edge->m_vMostRecentPath.get().empty()) return nullptr;
    return &edge->m_vMostRecentPath.get();
}

// Linux XP2 RVA 0x2bfc680
bool Graph::HasPath(Vertex fromVertex, Vertex toVertex) const {
    return GetPath(fromVertex, toVertex) != nullptr;
}

// Linux XP2 RVA 0x2bfa860
void Graph::IterateRoutes(const std::function<void (const Route &)> & fnCallback) const {
    for (const auto* edge : m_kEdgeMap)
        if (edge->m_bHasActiveRoute.get()) fnCallback(edge->m_kMostRecentRoute.get());
}

// Linux XP2 RVA 0x2bfa270
bool Graph::HasActiveRoute(int plotIndex) const {
    for (const auto* edge : m_kEdgeMap) {
        if (!edge->m_bHasActiveRoute.get()) continue;
        const auto& path = edge->m_vMostRecentPath.get();
        for (auto index = path.begin(); index != path.end(); ++index)
            if (*index == plotIndex) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bfac10
int Graph::CountOutgoingRoutes(Vertex fromVertex) const {
    int total(0);
    auto it = m_kOriginMap.find(fromVertex);
    if (it != m_kOriginMap.end()) {
        for (const auto* edge : it->second)
            if (edge->m_bHasActiveRoute.get()) ++total;
    }
    return total;
}

// Linux XP2 RVA 0x2bfae90
FixedPoint Graph::CountOutgoingRoutesYield(Vertex fromVertex, YieldTypes yield) const {
    FixedPoint total(0);
    auto it = m_kOriginMap.find(fromVertex);
    if (it != m_kOriginMap.end()) {
        for (const auto* edge : it->second)
            if (edge->m_bHasActiveRoute.get()) total += edge->m_kMostRecentRoute.get().GetOriginYieldAmount(yield);
    }
    return total;
}

// Linux XP2 RVA 0x2bfad40
int Graph::CountIncomingRoutes(Vertex toVertex) const {
    int total(0);
    auto it = m_kDestinationMap.find(toVertex);
    if (it != m_kDestinationMap.end()) {
        for (const auto* edge : it->second)
            if (edge->m_bHasActiveRoute.get()) ++total;
    }
    return total;
}

// Linux XP2 RVA 0x2bfb010
FixedPoint Graph::CountIncomingRoutesYield(Vertex toVertex, YieldTypes yield) const {
    FixedPoint total(0);
    auto it = m_kDestinationMap.find(toVertex);
    if (it != m_kDestinationMap.end()) {
        for (const auto* edge : it->second)
            if (edge->m_bHasActiveRoute.get()) total += edge->m_kMostRecentRoute.get().GetDestinationYieldAmount(yield);
    }
    return total;
}

// Linux XP2 RVA 0x2bfc610
void Graph::SubmitJob(Platform::Job & job, const char * pszJobName) {
    const Platform::JobListHandle jobList = m_kJobList;
    Platform::JobSet * pkJobSet = &m_kJobs;
    Platform::JobID jobID(pszJobName, 31);
    Platform::JobManager::PushJobOntoList(jobList, &job, pkJobSet, jobID);
}

// Linux XP2 RVA 0x2bfc660
void Graph::RunJobs() {
    Platform::JobManager::SpawnList(m_kJobList);
}

// Linux XP2 RVA 0x2bfc440
Edge * Graph::AddEdge(Vertex fromVertex, Vertex toVertex) {
    if (GetEdge(fromVertex, toVertex)) return nullptr;
    auto* edge = m_kEdgeAlloc.Alloc();
    edge->Initialize(++m_iTotalEdgesCreated - 1, fromVertex, toVertex);
    m_kEdgeMap.Set(edge->GetID(), edge);
    auto origin = m_kOriginMap.find(fromVertex);
    if (origin == m_kOriginMap.end()) origin = m_kOriginMap.insert(fromVertex).first;
    origin->second.Set(toVertex, edge);
    auto destination = m_kDestinationMap.find(toVertex);
    if (destination == m_kDestinationMap.end()) destination = m_kDestinationMap.insert(toVertex).first;
    destination->second.Set(fromVertex, edge);
    return edge;
}

// Linux XP2 RVA 0x2bfbe00
bool Graph::RemoveEdgeByID(int iID) {
    Edge* edge = nullptr;
    if (!m_kEdgeMap.Find(iID, &edge)) return false;
    m_kOriginMap[edge->m_kFromVertex.get()].Erase(edge->m_kToVertex.get());
    m_kDestinationMap[edge->m_kToVertex.get()].Erase(edge->m_kFromVertex.get());
    m_kEdgeMap.Erase(edge->GetID());
    m_kEdgeAlloc.Free(edge);
    return true;
}

// Linux XP2 RVA 0x2bf9ad0
void Graph::RemoveRouteByCityPair(Player::CityID fromCity, Player::CityID toCity, CityRouteInfo & removedRoute) {
    auto it = m_kOriginMap.find(Vertex(fromCity));
    if ((it != m_kOriginMap.end())) {
        Vertex destination(toCity);
        Edge* edge = nullptr;
        if (!it->second.Find(destination, &edge) || !edge->m_bHasActiveRoute.get()) return;
        if (it->first.m_eType != Vertex::VertexTypes::VERTEX_CITY ||
            destination.m_eType != Vertex::VertexTypes::VERTEX_CITY) return;
        removedRoute.m_kRoute = edge->m_kMostRecentRoute.get();
        removedRoute.m_kOriginCity = it->first.AsCityID();
        removedRoute.m_kDestinationCity = destination.AsCityID();
        edge->RemoveCurrentRoute();
    }
}

// Linux XP2 RVA 0x2bf9dc0
void Graph::RemoveRouteByUnit(Player::UnitID unit, CityRouteInfo & removedRoute) {
    for (auto* edge : m_kEdgeMap) {
        if (!edge->m_bHasActiveRoute.get() || !(edge->m_kMostRecentRoute.get().GetTraderUnit() == unit)) continue;
        const auto& from = edge->m_kFromVertex.get();
        const auto& to = edge->m_kToVertex.get();
        if (from.m_eType != Vertex::VertexTypes::VERTEX_CITY || to.m_eType != Vertex::VertexTypes::VERTEX_CITY) return;
        removedRoute.m_kRoute = edge->m_kMostRecentRoute.get();
        removedRoute.m_kOriginCity = from.AsCityID();
        removedRoute.m_kDestinationCity = to.AsCityID();
        edge->RemoveCurrentRoute();
        return;
    }
}

// Linux XP2 RVA 0x2bf9c20
void Graph::RemoveRoutesByPlayerPair(PlayerTypes fromPlayer, PlayerTypes toPlayer, CityRouteInfoArray & removedRoutes) {
    for (auto* edge : m_kEdgeMap) {
        const auto& from = edge->m_kFromVertex.get();
        const auto& to = edge->m_kToVertex.get();
        if (from.GetPlayer() != fromPlayer || to.GetPlayer() != toPlayer) continue;
        if (!edge->m_bHasActiveRoute.get() || from.m_eType != Vertex::VertexTypes::VERTEX_CITY ||
            to.m_eType != Vertex::VertexTypes::VERTEX_CITY) continue;
        CityRouteInfo removed;
        removed.m_kRoute = edge->m_kMostRecentRoute.get();
        removed.m_kOriginCity = from.AsCityID();
        removed.m_kDestinationCity = to.AsCityID();
        removedRoutes.push_back(removed);
        edge->RemoveCurrentRoute();
    }
}

// Linux XP2 RVA 0x2bf9f00
void Graph::RemoveRoutesByCity(Player::CityID city, CityRouteInfoArray & removedRoutes) {
    for (auto* edge : m_kEdgeMap) {
        if (edge->m_bHasActiveRoute.get()) {
            const auto& from = edge->m_kFromVertex.get();
            const auto& to = edge->m_kToVertex.get();
            if (from.m_eType == Vertex::VertexTypes::VERTEX_CITY &&
                to.m_eType == Vertex::VertexTypes::VERTEX_CITY &&
                (from.AsCityID() == city || to.AsCityID() == city)) {
                CityRouteInfo removed;
                removed.m_kRoute = edge->m_kMostRecentRoute.get();
                removed.m_kOriginCity = from.AsCityID();
                removed.m_kDestinationCity = to.AsCityID();
                removedRoutes.push_back(removed);
                edge->RemoveCurrentRoute();
            }
        }
    }
}

// Linux XP2 RVA 0x2bfa0c0
void Graph::RemoveRoutesByPlayer(PlayerTypes player, CityRouteInfoArray & removedRoutes) {
    for (auto* edge : m_kEdgeMap) {
        if (!edge->m_bHasActiveRoute.get()) continue;
        const auto& from = edge->m_kFromVertex.get();
        const auto& to = edge->m_kToVertex.get();
        if (from.m_eType != Vertex::VertexTypes::VERTEX_CITY ||
            to.m_eType != Vertex::VertexTypes::VERTEX_CITY) continue;
        if (from.GetPlayer() != player && to.GetPlayer() != player) continue;
        CityRouteInfo removed;
        removed.m_kRoute = edge->m_kMostRecentRoute.get();
        removed.m_kOriginCity = from.AsCityID();
        removed.m_kDestinationCity = to.AsCityID();
        removedRoutes.push_back(removed);
        edge->RemoveCurrentRoute();
    }
}

// Linux XP2 RVA 0x2bfc690
bool Graph::Validate() const {
    if (m_kEdgeMap.size() != m_kEdgeAlloc.size()) return false;
    for (auto* edge : m_kEdgeMap) {
        Edge* found = nullptr;
        m_kEdgeMap.Find(edge->GetID(), &found);
        if (found != edge) return false;
        auto origin = m_kOriginMap.find(edge->m_kFromVertex.get());
        if (!(origin != m_kOriginMap.end())) return false;
        origin->second.Find(edge->m_kToVertex.get(), &found);
        if (found != edge) return false;
        auto destination = m_kDestinationMap.find(edge->m_kToVertex.get());
        if (!(destination != m_kDestinationMap.end())) return false;
        destination->second.Find(edge->m_kFromVertex.get(), &found);
        if (found != edge) return false;
    }
    unsigned origins = 0;
    for (const auto& entry : m_kOriginMap) origins += entry.second.size();
    if (origins != m_kEdgeMap.size()) return false;
    unsigned destinations = 0;
    for (const auto& entry : m_kDestinationMap) destinations += entry.second.size();
    return destinations == m_kEdgeMap.size();
}

Graph::~Graph() = default;
}

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf9630
void PathfinderCachingJob::Execute(const uint32 threadID) {
    MovementPathFinder * pkPathfinder = Movement::Edit().AcquirePathFinder();
    if (pkPathfinder) {
        const unsigned int uiCount = m_pkWorkInUseEntries->size();
        for (std::uint64_t i = 0; i < uiCount; ++i) {
            if (Platform::CompareExchange(
                    reinterpret_cast<volatile int *>(&m_pkWorkInUseEntries->at(i)), 1, 0) == 0)
                Execute(pkPathfinder, m_pkWorkEntries->at(i));
        }
        pkPathfinder->ReleaseLock();
    }
    (void)threadID;
}

} // namespace GameCore::Trade

// Trade routes keep their graph in these tables.
template struct Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0>;
template struct Types::HashTable_Base<Types::_HashMapValueType<GameCore::Trade::Vertex, GameCore::Trade::Edge*>>;
template struct Types::HashTableView<Types::_HashMapValueType<GameCore::Trade::Vertex, GameCore::Trade::Edge*>>;
template class Types::ConstHashTableForwardIterator<Types::_HashMapValueType<GameCore::Trade::Vertex, GameCore::Trade::Edge*>>;

template struct Types::HashTable<GameCore::Trade::Edge*, 51, 0>;
template struct Types::HashTable_Base<GameCore::Trade::Edge*>;
template struct Types::HashTableView<GameCore::Trade::Edge*>;
template class Types::HashTableForwardIterator<GameCore::Trade::Edge*>;
template class Types::ConstHashTableForwardIterator<GameCore::Trade::Edge*>;

template struct Types::HashTable<unsigned char, 1, 0>;
template struct Types::HashTable_Base<unsigned char>;

// Script names are looked up in this table.
template class Types::ConstHashTableForwardIterator<unsigned char>;

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Reconstruction/inc/GameEffects/Serialization/Functions.hpp"

namespace Serialization {

// Linux XP2 RVA 0x2bf7ef0
::Serialization::OStream & operator<<(::Serialization::OStream & out, const GameCore::Trade::Vertex & vertex) {
    vertex.Write(out);
    return out;
}

// Linux XP2 RVA 0x2bf7f70
::Serialization::IStream & operator>>(::Serialization::IStream & in, GameCore::Trade::Vertex & vertex) {
    vertex.Read(in);
    return in;
}

} // namespace Serialization

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf84e0
void Edge::AttachAutoArchive() {
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes::NO_PLAYER, m_iID.get(), Player::ComponentID::GAME_TRADEEDGE).GetBits());
}

// Linux XP2 RVA 0x2bf8530
bool Vertex::IsValid() const {
    return m_eType != VertexTypes::NO_VERTEX;
}

// Linux XP2 RVA 0x2bf8540
size_t Vertex::GetHash() const {
    auto packed = (static_cast<uint64_t>(m_eType) << 48) |
                  (static_cast<uint64_t>(m_iData1) << 32) | static_cast<uint64_t>(m_iData2);
    return std::MSVC2012::Detail::_Bitwise_hash<std::uint64_t>{}(packed);
}

// Linux XP2 RVA 0x2bf8580
AutoVariableString Vertex::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eType = %i, m_iData1 = %i, m_iData2 = %i", static_cast<int>(m_eType), m_iData1, m_iData2);
    return text;
}

// Linux XP2 RVA 0x2bf91c0
bool Edge::IsValid() const {
    return m_iID != -1 && m_kFromVertex.get().IsValid() && m_kToVertex.get().IsValid();
}

// Linux XP2 RVA 0x2bf9460
void Edge::AddNewPath(const PlotIndexArray & pathPlots) {
    m_vMostRecentPath.edit().clear();
    m_vMostRecentPath = pathPlots;
}

// Linux XP2 RVA 0x2bf9570
FAutoArchive & Edge::GetAutoArchive() { return m_syncArchive; }

// Linux XP2 RVA 0x2bf9620
void PathfinderCachingJob::Initialize(PathfinderCachingJob::WorkEntryArray * pkWorkEntries, PathfinderCachingJob::WorkEntryInUseArray * pkInUseEntries) {
    m_pkWorkEntries = pkWorkEntries;
    m_pkWorkInUseEntries = pkInUseEntries;
}

// Linux XP2 RVA 0x2bfb9d0
int Graph::CountRouteToCityStarts(Player::CityID fromCity, Player::CityID toCity) const {
    return CountRouteStarts(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfba60
int Graph::CountRouteToCityCompletions(Player::CityID fromCity, Player::CityID toCity) const {
    return CountRouteCompletions(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfc670
void Graph::WaitForJobs() {
    m_kJobs.Wait(nullptr, 0);
}

} // namespace GameCore::Trade
