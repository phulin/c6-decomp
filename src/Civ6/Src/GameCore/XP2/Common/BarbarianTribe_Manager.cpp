#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribe.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorEraseRange.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include <algorithm>
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Reconstruction/src/ASL/StdLib/Lower_bound.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/MemberDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsFinalDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Disasters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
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
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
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
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribe.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2.auto.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/PlayerAllowances.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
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
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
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
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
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
#include "Reconstruction/auto/Platform/Functions.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x282d290
OStream& operator<<(OStream& stream, const GameCore::Barbarian::CampLocation& value) {
    const int version = 1;
    stream << version;
    stream << value.GetPlotIndex();
    return stream;
}

// Linux XP2 RVA 0x282d2d0
IStream& operator>>(IStream& stream, GameCore::Barbarian::CampLocation& value) {
    int version;
    stream >> version;
    int index;
    stream >> index;
    value.SetPlotIndex(index);
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"

namespace Serialization {

// Linux XP2 RVA 0x282d310
OStream& operator<<(OStream& stream, const GameCore::Barbarian::Manager& value) {
    const int version = 5;
    stream << version;
    const int playerId = value.m_player ? static_cast<int>(value.m_player->GetID()) : -1;
    stream << playerId;
    stream << value.m_desiredCamps;
    stream << value.m_numCamps;
    stream << value.m_totalCampsPlaced;
    EnumToStream(stream, value.m_priority.get());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_campImprovement.get()),
                     GameCore::Definitions::GetImprovementDefinitions());
    stream << value.m_managingCampsDirectly;
    stream << value.m_allowedRaidOnPlayerTurn;
    stream << value.m_tribes;
    stream << value.m_aCampLocations;
    stream << value.m_kClansManager;
    return stream;
}

// Linux XP2 RVA 0x282d410
IStream& operator>>(IStream& stream, GameCore::Barbarian::Manager& value) {
    int version;
    stream >> version;
    int playerId;
    stream >> playerId;
    if (playerId != -1) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(
            static_cast<GameCore::PlayerTypes>(playerId));
    }
    stream >> value.m_desiredCamps;
    stream >> value.m_numCamps;
    stream >> value.m_totalCampsPlaced;
    EnumFromStream(stream, value.m_priority.edit());
    value.m_campImprovement = static_cast<GameCore::ImprovementTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetImprovementDefinitions()));
    ReadVersioned(stream, value.m_managingCampsDirectly, version, 2, false);
    value.m_allowedRaidOnPlayerTurn.edit().assign(64, 0);
    ReadVersioned(stream, value.m_allowedRaidOnPlayerTurn, version, 3,
                  value.m_allowedRaidOnPlayerTurn);
    stream >> value.m_tribes;
    ReadVersioned(stream, value.m_aCampLocations, version, 4, value.m_aCampLocations);
    ReadVersioned(stream, value.m_kClansManager, version, 5, value.m_kClansManager);
    if (value.m_player) {
        value.InitializeSignals();
        value.InitializeCampEvaluators();
    }
    return stream;
}

} // namespace Serialization

namespace GameCore::Barbarian {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID;

// Linux XP2 RVA 0x282ddc0
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("BarbarianTribe_Manager.cpp"),
        0x8e, 0x33, 0) Manager();
}

// Linux XP2 RVA 0x282de30
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("Barbarian:Manager"), AutoVariable::GetSyncManager()),
      m_player(nullptr),
      m_desiredCamps(AutoVariableString("m_desiredCamps"), m_syncArchive, 0u, false),
      m_numCamps(AutoVariableString("m_numCamps"), m_syncArchive, 0u, false),
      m_totalCampsPlaced(AutoVariableString("m_totalCampsPlaced"), m_syncArchive, 0u, false),
      m_priority(AutoVariableString("m_priority"), m_syncArchive, AI::Control::ControlPriority(4), false),
      m_campImprovement(AutoVariableString("m_campImprovement"), m_syncArchive, ImprovementTypes(-1), false),
      m_defenderTypes(AutoVariableString("m_defenderTypes"), m_syncArchive),
      m_managingCampsDirectly(AutoVariableString("m_managingCampsDirectly"), m_syncArchive, false, false),
      m_tribes(AutoVariableString("m_tribes"), m_syncArchive),
      m_allowedRaidOnPlayerTurn(AutoVariableString("m_allowedRaidOnPlayerTurn"), m_syncArchive),
      m_aCampLocations(AutoVariableString("m_aCampLocations"), m_syncArchive),
      m_kClansManager(AutoVariableString("m_kClansManager"), m_syncArchive),
      m_campEvaluators(),
      m_behaviorTreeHandle(),
      m_campLocationHandle(),
      m_combatOccurredHandle(),
      m_gameStartedHandle(),
      m_improvementCreatedHandle(),
      m_improvementDestroyedHandle(),
      m_plotVisibilityHandle(),
      m_turnActivatedHandle(),
      m_pillageHandle() {}

// Linux XP2 RVA 0x282e610
void Manager::Initialize(Game::IInstance* pkParent) {
    m_pkParent = pkParent;
    m_kClansManager.edit().Initialize(this);

    ::String::Basic logHeader(
        "Turn, Num Camps, Desired Camps, Added This Turn, Land Plots, No Visibility, Tribes");
    Context::Globals::GetLogging()->SetLogFileName(0xde69960a, L"Barbarians.csv", 0, logHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0xde69960a, true);
    logHeader = "Turn, TribeIndex, Unit Spawned";
    Context::Globals::GetLogging()->SetLogFileName(0x94da6ae3, L"Barbarians_Units.csv", 0,
        logHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x94da6ae3, true);
}

// Linux XP2 RVA 0x282e4b0
void Manager::InitializePlayer(Player::Instance* pkBarbarianPlayer) {
    if (!pkBarbarianPlayer->IsBarbarian()) return;

    m_player = pkBarbarianPlayer;
    m_totalCampsPlaced = 0u;
    m_allowedRaidOnPlayerTurn.edit().assign(64, 0);

    for (auto* const& improvement : Definitions::GetImprovementDefinitions()) {
        if (improvement->IsBarbarianCamp())
            m_campImprovement = ImprovementTypes(improvement->GetCollectionIndex());
    }

    m_desiredCamps = Player::Manager::GetInstance().GetAliveMajorsCount() *
        Context::Globals::GetParameters()->BARBARIAN_CAMP_MAX_PER_MAJOR_CIV();
    if (m_player->GetConfiguration().GetAgendaTypeID() ==
        static_cast<AgendaTypes>(Utilities::MakeHash("NO_BARBARIAN_TRIBES")))
        m_desiredCamps = 0u;
    InitializeSignals();
}

// Linux XP2 RVA 0x282efc0
void Manager::OnCombatOccurred(const Combat::Results& combat) {
    auto* attacker = combat.GetUnit(Combat::MEMBER_ATTACKER);
    auto* defender = combat.GetUnit(Combat::MEMBER_DEFENDER);
    if (!attacker || !defender) return;

    if (attacker->GetOwner() != m_player->GetID() &&
        defender->GetOwner() != m_player->GetID()) return;

    if (defender->IsDead()) {
        if (attacker->GetOwner() == m_player->GetID()) {
            if (attacker->GetBarbarianTribeIndex() != -1)
                m_tribes.edit()[attacker->GetBarbarianTribeIndex()].OnUnitDied(defender);
        } else if (defender->GetBarbarianTribeIndex() != -1) {
            m_tribes.edit()[defender->GetBarbarianTribeIndex()].OnUnitDied(defender);
        }
    } else if (attacker->IsDead()) {
        if (attacker->GetOwner() == m_player->GetID()) {
            if (attacker->GetBarbarianTribeIndex() != -1)
                m_tribes.edit()[attacker->GetBarbarianTribeIndex()].OnUnitDied(attacker);
        } else if (defender->GetBarbarianTribeIndex() != -1) {
            m_tribes.edit()[defender->GetBarbarianTribeIndex()].OnUnitDied(attacker);
        }
    }
}

// Linux XP2 RVA 0x282dae0
void Manager::InitializeCampEvaluators() {
    const auto* map = Context::Globals::GetMap();
    const auto& regions = map->GetRegions();
    m_campEvaluators.reserve(regions.GetCount());
    for (const auto& region : regions) {
        const auto* area = map->GetAreas().Get(region.GetArea());
        if (region.GetPlotCount() > 10 || (area && area->GetPlotCount() > 10)) {
            m_campEvaluators.push_back();
            m_campEvaluators.back().Initialize(m_player->GetID(), region.GetID(),
                // Linux XP2 RVA 0x28317f0
                [this](const Map::Plot::Instance* plot, CampLocationEvaluation& eval, int&) {
                    return EvaluateCampLocation(plot, eval);
                }, nullptr);
        }
    }
}

// Linux XP2 RVA 0x282dd00
const Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x282dd20
Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x282dd40
void Manager::RegisterComponent(const char * pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x282e950
BarbarianNameTypes Manager::GetTribeType(int tribe) const {
    if (tribe < 0 || tribe >= int(m_tribes.get().size())) return BarbarianNameTypes(-1);
    return m_tribes.get()[tribe].m_tribeName;
}

// Linux XP2 RVA 0x282ef30
PlotCoord Manager::GetCampForTribe(PlayerTypes player, int tribeIndex) {
    if (player != m_player->GetID() || tribeIndex < 0 || tribeIndex >= int(m_tribes.get().size())) return PlotCoord();
    if (!m_tribes.get()[tribeIndex].IsAlive()) return PlotCoord();
    return m_tribes.get()[tribeIndex].m_campLocation;
}

// Linux XP2 RVA 0x282ec50
bool Manager::IsDefender(UnitTypes unitType) const {
    return std::find(m_defenderTypes.get().begin(), m_defenderTypes.get().end(), unitType) !=
           m_defenderTypes.get().end();
}

// Linux XP2 RVA 0x282e8e0
void Manager::Uninitialize() {
    m_kClansManager.edit().Uninitialize();
    Reset();
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x282e720
void Manager::Reset() {
    if (Context::Globals::GetGame()) {
        m_combatOccurredHandle.Unsubscribe();
        m_gameStartedHandle.Unsubscribe();
        m_improvementCreatedHandle.Unsubscribe();
        m_improvementDestroyedHandle.Unsubscribe();
        m_pillageHandle.Unsubscribe();
        m_plotVisibilityHandle.Unsubscribe();
    }
    if (m_player && m_player->IsInitialized()) {
        m_behaviorTreeHandle.Unsubscribe();
        m_campLocationHandle.Unsubscribe();
        m_turnActivatedHandle.Unsubscribe();
    } else {
        m_behaviorTreeHandle.clear();
        m_campLocationHandle.clear();
        m_turnActivatedHandle.clear();
    }
    for (auto& tribe : m_tribes.edit()) tribe.Uninitialize();
    m_tribes.edit().clear();
    m_kClansManager.edit().Reset();
    m_campEvaluators.clear();
    m_aCampLocations.edit().clear();
    m_defenderTypes.edit().clear();
    m_numCamps = 0u;
    m_totalCampsPlaced = 0u;
    m_campImprovement = ImprovementTypes(-1);
    m_player = nullptr;
}

// Linux XP2 RVA 0x282f980
void Manager::DoTurnActivate(AI::Control::ControlPriority priority, bool firstActivation) {
    if (!firstActivation || priority != m_priority.get() || !m_player) return;
    AcquireTechsAndCivics();
    CreateCamps();
    for (auto& tribe : m_tribes.edit()) tribe.OnTurnActivate();
    EditClansManager().DoTurnActivate(firstActivation);
}

// Linux XP2 RVA 0x282eaa0
int Manager::GetRaidScoreForTribe(int tribe) const {
    return m_tribes.get()[tribe].GetRaidScore();
}

// Linux XP2 RVA 0x282eb60
void Manager::GetRampagingTribes(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & tribeNumbers) const {
    tribeNumbers.clear();
    tribeNumbers.reserve(m_tribes.get().size());
    for (const auto& tribe : m_tribes.get())
        if (!tribe.IsAlive() && tribe.GetRampageTarget() != PlayerTypes::NO_PLAYER)
            tribeNumbers.push_back(tribe.GetTribeIndex());
}

// Linux XP2 RVA 0x282ec00
PlayerTypes Manager::GetRampageTarget(int tribeNumber) const {
    if (tribeNumber < 0 || tribeNumber >= int(m_tribes.get().size())) return PlayerTypes::NO_PLAYER;
    return m_tribes.get().at(tribeNumber).GetRampageTarget();
}

// Linux XP2 RVA 0x282e990
void Manager::ChangeSpawnRate(int tribe, int rate) {
    if (tribe < 0 || tribe >= int(m_tribes.get().size())) return;
    m_tribes.edit()[tribe].SetWarriorSpawnRate(rate);
}

// Linux XP2 RVA 0x282e9e0
void Manager::SetNeededSpawns(int tribe, const ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & neededUnitTags) {
    if (tribe < 0 || tribe >= int(m_tribes.get().size())) return;
    m_tribes.edit()[tribe].SetRequiredSpawn(neededUnitTags);
}

// Linux XP2 RVA 0x282ea30
void Manager::AdjustForceNeeded(int tribe, uint & numMelee, uint & numRanged, uint & numSiege, uint & numSupport, HandicapTypes handicap, bool raidingForce) const {
    if (tribe < 0 || tribe >= int(m_tribes.get().size())) return;
    m_tribes.get()[tribe].AdjustForceNeeded(numMelee, numRanged, numSiege, numSupport, handicap, raidingForce);
}

// Linux XP2 RVA 0x282eee0
void Manager::OnBehaviorTreeNotice(IDType treeId, int tribeId) {
    if (tribeId < 0 || tribeId >= int(m_tribes.get().size())) return;
    m_tribes.edit()[tribeId].OnBehaviorTreeNotice(treeId);
}

// Linux XP2 RVA 0x282eb00
Definition::BarbarianAttackForceReference Manager::GetAttackForceForTribe(int tribe, HandicapTypes targetHandicap, bool raidingForce) const {
    if (tribe < 0 || tribe >= int(m_tribes.get().size())) return nullptr;
    return m_tribes.get()[tribe].GetAttackForceForTribe(targetHandicap, raidingForce);
}

// Linux XP2 RVA 0x2830b00
bool Manager::CreateTribeUnits(int tribe, const char * tag, int number, int plotIndex, int range) {
    if (tribe < 0 || tribe >= int(m_tribes.get().size())) return false;
    const auto* plot = Context::Globals::GetMap()->GetPlot(plotIndex);
    if (!plot && m_tribes.get()[tribe].m_campLocation.IsValid())
        plot = Context::Globals::GetMap()->GetPlot(m_tribes.get()[tribe].m_campLocation);
    if (!plot) return false;
    return m_tribes.edit()[tribe].CreateUnits(tag, plot->GetLocation(), range, number, false).size() == uint(number);
}

// Linux XP2 RVA 0x282f740
void Manager::OnCitySpotted(const Unit::Instance * unit, const Map::Plot::Instance * plot) {
    if (unit->GetOwner() != m_player->GetID() || unit->GetBarbarianTribeIndex() < 0 ||
        plot->GetOwner() == PlayerTypes::NO_PLAYER) return;
    auto& tribe = m_tribes.edit()[unit->GetBarbarianTribeIndex()];
    if (GetClansManager().IsActive()) tribe.AddInciteTarget(plot->GetOwner());
    if (unit->GetAIType() != UnitAITypes::UNITAI_EXPLORE) return;
    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    if (turn < m_allowedRaidOnPlayerTurn.get()[int(plot->GetOwner())]) return;
    if (int(plot->GetImprovementType()) == -1 && int(plot->GetCityAttributes().GetDistrictType()) == -1) return;
    tribe.OnCitySpotted(unit, City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity()));
    const auto difficulty = Player::Manager::GetInstance().GetPlayer(plot->GetOwner()).GetHandicap();
    const int current = Context::Globals::GetGame()->GetCurrentGameTurn();
    const int maxDelay = Context::Globals::GetParameters()->BARBARIAN_MAX_THROTTLE_PER_RAID();
    const int reduction = Context::Globals::GetParameters()->BARBARIAN_LOWER_THROTTLE_PER_DIFFICULTY();
    const int delay = int(unsigned(maxDelay) - unsigned(reduction) * unsigned(difficulty));
    m_allowedRaidOnPlayerTurn.edit()[int(plot->GetOwner())] = current + (delay < 0 ? 0 : delay);
}

// Linux XP2 RVA 0x28312a0
bool Manager::EvaluateCampLocation(const Map::Plot::Instance* plot, CampLocationEvaluation& eval) const {
    auto* const game = Context::Globals::GetGame();
    auto& map = game->GetMap();
    const auto& playerVisibility = map.GetPlayerVisibility();
    auto& builder = map.GetImprovementBuilder();
    eval.Location = plot->GetLocation();
    if (plot->IsOwned() || playerVisibility.IsVisibleToAnyPlayer(plot->GetIndex()) ||
        !builder.CanHaveImprovement(plot, m_campImprovement.get(), PlayerTypes::NO_PLAYER, false))
        return false;

    const int cityMinDistance = Context::Globals::GetParameters()->BARBARIAN_CAMP_MINIMUM_DISTANCE_CITY();
    const int campMinDistance = Context::Globals::GetParameters()->BARBARIAN_CAMP_MINIMUM_DISTANCE_ANOTHER_CAMP();
    auto lowestHumanHandicap = HandicapTypes::NO_HANDICAP;
    for (const auto& player : Player::Manager::GetInstance().GetAliveMajors()) {
        if (player->IsHuman()) {
            if (lowestHumanHandicap == HandicapTypes::NO_HANDICAP)
                lowestHumanHandicap = player->GetHandicap();
            else
                lowestHumanHandicap = std::min(lowestHumanHandicap, player->GetHandicap());
        }
    }
    constexpr HandicapTypes PRINCE_DIFFICULTY = static_cast<HandicapTypes>(3);
    const int humanCityMinDistance = cityMinDistance +
        (lowestHumanHandicap != HandicapTypes::NO_HANDICAP && lowestHumanHandicap < PRINCE_DIFFICULTY
            ? Context::Globals::GetParameters()->BARBARIAN_CAMP_EXTRA_DISTANCE_PER_LOW_DIFFICULTY() *
                  (int(PRINCE_DIFFICULTY) - int(lowestHumanHandicap))
            : 0);
    const int checkDistance = std::max(humanCityMinDistance, campMinDistance);

    bool somethingTooClose = false;
    int majorCityDist = 0;
    const auto& baseLocation = plot->GetLocation();
    const ImprovementTypes campType = m_campImprovement.get();
    // Linux XP2 RVA 0x2831be0
    auto plotDistanceCheck = [&somethingTooClose, &majorCityDist, &map, humanCityMinDistance,
                              cityMinDistance, campMinDistance, campType, baseLocation](const Map::Plot::Instance* neighbor) {
        const int distance = map.GetPlotDistance(baseLocation, neighbor->GetLocation());
        if (neighbor->IsCity() && Player::Manager::GetInstance().GetPlayer(neighbor->GetOwner()).IsMajor()) {
            majorCityDist = std::max(majorCityDist, distance);
            somethingTooClose |= distance < cityMinDistance;
            if (!somethingTooClose && humanCityMinDistance > cityMinDistance &&
                Player::Manager::GetInstance().GetPlayer(neighbor->GetOwner()).IsHuman())
                somethingTooClose |= distance < humanCityMinDistance;
        }
        if (distance <= campMinDistance && neighbor->GetImprovementType() == campType)
            somethingTooClose = true;
    };
    map.IterateNeighbors(plot, checkDistance, plotDistanceCheck);
    if (somethingTooClose) return false;

    int closestCamp = -1;
    int nextClosestCamp = -1;
    for (const auto& tribe : m_tribes.get()) {
        const int dist = map.GetPlotDistance(eval.Location, tribe.m_campLocation);
        if (closestCamp < 0 || dist < closestCamp) {
            nextClosestCamp = closestCamp;
            closestCamp = dist;
        } else if (nextClosestCamp < 0 || dist < nextClosestCamp) {
            nextClosestCamp = dist;
        }
    }
    const int historicalDistance = GetPreviousCampDistanceFromPlot(plot->GetIndex());
    eval.Score = std::max(0, closestCamp + nextClosestCamp + historicalDistance);
    eval.Score += majorCityDist;
    return true;
}

// Linux XP2 RVA 0x2831640
int Manager::GetPreviousCampDistanceFromPlot(int iPlotIndex) const {
    int closest = 0;
    bool found = false;
    const auto* map = Context::Globals::GetMap();
    for (const auto& camp : m_aCampLocations.get()) {
        const int index = camp.GetPlotIndex();
        if (index < 0) continue;
        const int distance = map->GetPlotDistance(iPlotIndex, index);
        if (found && distance >= closest) continue;
        closest = distance;
        found = true;
    }
    return closest;
}

// Linux XP2 RVA 0x2831180
bool Manager::IsCoastalPlot(const Map::Plot::Instance * plot) const {
    if (plot->GetArea()) {
        if (plot->GetArea()->GetPlotCount() < 15) return true;
        if (!plot->IsCoastalLand(-1)) return false;
        int count = 0;
        bool sea = false;
        Context::Globals::GetMap()->IterateRing(plot, 1,
            // Linux XP2 RVA 0x28319e0
            [&](const Map::Plot::Instance* neighbor) {
                if (neighbor->IsWater() && !neighbor->IsImpassable()) {
                    ++count;
                    sea |= !neighbor->IsLake();
                }
            });
        return count >= 4 && sea;
    }
    return false;
}

// Linux XP2 RVA 0x282d5a0
void Manager::InitializeSignals() {
    m_syncArchive.SetID(Player::ComponentID(m_player->GetID(), 0,
        Player::ComponentID::BARBARIAN_MANAGER).GetBits());
    auto& gameSignals = Context::Globals::GetGame()->GetSignals();
    auto& playerSignals = m_player->GetSignals();
    m_behaviorTreeHandle = playerSignals.BehaviorTreeNotification.Subscribe(
        Message::Slot(this, &Manager::OnBehaviorTreeNotice));
    m_campLocationHandle = playerSignals.RequestCampLocation.Subscribe(
        Message::Slot(this, &Manager::GetCampForTribe));
    m_combatOccurredHandle = gameSignals.OnCombatOccurred.Subscribe(
        Message::Slot(this, &Manager::OnCombatOccurred));
    m_gameStartedHandle = gameSignals.OnGameStarted.Subscribe(
        Message::Slot(this, &Manager::OnGameStarted));
    m_improvementCreatedHandle = gameSignals.OnImprovementConstructed.Subscribe(
        Message::Slot(this, &Manager::OnImprovementCreated));
    m_improvementDestroyedHandle = gameSignals.OnImprovementDestroyed.Subscribe(
        Message::Slot(this, &Manager::OnImprovementDestroyed));
    m_plotVisibilityHandle = gameSignals.OnPlotRevealed.Subscribe(
        Message::Slot(this, &Manager::OnCitySpotted));
    m_pillageHandle = gameSignals.OnPillage.Subscribe(
        Message::Slot(this, &Manager::OnPillage));
    m_turnActivatedHandle = playerSignals.OnTurnActivate.Subscribe(
        Message::Slot(this, &Manager::DoTurnActivate));

    const auto* const& globalTags = Context::Globals::GetTags();
    for (auto* const& unitDef : Definitions::GetUnitDefinitions()) {
        if (globalTags->HasTag(unitDef->GetTypeHash(), "CLASS_ANTI_CAVALRY"))
            m_defenderTypes.edit().push_back(UnitTypes(unitDef->GetCollectionIndex()));
    }
}

// Linux XP2 RVA 0x282f190
void Manager::OnImprovementCreated(Map::Plot::Instance* plot,
                                   const ImprovementInitializationParameters& params) {
    if (m_managingCampsDirectly.get() || params.m_eType != m_campImprovement.get()) return;

    BarbarianTribeTypes tribeType = BarbarianTribeTypes(-1);
    bool allowDuplicate = true;
    if (m_kClansManager.get().IsActive()) {
        tribeType = m_kClansManager.get().SelectTribeTypeForPlot(plot);
        allowDuplicate = false;
    }
    if (int(tribeType) == -1) {
        for (auto* const& tribe : Definitions::GetBarbarianTribeDefinitions()) {
            if (tribe->IsIsCoastal() && !IsCoastalPlot(plot)) continue;
            if (tribe->GetRequiredResourceReference()) {
                const auto& map = Context::Globals::GetMap();
                ResourceTypes resource = static_cast<ResourceTypes>(
                    tribe->GetRequiredResourceReference()->GetCollectionIndex());
                bool hasResource = false;
                const Map::Plot::Instance* resourcePlot = nullptr;
                // Linux XP2 RVA 0x28318d0
                auto resourceCheck = [&hasResource, &resourcePlot, resource](
                    const Map::Plot::Instance* neighbor) {
                    if (neighbor->GetResourceType() == resource &&
                        neighbor->GetOwner() == PlayerTypes::NO_PLAYER) {
                        hasResource = true;
                        resourcePlot = neighbor;
                    }
                };
                map->IterateNeighbors(plot, tribe->GetResourceRange(), resourceCheck);
                if (hasResource && resourcePlot && resourcePlot->GetOwner() == PlayerTypes::NO_PLAYER) {
                    tribeType = BarbarianTribeTypes(tribe->GetCollectionIndex());
                    break;
                }
            } else {
                tribeType = BarbarianTribeTypes(tribe->GetCollectionIndex());
                break;
            }
        }
    }

    BarbarianNameTypes newTribe = FindTribeOfType(tribeType, allowDuplicate);
    if (int(newTribe) != -1) {
        ++m_numCamps;
        ++m_totalCampsPlaced;
        CampLocation campLocation;
        campLocation.SetPlotIndex(plot->GetIndex());
        m_aCampLocations.edit().push_back(campLocation);

        int index = int(m_tribes.get().size());
        m_tribes.edit().push_back();
        m_tribes.edit().back().Initialize(m_player, index, newTribe, plot->GetLocation());
        auto* pkNewTribe = &m_tribes.edit()[index];
        Context::Globals::GetGame()->GetSignals().OnBarbarianTribeCreated.Dispatch(pkNewTribe);
    } else {
        m_managingCampsDirectly = true;
        Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
            plot, ImprovementTypes(-1), PlayerTypes::NO_PLAYER, DirectionTypes(-1), false);
        m_managingCampsDirectly = false;
    }
}

// Linux XP2 RVA 0x282fa50
void Manager::AcquireTechsAndCivics() {
    int possibleCount = int(Context::Globals::GetPlayerManager().GetAliveMajors().size());
    const int techPercent = Context::Globals::GetParameters()->BARBARIAN_TECH_PERCENT();
    int teamsNeeded = std::max(1, (possibleCount * techPercent + 50) / 100);

    for (auto* const& tech : Definitions::GetTechnologyDefinitions()) {
        TechTypes techType = static_cast<TechTypes>(tech->GetCollectionIndex());
        if (m_player->GetTechs().HasTech(techType)) continue;
        int count = 0;
        for (auto* player : Context::Globals::GetPlayerManager().GetAliveMajors())
            if (player->GetTechs().HasTech(techType)) ++count;
        if (count >= teamsNeeded || tech->IsBarbarianFree())
            m_player->EditTechs().SetTech(techType, true);
    }

    for (auto* const& civic : Definitions::GetCivicDefinitions()) {
        CivicTypes civicType = static_cast<CivicTypes>(civic->GetCollectionIndex());
        if (m_player->GetCulture().HasCivic(civicType)) continue;
        int count = 0;
        for (auto* player : Context::Globals::GetPlayerManager().GetAliveMajors())
            if (player->GetCulture().HasCivic(civicType)) ++count;
        if (count >= teamsNeeded || civic->IsBarbarianFree())
            m_player->EditCulture().SetCivic(civicType, true);
    }
}

// Linux XP2 RVA 0x2830640
BarbarianNameTypes Manager::FindTribeOfType(BarbarianTribeTypes tribeType,
                                             bool allowDuplicate) const {
    const auto& tribeDefs = Definitions::GetBarbarianTribeNameDefinitions();
    ::Types::Vector<BarbarianNameTypes, ::Types::LinearAlloc::Default<1, 0> > deadTribes;
    ::Types::Vector<BarbarianNameTypes, ::Types::LinearAlloc::Default<1, 0> > livingTribes;
    ::Types::Vector<BarbarianNameTypes, ::Types::LinearAlloc::Default<1, 0> > choiceTribes;

    deadTribes.reserve(m_tribes.get().size());
    const auto& tribesOfType = Definitions::GetBarbarianTribeDefinitions().At(uint(tribeType))->GetTribeNames();
    for (const auto& tribe : tribesOfType)
        choiceTribes.push_back(BarbarianNameTypes(tribe->GetCollectionIndex()));

    for (const auto& tribe : m_tribes.get()) {
        const auto* def = tribeDefs.At(uint(tribe.GetTribeNameType()));
        if (def->GetTribeTypeReference()->GetCollectionIndex() != int(tribeType)) continue;
        const BarbarianNameTypes eTribeName = tribe.GetTribeNameType();
        choiceTribes.erase(std::remove(choiceTribes.begin(), choiceTribes.end(), eTribeName), choiceTribes.end());
        if (!tribe.IsAlive()) deadTribes.push_back(eTribeName);
        else livingTribes.push_back(eTribeName);
    }

    int numChoices = int(choiceTribes.size());
    if (numChoices > 0) {
        const uint16 tribeIndex = Context::Globals::GetGame()->GetRandNum(
            uint16(numChoices), "Barb Tribe Roll");
        return choiceTribes[tribeIndex];
    }
    for (const auto& eLivingTribe : livingTribes) {
        deadTribes.erase(std::remove(deadTribes.begin(), deadTribes.end(), eLivingTribe), deadTribes.end());
    }
    numChoices = int(deadTribes.size());
    if (numChoices > 0) {
        const uint16 tribeIndex = Context::Globals::GetGame()->GetRandNum(
            uint16(numChoices), "Barb Tribe Roll");
        return deadTribes[tribeIndex];
    }
    if (allowDuplicate) {
        numChoices = tribesOfType.GetCount();
        if (numChoices > 0) {
            const uint16 tribeIndex = Context::Globals::GetGame()->GetRandNum(
                uint16(numChoices), "Barb Tribe Roll");
            return BarbarianNameTypes(tribesOfType.At(tribeIndex)->GetCollectionIndex());
        }
    }
    return BarbarianNameTypes(-1);
}

// Linux XP2 RVA 0x28304b0
int Manager::CreateTribeOfType(BarbarianTribeTypes tribeType, int plotIndex) {
    PlotCoord tribeLocation;
    if (plotIndex >= 0) {
        auto* tribePlot = Context::Globals::EditMap()->EditPlot(plotIndex);
        if (!tribePlot || tribePlot->GetImprovementType() != ImprovementTypes(-1)) return -1;
        tribeLocation = tribePlot->GetLocation();
        m_managingCampsDirectly = true;
        Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
            tribePlot, m_campImprovement.get(), m_player->GetID(), DirectionTypes(-1), false);
        m_managingCampsDirectly = false;
    }

    const BarbarianNameTypes tribeName = FindTribeOfType(tribeType, true);
    if (int(tribeName) != -1) {
        const int index = int(m_tribes.get().size());
        m_tribes.edit().push_back();
        m_tribes.edit().back().Initialize(m_player, index, tribeName, tribeLocation);
        auto* pkNewTribe = &m_tribes.edit()[index];
        Context::Globals::GetGame()->GetSignals().OnBarbarianTribeCreated.Dispatch(pkNewTribe);
        return index;
    }
    return -1;
}

// Linux XP2 RVA 0x2830990
int Manager::CreateSpecificTribe(BarbarianNameTypes tribeType, int plotIndex) {
    PlotCoord tribeLocation;
    if (plotIndex >= 0) {
        auto* tribePlot = Context::Globals::EditMap()->EditPlot(plotIndex);
        if (!tribePlot) return -1;
        if (tribePlot->GetImprovementType() != ImprovementTypes(-1)) return -1;
        tribeLocation = tribePlot->GetLocation();
        m_managingCampsDirectly = true;
        Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
            tribePlot, m_campImprovement.get(), m_player->GetID(), DirectionTypes(-1), false);
        m_managingCampsDirectly = false;
    }

    const int index = int(m_tribes.get().size());
    m_tribes.edit().push_back();
    m_tribes.edit().back().Initialize(m_player, index, tribeType, tribeLocation);
    auto* pkNewTribe = &m_tribes.edit()[index];
    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeCreated.Dispatch(pkNewTribe);
    return index;
}

// Linux XP2 RVA 0x2830c30
bool Manager::StartOperationWithCityTarget(int tribe, const char* operationName,
                                            PlayerTypes cityOwner, IDType cityIdNum) {
    if (tribe < 0 || tribe >= int(m_tribes.get().size())) return false;

    const Player::CityID cityId(cityOwner, cityIdNum);
    const City::Instance* const city = City::CManager::GetCity(cityId);
    if (city) {
        auto& militaryAi = m_player->GetMilitaryAI();
        const unsigned int opHash = Utilities::MakeHash(operationName);
        AI::Operation::Operation* op = militaryAi.StartMilitaryOperation(opHash, city->GetLocation(), true);
        if (!op && !militaryAi.HasAnalyzedForces()) {
            militaryAi.EvaluateNewOps();
            Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
            op = militaryAi.StartMilitaryOperation(opHash, city->GetLocation(), true);
        }
        if (!op) return false;

        PlotCoord tribeLocation = m_tribes.get()[tribe].m_campLocation;
        op->SetTargetAndRallyPoints(city->GetLocation(), tribeLocation);
        op->SetEnemyPlayer(city->GetOwner());
        auto* tree = m_player->GetBehaviorTreeManager().FindById(op->GetTreeManagerId());
        if (tree) {
            const auto& opponent = Player::Manager::GetInstance().GetPlayer(city->GetOwner());
            AI::GameModifierAnalysis trigger;
            trigger.City = city;
            trigger.Count = tribe;
            trigger.Handicap = opponent.IsHuman() ? opponent.GetHandicap() : HandicapTypes(3);
            tree->AssignTrigger(trigger);
            ::String::Basic treeOwner;
            treeOwner.Format("Tribe %d", tribe);
            tree->ChangeOwnerName(treeOwner);
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x282fcb0
void Manager::CreateCamps() {
    if (m_campImprovement == ImprovementTypes(-1) || m_numCamps.get() >= m_desiredCamps.get()) return;

    Game::Instance* const game = Context::Globals::GetGame();
    auto& map = game->GetMap();
    auto& globalAi = game->GetGlobalAi();
    const auto& playerVisibility = map.GetPlayerVisibility();
    auto& builder = map.GetImprovementBuilder();

    for (auto& campEval : m_campEvaluators)
        globalAi.SubmitJob(campEval, "Barbarian Camp Evaluation");
    globalAi.RunJobs();

    [[maybe_unused]] const int numPlots = map.GetPlotCount();
    int numLandPlots = 0;
    int numNotVisiblePlots = 0;
    const Map::Plot::Instance* loopPlot = nullptr;
    for (int i = 0; i < map.GetPlotCount(); ++i) {
        loopPlot = map.GetPlotUnchecked(i);
        if (loopPlot->IsWater()) continue;
        ++numLandPlots;
        if (!playerVisibility.IsVisibleToPlayerOfCivLevel(
                i, CivilizationLevelTypes::CIVILIZATION_LEVEL_FULL_CIV))
            ++numNotVisiblePlots;
    }

    int desiredNumCamps = m_desiredCamps.get() * numNotVisiblePlots / std::max(numLandPlots, 1);
    desiredNumCamps -= m_numCamps.get();
    if (desiredNumCamps > 0) {
        if (m_totalCampsPlaced.get() == 0) {
            desiredNumCamps = desiredNumCamps * Context::Globals::GetParameters()
                ->BARBARIAN_CAMP_FIRST_TURN_PERCENT_OF_TARGET_TO_ADD() / 100;
        } else {
            desiredNumCamps = 1;
        }
    }

    globalAi.WaitForJobs();
    int iAddedThisTurn = 0;
    if (desiredNumCamps > 0) {
        Utilities::WeightedVector<AI::RegionEvaluator<CampLocationEvaluation, int>*, 1>
            chosenRegion;
        GameCore::Random::RandomNumberDelegate random =
            fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
        FixedPoint bestScore(-1);
        for (const auto& eval : m_campEvaluators) {
            if (eval.HasLocation()) bestScore = std::max(bestScore, eval.back().Score);
        }
        if (bestScore < FixedPoint(0)) return;
        chosenRegion.reserve(uint(m_campEvaluators.size()));
        auto scoreCompare = [](const CampLocationEvaluation& a,
                               const CampLocationEvaluation& b) {
            return a.Score < b.Score;
        };
        int totalWeight = 0;
        for (auto& eval : m_campEvaluators) {
            if (eval.back().Score == bestScore) {
                const int count = int(eval.end() - ASL::StdLib::Lower_bound::lower_bound(
                    eval.begin(), eval.end(), eval.back(), scoreCompare));
                chosenRegion.push_back(&eval, count);
                totalWeight += count;
            }
        }

        for (int i = 0; i < desiredNumCamps && totalWeight; ++i) {
            auto* campRegion = chosenRegion.ChooseByWeight(
                &random, "Barbarian camp region placement");
            for (auto& weightedRegion : chosenRegion) {
                if (weightedRegion.m_Element == campRegion) {
                    totalWeight -= weightedRegion.m_iWeight;
                    weightedRegion.m_iWeight = 0;
                    break;
                }
            }

            auto firstPossibleSpot = ASL::StdLib::Lower_bound::lower_bound(
                campRegion->begin(), campRegion->end(), campRegion->back(),
                scoreCompare);
            const int numPossibleSpots = int(campRegion->end() - firstPossibleSpot);
            const int spotIndex = random(uint16(numPossibleSpots), "Barbarian camp location");
            PlotCoord chosenLocation = (firstPossibleSpot + spotIndex)->Location;
            bool placeCamp = true;
            if (desiredNumCamps > 1) {
                for (const auto& tribe : m_tribes.get()) {
                    if (map.GetPlotDistance(chosenLocation, tribe.m_campLocation) <=
                        Context::Globals::GetParameters()
                    ->BARBARIAN_CAMP_MINIMUM_DISTANCE_ANOTHER_CAMP()) {
                        placeCamp = false;
                        break;
                    }
                }
            }
            if (placeCamp) {
                builder.SetImprovementType(chosenLocation.x, chosenLocation.y,
                    m_campImprovement.get(), m_player->GetID(), DirectionTypes(-1), false);
                Localization::String message =
                    Localization::Lookup("LOC_NOTIFICATION_NEW_BARBARIAN_CAMP_MESSAGE");
                Localization::String summary =
                    Localization::Lookup("LOC_NOTIFICATION_NEW_BARBARIAN_CAMP_SUMMARY");
                for (auto* const& player : Player::Manager::GetInstance().GetAliveMajors()) {
                    if (player->GetVisibility().IsRevealed(chosenLocation))
                        Reporting::Notification::Send(player->GetID(),
                            0xe8dc0076, chosenLocation,
                            message, summary);
                }
                ++iAddedThisTurn;
            }
        }
    }

    auto* logFile = Context::Globals::GetLogging()->GetLogFile(0xde69960a);
    if (logFile && logFile->IsEnabled()) {
        const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
        ::String::Basic logString("");
        logString.Format("%d, %d, %d, %d, %d, %d, %d", turn, m_numCamps.get(),
            m_desiredCamps.get(), iAddedThisTurn, numLandPlots, numNotVisiblePlots,
            int(m_tribes.get().size()));
        logFile->Message(logString.c_str());
    }
}

} // namespace GameCore::Barbarian

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Barbarian {

GameCore::Barbarian::Instance * Manager::GetTribe(int index) {
    return EditTribe(index);
}

const Instance * Manager::GetTribe(int iTribeIndex) const {
    if (iTribeIndex < 0 || iTribeIndex >= int(m_tribes.get().size())) return nullptr;
    return &m_tribes.get()[iTribeIndex];
}

Instance * Manager::EditTribeByCampLocation(PlotCoord kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    for (auto& tribe : m_tribes.edit())
        if (tribe.GetCampLocation() == kLocation) return &tribe;
    return nullptr;
}

void Manager::OnPillage(const Unit::Instance * unit, ImprovementTypes improvement, BuildingTypes bulding, DistrictTypes district, int plotIndex) {
    if (unit && unit->GetOwner() == m_player->GetID() && unit->GetBarbarianTribeIndex() >= 0)
        m_tribes.edit()[unit->GetBarbarianTribeIndex()].m_raidingScore += 5;
}

Instance * Manager::EditTribe(int iTribeIndex) {
    if (iTribeIndex < 0 || iTribeIndex >= int(m_tribes.get().size())) return nullptr;
    return &m_tribes.edit()[iTribeIndex];
}

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x28316d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Barbarian::CampLocation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x282e920
void Manager::InitializePostLoad() {
    if (GetClansManager().IsActive()) EditClansManager().InitializePostLoad();
}

// Linux XP2 RVA 0x282eac0
void Manager::IncrementTurnsInTerritory(int tribe, bool resetToZero) {
    auto& turns = m_tribes.edit()[tribe].m_turnsInEnemyTerritory;
    turns = resetToZero ? 0 : int(unsigned(turns) + 1u);
}

// Linux XP2 RVA 0x282eca0
bool Manager::CanTribeTrainUnitNow(int iTribeIndex, UnitTypes eUnitType) const {
    if (iTribeIndex < 0 || iTribeIndex >= int(m_tribes.get().size())) return false;
    const auto& tribe = m_tribes.get()[iTribeIndex];
    if (int(eUnitType) == -1) return false;
    const auto* unit = Definitions::GetUnitDefinitions().At(uint(eUnitType));
    if (!unit || !m_player->GetUnits().CanEverTrain(eUnitType)) return false;
    const auto* expansion = Definitions::GetUnit_XP2Definitions().Find(unit->GetTypeHash());
    if (expansion && expansion->IsMajorCivOnly()) return false;
    if (unit->GetPrereqTechReference()) {
        const auto tech = TechTypes(unit->GetPrereqTechReference()->GetCollectionIndex());
        if (!m_player->GetTechs().HasTech(tech) && !(GetClansManager().IsActive() && tribe.HasClanTech(tech)))
            return false;
    }
    if (unit->GetPrereqCivicReference()) {
        if (!m_player->GetCulture().HasCivic(CivicTypes(unit->GetPrereqCivicReference()->GetCollectionIndex())))
            return false;
    }
    return true;
}

// Linux XP2 RVA 0x282ee00
const Instance * Manager::GetRaidingTribe(PlayerTypes player) const {
    for (const auto& tribe : m_tribes.get())
        if (tribe.GetRaidingTarget() == player) return &tribe;
    return nullptr;
}

// Linux XP2 RVA 0x282ee60
const Instance * Manager::GetAttackingTribe(PlayerTypes player) const {
    for (const auto& tribe : m_tribes.get())
        if (tribe.GetAttackTarget() == player) return &tribe;
    return nullptr;
}

// Linux XP2 RVA 0x282eec0
const bool Manager::IsPlotBarbarianCamp(const Map::Plot::Instance * pkPlot) const {
    return pkPlot && pkPlot->GetImprovementType() == m_campImprovement.get();
}

// Linux XP2 RVA 0x282f160
void Manager::OnGameStarted() {
    InitializeCampEvaluators();
    if (GetClansManager().IsActive()) EditClansManager().OnGameStarted();
}

// Linux XP2 RVA 0x282f500
void Manager::OnImprovementDestroyed(Map::Plot::Instance* plot, PlayerTypes,
                                     ImprovementTypes improvement, bool) {
    if (m_managingCampsDirectly.get() || improvement != m_campImprovement.get()) return;

    --m_numCamps;
    for (auto& tribe : m_tribes.edit()) {
        if (tribe.m_campLocation == plot->GetLocation()) {
            tribe.SetAlive(false);

            const auto& unitIDs = Map::GetInstance().GetUnits().GetUnits(plot->GetLocation(), uint(0));
            for (const auto& unitId : unitIDs) {
                const auto* const unit = Unit::CManager::GetUnit(unitId);
                if (unit && unit->GetOwner() != m_player->GetID()) {
                    tribe.m_rampageTarget = unit->GetOwner();
                    break;
                }
            }

            auto& units = m_player->EditUnits();
            for (auto& unit : units) {
                if (unit.GetAIType() == UnitAITypes::UNITAI_DEFENDER &&
                    unit.GetBarbarianTribeIndex() == tribe.GetTribeIndex())
                    unit.SetAIType(UnitAITypes::UNITAI_COMBAT);
            }
            Context::Globals::GetGame()->GetSignals().OnBarbarianTribeDestroyed.Dispatch(&tribe);
        }
    }
}

// Linux XP2 RVA 0x2830ec0
void Manager::RemoveTribe(int iTribeIndex) {
    if (iTribeIndex < 0 || iTribeIndex >= int(m_tribes.get().size())) return;
    for (auto& tribe : m_tribes.edit()) {
        if (tribe.GetTribeIndex() != iTribeIndex) continue;
        auto* plot = Context::Globals::EditMap()->EditPlot(tribe.m_campLocation);
        m_managingCampsDirectly = true;
        Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
            plot, ImprovementTypes(-1), PlayerTypes::NO_PLAYER, DirectionTypes(-1), false);
        m_numCamps -= 1u;
        m_managingCampsDirectly = false;
        tribe.SetAlive(false);
        break;
    }
}

} // namespace GameCore::Barbarian
