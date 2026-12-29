#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.parts/GreatWork_ImprovementType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.parts/Improvement_MODE.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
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
#include "Civ6/Src/GameCore/Core/Common/City_Utility.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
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
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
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
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.parts/GreatWork_ImprovementType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.parts/Improvement_MODE.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/PlayerAllowances.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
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
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/SparseComponentIDGridEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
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
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include <algorithm>
#include "Reconstruction/src/AutoVariable/ToString.inl"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x2646140
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::ResourceMonopolySummary& value) {
    stream << CurrentVersion;
    stream << value.m_ePlayer;
    stream << value.m_iResourceAmount;
    return stream;
}

// Linux XP2 RVA 0x2646180
IStream& operator>>(IStream& stream, GameCore::Game::Economic::ResourceMonopolySummary& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_iResourceAmount;
    return stream;
}

// Linux XP2 RVA 0x26461c0
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::PlayerIndustry& value) {
    stream << CurrentVersion;
    stream << value.m_ePlayer;
    stream << value.m_eResource;
    stream << value.m_bDisabled;
    return stream;
}

// Linux XP2 RVA 0x2646210
IStream& operator>>(IStream& stream, GameCore::Game::Economic::PlayerIndustry& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_eResource;
    ReadVersioned(stream, value.m_bDisabled, version, 2, false);
    return stream;
}

// Linux XP2 RVA 0x2646280
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::PlayerCorporation& value) {
    stream << CurrentVersion;
    stream << value.m_ePlayer;
    stream << value.m_eResource;
    stream << value.m_bDisabled;
    stream << value.m_kLocation;
    stream << value.m_sName;
    return stream;
}

// Linux XP2 RVA 0x26462e0
IStream& operator>>(IStream& stream, GameCore::Game::Economic::PlayerCorporation& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_eResource;
    ReadVersioned(stream, value.m_bDisabled, version, 2, false);
    ReadVersioned(stream, value.m_kLocation, version, 2, GameCore::PlotCoord());
    ReadVersioned(stream, value.m_sName, version, 2, String::Base<String::UTF8>::EmptyString);
    return stream;
}

// Linux XP2 RVA 0x26463a0
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::Manager& value) {
    stream << CurrentVersion;
    stream << value.m_aPlayerControlledResources;
    stream << value.m_aResourceMonopolies;
    stream << value.m_aPlayerIndustries;
    stream << value.m_aPlayerCorporations;
    return stream;
}

} // namespace Serialization

namespace GameCore {
extern GreatWorkObjectTypes GREATWORKOBJECT_PRODUCT;
extern GreatWorkSlotTypes GREATWORKSLOT_PRODUCT;
}

namespace GameCore::Game::Economic {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x26472b0
void Manager::DoTurn() { RecalculateValues(); }

// Linux XP2 RVA 0x2646480
GameCore::Game::Economic::Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26464a0
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2646e50
void Manager::Uninitialize() {
    m_aResourceMonopolies.edit().clear();
    m_aMapResources.edit().clear();
    m_aPlayerControlledResources.edit().clear();
    m_aPlayerIndustries.edit().clear();
    m_aPlayerCorporations.edit().clear();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x2646520
Manager * Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Game_EconomicManager.cpp"),
        156, 51, 0) Manager();
}

// Linux XP2 RVA 0x2646590
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("Game::Economic::Manager"),
                    AutoVariable::GetSyncManager()),
      m_aResourceMonopolies(AutoVariableString("m_aResourceMonopolies"), m_syncArchive),
      m_aPlayerControlledResources(AutoVariableString("m_aPlayerControlledResources"), m_syncArchive),
      m_aPlayerIndustries(AutoVariableString("m_aPlayerIndustries"), m_syncArchive),
      m_aPlayerCorporations(AutoVariableString("m_aPlayerCorporations"), m_syncArchive) {
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_ECONOMIC).GetBits());
}

// Linux XP2 RVA 0x26469b0
void Manager::Initialize(GameCore::Game::IInstance * parent) {
    m_pkParent = parent;
    ::String::Basic logHeader("Turn, EventType, Resource, Amount, Player");
    Context::Globals::GetLogging()->SetLogFileName(
        GAME_ECONOMIC_LOGGING, L"Game_Economic.csv", 0, logHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(GAME_ECONOMIC_LOGGING, true);
    SubscribeToSignals();
    Reset();
}

// Linux XP2 RVA 0x2646a50
void Manager::SubscribeToSignals() {
    if (!IsActive()) return;
    GameCore::Game::Signals & signals = Context::Globals::GetGame()->GetSignals();
    m_kOnImprovementConstructedHandle = signals.OnImprovementConstructed.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementConstructed));
    m_kOnImprovementPillagedHandle = signals.OnImprovementPillaged.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementPillaged));
    m_kOnImprovementRepairedHandle = signals.OnImprovementRepaired.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementRepaired));
    m_kOnImprovementDestroyedHandle = signals.OnImprovementDestroyed.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementDestroyed));
    m_kOnImprovementDestroyedByUnitHandle = signals.OnImprovementDestroyedByUnit.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnImprovementDestroyedByUnit));
    m_kOnTechResearchedHandle = signals.OnTechnologyResearched.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnTechResearched));
    m_kOnCityTransferredHandle = signals.OnCityTransferred.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnCityTransferred));
    m_kOnResourceVisibilityChanged = signals.OnTileResourceVisibilityChanged.Subscribe(
        GameCore::Message::Slot(this, &Manager::OnResourceVisibilityChanged));
}

// Linux XP2 RVA 0x2646f40
void Manager::Reset() {
    m_iNumResources = static_cast<int>(Definitions::GetResourceDefinitions().GetCount());
    m_aResourceMonopolies.edit().clear();
    m_aResourceMonopolies.edit().resize(static_cast<std::uint64_t>(m_iNumResources));
    auto&& r_ = m_aMapResources.edit();
    r_.clear();
    r_.resize(static_cast<unsigned int>(m_iNumResources));
    m_aPlayerControlledResources.edit().clear();
    m_aPlayerControlledResources.edit().resize(64);
    for (uint i = 0; i < m_aPlayerControlledResources.get().size(); ++i)
        m_aPlayerControlledResources.edit()[i].resize(static_cast<unsigned int>(m_iNumResources));
    m_aPlayerIndustries.edit().clear();
    m_aPlayerCorporations.edit().clear();
}

// Linux XP2 RVA 0x2647070
bool Manager::InitializeVisualState(GameCore::Game::Component::VisualStateSequence sequence) {
    return RestoreVisualState(sequence);
}

// Linux XP2 RVA 0x2647080
bool Manager::RestoreVisualState(GameCore::Game::Component::VisualStateSequence sequence) {
    if (IsActive()) {
        if (sequence != GameCore::Game::Component::VisualStateSequence::PostPlayer) return true;
        const GameCore::Map::Instance & kMap = Map::GetInstance();
        const GameCore::Definition::ResourceCollection & kResources = Definitions::GetResourceDefinitions();
        int iResourceCount;
        unsigned int iResourceHash = Utilities::MakeHash("RESOURCECLASS_LUXURY");
        int i;
        for (i = 0; i < m_iNumResources; ++i) {
            iResourceCount = kMap.GetResourceCount(static_cast<GameCore::ResourceTypes>(i));
            m_aMapResources.edit()[static_cast<unsigned int>(i)] = iResourceCount;
            if (iResourceCount <= 0) continue;
            const GameCore::Definition::Resource * resource =
                kResources.At(static_cast<unsigned int>(i));
            if (resource->GetResourceClassTypeHash() != iResourceHash) continue;
            HandleLogging(::String::Basic("Initial Resources"),
                          static_cast<GameCore::ResourceTypes>(i), iResourceCount,
                          GameCore::PlayerTypes(-1));
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x26472e0
void Manager::CalculatePlayerControlledResources() {
    GameCore::Player::Manager & playerManager = Context::Globals::GetPlayerManager();
    const GameCore::Map::Instance & map = Map::GetInstance();
    for (GameCore::Player::Instance * player : playerManager.GetAliveMajors()) {
        if (!player || !IsAllowedToUse(player->GetID())) continue;
        const unsigned int playerIndex = static_cast<unsigned int>(player->GetID());
        if (playerIndex < m_aPlayerControlledResources.get().size()) {
            eastl::vector<int, eastl::allocator> & controlled =
                m_aPlayerControlledResources.edit()[playerIndex];
            eastl::fill<int*, int>(controlled.begin(), controlled.end(), 0);
            const GameCore::Player::Resources & resources = player->GetResources();
            for (const GameCore::City::Instance & city : player->GetCities()) {
                const auto& cityPlots = map.GetCityPlots();
                GameCore::Map::CityPlotArray plots;
                GameCore::Player::CityID cityID(player->GetID(), city.GetID());
                cityPlots.GetPurchasedPlots(cityID, plots);
                for (int plotIndex : plots) {
                    const GameCore::Map::Plot::Instance * plot = map.GetPlot(plotIndex);
                    if (plot) {
                        const GameCore::ResourceTypes resource = plot->GetResourceType();
                        if (resource != GameCore::ResourceTypes::NO_RESOURCE && resources.IsResourceExtractableAt(plot)) {
                            const unsigned int resourceIndex = static_cast<unsigned int>(resource);
                            if (resourceIndex < controlled.size()) ++controlled[resourceIndex];
                        }
                    }
                }
            }
            for (GameCore::Player::Instance * cityState : playerManager.GetAliveMinors()) {
                if (!cityState) continue;
                const GameCore::PlayerTypes suzerain = cityState->GetInfluence().GetSuzerain();
                if (suzerain == GameCore::PlayerTypes::NO_PLAYER || suzerain != player->GetID()) continue;
                const GameCore::Player::Resources & cityStateResources = cityState->GetResources();
                for (const GameCore::City::Instance & city : cityState->GetCities()) {
                    const auto& cityPlots = map.GetCityPlots();
                    GameCore::Map::CityPlotArray plots;
                    GameCore::Player::CityID cityID(cityState->GetID(), city.GetID());
                    cityPlots.GetPurchasedPlots(cityID, plots);
                    for (int plotIndex : plots) {
                        const GameCore::Map::Plot::Instance * plot = map.GetPlot(plotIndex);
                        if (!plot) continue;
                        const GameCore::ResourceTypes resource =
                            cityStateResources.GetVisibleResource(plot->GetResourceType());
                        const unsigned int resourceIndex = static_cast<unsigned int>(resource);
                        if (resource != GameCore::ResourceTypes::NO_RESOURCE &&
                            resourceIndex < controlled.size() && controlled[resourceIndex] > 0)
                            ++controlled[resourceIndex];
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2647770
void Manager::CalculateResourceMonopolies() {
    GameCore::Player::Manager & playerManager = Context::Globals::GetPlayerManager();
    GameCore::Map::GetInstance();
    for (int i = 0; i < m_iNumResources; ++i) {
        for (GameCore::Player::Instance * player : playerManager.GetAliveMajors()) {
            if (!player) continue;
            const GameCore::PlayerTypes playerID = player->GetID();
            const int controlled = m_aPlayerControlledResources.get()[static_cast<unsigned int>(playerID)]
                [static_cast<unsigned int>(i)];
            if (HasResourceMonopolyOf(playerID, static_cast<GameCore::ResourceTypes>(i))) {
                const ::Types::Vector<ResourceMonopolySummary,
                    ::Types::LinearAlloc::Default<1, 0> > & summaries = m_aResourceMonopolies.get();
                if (static_cast<unsigned int>(i) >= summaries.size()) continue;
                if (static_cast<unsigned int>(playerID) >= m_aPlayerControlledResources.get().size()) continue;
                if (summaries[static_cast<std::uint64_t>(i)].m_ePlayer ==
                    GameCore::PlayerTypes::NO_PLAYER) {
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_ePlayer = playerID;
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_iResourceAmount = controlled;
                    Context::Globals::GetGame()->GetSignals().OnResourceMonopolyGained.Dispatch(playerID,
                        static_cast<GameCore::ResourceTypes>(i));
                    HandleLogging(::String::Basic("Monopoly Gained"),
                        static_cast<GameCore::ResourceTypes>(i), controlled, playerID);
                } else if (summaries[static_cast<std::uint64_t>(i)].m_ePlayer != playerID) {
                    const GameCore::PlayerTypes previous =
                        summaries[static_cast<std::uint64_t>(i)].m_ePlayer;
                    GameCore::Game::Signals & gameSignals =
                        Context::Globals::GetGame()->GetSignals();
                    gameSignals.OnResourceMonopolyLost.Dispatch(previous,
                        static_cast<GameCore::ResourceTypes>(i));
                    HandleLogging(::String::Basic("Monopoly Lost"),
                        static_cast<GameCore::ResourceTypes>(i), controlled, previous);
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_ePlayer = playerID;
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_iResourceAmount = controlled;
                    gameSignals.OnResourceMonopolyGained.Dispatch(playerID,
                        static_cast<GameCore::ResourceTypes>(i));
                    HandleLogging(::String::Basic("Monopoly Gained"),
                        static_cast<GameCore::ResourceTypes>(i), controlled, playerID);
                } else {
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_ePlayer = playerID;
                    m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_iResourceAmount = controlled;
                }
            } else if (m_aResourceMonopolies.get()[static_cast<std::uint64_t>(i)].m_ePlayer == playerID) {
                m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_ePlayer =
                    GameCore::PlayerTypes::NO_PLAYER;
                m_aResourceMonopolies.edit()[static_cast<std::uint64_t>(i)].m_iResourceAmount = 0;
                // XP2 dispatches the gained signal here even though the log records a loss.
                Context::Globals::GetGame()->GetSignals().OnResourceMonopolyGained.Dispatch(playerID,
                    static_cast<GameCore::ResourceTypes>(i));
                HandleLogging(::String::Basic("Monopoly Lost"),
                    static_cast<GameCore::ResourceTypes>(i), controlled, playerID);
            }
        }
    }
}

// Linux XP2 RVA 0x2647b60
void Manager::OnImprovementConstructed(
    GameCore::Map::Plot::Instance * plot,
    const GameCore::ImprovementInitializationParameters & parameters) {
    RecalculateValues();
    const auto eImprovement = parameters.m_eType;
    const auto& improvement = Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(eImprovement));
    if (!improvement) return;
    const auto& improvementModes = Definitions::GetImprovement_MODEDefinitions();
    const auto& mode = improvementModes.Find(improvement->GetTypeHash());
    if (mode && mode->IsIndustry()) {
        EstablishIndustry(parameters.m_eBuilder, plot->GetLocation());
        return;
    }
    if (mode && mode->IsCorporation()) {
        FoundCorporation(parameters.m_eBuilder, plot->GetLocation());
        return;
    }
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE) return;
    const GameCore::Definition::Resource * resourceInfo =
        Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
    if (CanHaveIndustry(parameters.m_eBuilder, resource, nullptr)) {
        Localization::String message;
        message = Localization::Lookup("LOC_NOTIFICATION_INDUSTRY_OPPORTUNITY_MESSAGE");
        Localization::String summary;
        summary = Localization::Lookup("LOC_NOTIFICATION_INDUSTRY_OPPORTUNITY_SUMMARY");
        summary << Context::Globals::GetParameters()->INDUSTRY_NUM_REQUIRED_RESOURCES();
        ::String::Basic icon("[ICON_");
        icon.Append(resourceInfo->GetTypeName());
        icon.AppendLiteral<2>("]");
        summary << icon.c_str();
        summary << resourceInfo->GetName();
        Reporting::Notification::Send(plot->GetOwner(),
            0xa31cad92u, plot->GetLocation(), message, summary);
    }
    if (!CanHaveCorporation(parameters.m_eBuilder, resource, nullptr)) return;
    const GameCore::PlayerTypes current = GetCorporationPlayer(resource);
    if (current != GameCore::PlayerTypes::NO_PLAYER) {
        const int currentControlled = GetNumControlledResources(current, resource);
        const int potentialControlled = GetNumControlledResources(parameters.m_eBuilder, resource);
        if (currentControlled < potentialControlled) {
            const auto* const takeoverResource = Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
            Localization::String message;
            message = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_TAKEOVER_MESSAGE");
            Localization::String summary;
            summary = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_TAKEOVER_SUMMARY");
            ::String::Basic icon("[ICON_");
            icon.Append(takeoverResource->GetTypeName());
            icon.AppendLiteral<2>("]");
            summary << icon.c_str();
            summary << takeoverResource->GetName();
            Reporting::Notification::Send(parameters.m_eBuilder,
                0x013eb5b8u, message, summary, Data::TypedVariantVectorMap(nullptr));
        }
    } else {
        Localization::String message;
        message = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_MESSAGE");
        Localization::String summary;
        summary = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_SUMMARY");
        summary << Context::Globals::GetParameters()->CORPORATION_NUM_REQUIRED_RESOURCES();
        ::String::Basic icon("[ICON_");
        icon.Append(resourceInfo->GetTypeName());
        icon.AppendLiteral<2>("]");
        summary << icon.c_str();
        summary << resourceInfo->GetName();
        Reporting::Notification::Send(plot->GetOwner(),
            0x9f2162f6u, plot->GetLocation(), message, summary);
    }
}

// Linux XP2 RVA 0x2648580
void Manager::OnTechResearched(GameCore::Player::Instance * player, GameCore::TechTypes tech) {
    if (!player) return;
    const unsigned int requiredIndustryTechHash = Utilities::MakeHash("TECH_CURRENCY");
    const unsigned int requiredCorporationTechHash = Utilities::MakeHash("TECH_CURRENCY");
    const GameCore::Definition::Technology * technology =
        Definitions::GetTechnologyDefinitions().At(static_cast<unsigned int>(tech));
    const GameCore::Definition::ResourceCollection & resources = Definitions::GetResourceDefinitions();
    const unsigned int luxuryHash = Utilities::MakeHash("RESOURCECLASS_LUXURY");
    if (!technology) return;
    if (technology->GetTypeHash() == requiredIndustryTechHash) {
        for (const GameCore::Definition::Resource * resource : resources) {
            if (resource->GetResourceClassTypeHash() != luxuryHash) continue;
            if (!CanHaveIndustry(player->GetID(),
                    static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), nullptr)) continue;
            Localization::String message;
            message = Localization::Lookup("LOC_NOTIFICATION_INDUSTRY_OPPORTUNITY_MESSAGE");
            Localization::String summary;
            summary = Localization::Lookup("LOC_NOTIFICATION_INDUSTRY_OPPORTUNITY_SUMMARY");
            summary << Context::Globals::GetParameters()->INDUSTRY_NUM_REQUIRED_RESOURCES();
            ::String::Basic icon("[ICON_");
            icon.Append(resource->GetTypeName());
            icon.AppendLiteral<2>("]");
            summary << icon.c_str();
            summary << resource->GetName();
            Reporting::Notification::Send(
                player->GetID(), 0xa31cad92u,
                message, summary, Data::TypedVariantVectorMap(nullptr));
        }
    }
    if (technology->GetTypeHash() == requiredCorporationTechHash) {
        for (const GameCore::Definition::Resource * resource : resources) {
            if (resource->GetResourceClassTypeHash() != luxuryHash) continue;
            if (!CanHaveCorporation(player->GetID(),
                    static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), nullptr)) continue;
            Localization::String message;
            message = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_MESSAGE");
            Localization::String summary;
            summary = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_OPPORTUNITY_SUMMARY");
            summary << Context::Globals::GetParameters()->CORPORATION_NUM_REQUIRED_RESOURCES();
            ::String::Basic icon("[ICON_");
            icon.Append(resource->GetTypeName());
            icon.AppendLiteral<2>("]");
            summary << icon.c_str();
            summary << resource->GetName();
            Reporting::Notification::Send(
                player->GetID(), 0x9f2162f6u,
                message, summary, Data::TypedVariantVectorMap(nullptr));
        }
    }
}

// Linux XP2 RVA 0x26471e0
void Manager::HandleLogging(::String::Basic eventType, GameCore::ResourceTypes resource, int amount,
                            GameCore::PlayerTypes player) {
    auto* log = Context::Globals::GetLogging()->GetLogFile(0x3a65e180u);
    if (log && log->IsEnabled() && resource != GameCore::ResourceTypes::NO_RESOURCE) {
        const auto* resourceInfo = Definitions::GetResourceDefinitions().At(static_cast<uint>(resource));
        log->Message("%d, %s, %s, %d, %s", Context::Globals::GetGame()->GetCurrentGameTurn(),
                     eventType.c_str(), resourceInfo->GetName(), amount,
                     GameCore::Player::Manager::GetInstance().GetCivilizationName(player));
    }
}

// Linux XP2 RVA 0x2648ce0
void Manager::FoundCorporation(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    if (player != GameCore::PlayerTypes::NO_PLAYER && location.IsValid()) {
        const GameCore::Map::Instance * map = Context::Globals::GetMap();
        const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
        const GameCore::ResourceTypes resource = plot->GetResourceType();
        if (resource != GameCore::ResourceTypes::NO_RESOURCE) {
            for (auto* it = m_aPlayerCorporations.edit().begin(); it != m_aPlayerCorporations.edit().end();) {
                bool mustIncrementIterator = true;
                if (it->m_eResource == resource) {
                    const GameCore::PlayerTypes previousOwner = it->m_ePlayer;
                    GameCore::PlotCoord previousLocation = it->m_kLocation;
                    ::String::BasicU8 corporationName = it->m_sName;
                    const GameCore::ImprovementTypes improvement =
                        map->GetPlot(previousLocation)->GetImprovementType();
                    if (improvement != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
                        // The callback removes the current corporation.
                        mustIncrementIterator = false;
                        GameCore::Map::Improvement::Builder & builder =
                            Context::Globals::EditMap()->GetImprovementBuilder();
                        builder.SetImprovementType(previousLocation.x, previousLocation.y,
                                                   GameCore::ImprovementTypes::NO_IMPROVEMENT, previousOwner,
                                                   GameCore::DirectionTypes::NO_DIRECTION, false);
                        const int controlled = GetNumControlledResources(previousOwner, resource);
                        Reporting::Event::Send(0x92fe2b1fu,
                                               previousLocation, static_cast<int>(previousOwner),
                                               static_cast<int>(resource), controlled);
                        const GameCore::Definition::Resource * resourceInfo =
                            Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
                        if (resourceInfo) {
                            Localization::String message;
                            message = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_LOST_MESSAGE");
                            Localization::String summary;
                            summary = Localization::Lookup("LOC_NOTIFICATION_CORPORATION_LOST_SUMMARY");
                            const GameCore::CivilizationTypes civilizationType =
                                Context::Globals::GetPlayer(player).GetCivilizationType();
                            const GameCore::Definition::Civilization * civilization =
                                Definitions::GetCivilizationDefinitions().Find(static_cast<unsigned int>(civilizationType));
                            if (civilization) summary << civilization->GetName();
                            ::String::Basic resourceIcon("[ICON_");
                            resourceIcon.Append(resourceInfo->GetTypeName());
                            resourceIcon.AppendLiteral<2>("]");
                            summary << resourceIcon.c_str();
                            summary << resourceInfo->GetName();
                            summary << corporationName.c_str();
                            Reporting::Notification::Send(
                                previousOwner, 0x4e8a93d6u,
                                previousLocation, message, summary);
                        }
                    }
                }
                if (mustIncrementIterator) ++it;
            }
            PlayerCorporation corporation;
            corporation.m_ePlayer = player;
            corporation.m_eResource = resource;
            corporation.m_bDisabled = false;
            corporation.m_kLocation = location;
            m_aPlayerCorporations.edit().push_back(corporation);
            const int controlled = GetNumControlledResources(player, resource);
            Reporting::Event::Send(0xe5612b81u, location,
                                   static_cast<int>(player), static_cast<int>(resource), controlled);
        }
    }
}

// Linux XP2 RVA 0x2649140
bool Manager::CanHaveIndustry(GameCore::PlayerTypes player, GameCore::ResourceTypes resource,
                              GameCore::Unit::Operations::ResultsType * results) const {
    if (player != GameCore::PlayerTypes::NO_PLAYER && IsAllowedToUse(player)) {
        for (const PlayerIndustry industry : m_aPlayerIndustries.get()) {
            if (industry.m_ePlayer == player && industry.m_eResource == resource) {
                if (results) {
                    Localization::String message = Localization::Lookup(
                        "LOC_HUD_UNIT_ACTION_INDUSTRY_INVALID_ALREADY_HAVE_RESOURCE_INDUSTRY");
                    Reporting::AddString(*results, 0x87150719u, message);
                }
                return false;
            }
        }
        for (const PlayerCorporation corporation : m_aPlayerCorporations.get()) {
            if (corporation.m_ePlayer == player && corporation.m_eResource == resource) {
                if (results) {
                    Localization::String message = Localization::Lookup(
                        "LOC_HUD_UNIT_ACTION_INDUSTRY_INVALID_ALREADY_HAVE_RESOURCE_CORPORATION");
                    Reporting::AddString(*results, 0x87150719u, message);
                }
                return false;
            }
        }
        const auto& resourceInfo =
            Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
        const GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(player);
        const GameCore::Player::Techs & kPlayerTechs = kPlayer.GetTechs();
        const GameCore::Definition::TechnologyCollection & technologies =
            Definitions::GetTechnologyDefinitions();
        const unsigned int requiredIndustryTechHash = Utilities::MakeHash("TECH_CURRENCY");
        auto requiredTech = std::find_if(technologies.begin(), technologies.end(),
            [&requiredIndustryTechHash](const GameCore::Definition::Technology * const & technology) {
                return technology->GetTypeHash() == requiredIndustryTechHash;
            });
        bool bHasTech = false;
        if (requiredTech != technologies.end())
            bHasTech = kPlayerTechs.HasTech(
                static_cast<GameCore::TechTypes>((*requiredTech)->GetCollectionIndex()));
        if (!bHasTech) return false;
        if (resource != GameCore::ResourceTypes::NO_RESOURCE &&
            static_cast<int>(resource) < m_iNumResources) {
            // Reset sizes the player rows from the dense definition collection.
            const unsigned int playerIndex = static_cast<unsigned int>(player);
            if (playerIndex < m_aPlayerControlledResources.get().size()) {
                const auto& controlledResources = m_aPlayerControlledResources.get()[playerIndex];
                const unsigned int resourceIndex = static_cast<unsigned int>(resource);
                if (resourceIndex < controlledResources.size()) {
                    const unsigned int luxuryHash = Utilities::MakeHash("RESOURCECLASS_LUXURY");
                    const unsigned int classHash = Utilities::MakeHash(resourceInfo->GetResourceClassType());
                    const int required = Context::Globals::GetParameters()->INDUSTRY_NUM_REQUIRED_RESOURCES();
                    if (controlledResources[resourceIndex] >= required && luxuryHash == classHash) return true;
                    if (results) {
                        if (luxuryHash == classHash) {
                            Localization::String message = Localization::Lookup(
                                "LOC_HUD_UNIT_ACTION_INDUSTRY_INVALID_RESOURCE_AMOUNT");
                            message << required;
                            message << controlledResources[resourceIndex];
                            Reporting::AddString(*results, 0x87150719u, message);
                        } else {
                            Localization::String message = Localization::Lookup(
                                "LOC_HUD_UNIT_ACTION_INDUSTRY_INVALID_RESOURCE_CLASS");
                            Reporting::AddString(*results, 0x87150719u, message);
                        }
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x264a730
bool Manager::CanCreateIndustryAt(
    GameCore::PlayerTypes player, GameCore::ImprovementTypes improvementType,
    const GameCore::Map::Plot::Instance * plot,
    GameCore::Unit::Operations::ResultsType * results) const {
    if (!IsAllowedToUse(player)) return false;
    if (player != GameCore::PlayerTypes::NO_PLAYER && plot) {
        if (plot->GetOwner() != player) return false;
        const GameCore::ResourceTypes resource = plot->GetResourceType();
        if (CanHaveIndustry(player, resource, results)) {
            const GameCore::Player::CityID owningCity = plot->GetCityAttributes().GetOwningCity();
            const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(owningCity);
            if (improvementType != GameCore::ImprovementTypes::NO_IMPROVEMENT && city != nullptr) {
                const GameCore::Map::Instance & map = Map::GetInstance();
                const GameCore::Map::CityPlots & cityPlots = map.GetCityPlots();
                GameCore::Map::CityPlotArray plots;
                cityPlots.GetPurchasedPlots(owningCity, plots);
                for (int plotIndex : plots) {
                    const GameCore::Map::Plot::Instance * cityPlot = map.GetPlot(plotIndex);
                    if (cityPlot) {
                        GameCore::Player::CityID cityID = cityPlot->GetCityAttributes().GetOwningCity();
                        if (cityID.GetPlayer() != player || cityID.GetID() != city->GetID()) {
                            continue;
                        }
                        GameCore::ImprovementTypes cityImprovement = cityPlot->GetImprovementType();
                        if (cityImprovement == GameCore::ImprovementTypes::NO_IMPROVEMENT) {
                            continue;
                        }
                        const auto& cityDefinition =
                            Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(cityImprovement));
                        const auto& cityMode =
                            Definitions::GetImprovement_MODEDefinitions().Find(cityDefinition->GetTypeHash());
                        if (cityMode) {
                            if (cityMode->IsIndustry() || cityMode->IsCorporation()) {
                                if (results) {
                                    Localization::String message = Localization::Lookup(
                                        "LOC_HUD_UNIT_ACTION_INDUSTRY_INVALID_ALREADY_HAVE_CITY_INDUSTRY");
                                    Reporting::AddString(*results, 0x87150719u, message);
                                }
                                return false;
                            }
                        }
                    }
                }
                const auto& improvement =
                    Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
                const auto& mode =
                    Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
                if (mode && mode->IsIndustry()) {
                    const auto& validResources = improvement->GetValidResources();
                    for (const auto* validResource : validResources) {
                        const auto type = static_cast<GameCore::ResourceTypes>(
                            validResource->GetResourceReference()->GetCollectionIndex());
                        if (type == resource) return true;
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x264ad20
bool Manager::CanCreateNewProduct(
    GameCore::PlayerTypes, GameCore::ResourceTypes resourceType) const {
    const GameCore::Definition::Resource * resource =
        Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resourceType));
    const int resourceTypeHash = resource->GetTypeHash();
    const GameCore::Definition::GreatWorkCollection & greatWorks = Definitions::GetGreatWorkDefinitions();
    const GameCore::Definition::GreatWork_ImprovementTypeCollection & mappings =
        Definitions::GetGreatWork_ImprovementTypeDefinitions();
    int matchingProducts = 0;
    for (auto* const& greatWork : greatWorks) {
        if (GameCore::Definition::Utility::NameToGreatWorkObjectType(
                greatWork->GetGreatWorkObjectTypeHash()) !=
            GameCore::GREATWORKOBJECT_PRODUCT) continue;
        if (GameCore::Game::Culture::Get().HasGreatWorkBeenCreated(
                static_cast<GameCore::GreatWorkTypes>(greatWork->GetCollectionIndex()))) continue;
        const GameCore::Definition::GreatWork_ImprovementType * mapping =
            mappings.Find(greatWork->GetTypeHash());
        if (!mapping) continue;
        mapping->GetResourceTypeHash();
        matchingProducts += mapping->GetResourceTypeHash() == resourceTypeHash;
    }
    return matchingProducts > 0;
}

// Linux XP2 RVA 0x264b5d0
bool Manager::HasAvailableBuildingForProduct(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    const GameCore::Player::Instance & playerInstance = Context::Globals::GetPlayer(player);
    const GameCore::Player::Cities & cities = playerInstance.GetCities();
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator city = cities.begin();
    const RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator end = cities.end();
    for (; city != end; ++city) {
        const GameCore::City::Instance & cityInstance = *city;
        if (cityInstance.GetBuildings().GetNumFreeSlots(
                GameCore::GREATWORKSLOT_PRODUCT) > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x264ae20
bool Manager::GrantRandomProduct(
    GameCore::PlayerTypes actingPlayer, GameCore::City::Instance * origin,
    GameCore::ResourceTypes resourceType) {
    auto random = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    GameCore::Utilities::WeightedVector<int, 1> candidates;
    const uint32_t resourceTypeHash =
        Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resourceType))->GetTypeHash();
    [[maybe_unused]] const auto& improvementDefinitions = Definitions::GetImprovementDefinitions();
    [[maybe_unused]] const auto& improvementModeDefinitions = Definitions::GetImprovement_MODEDefinitions();
    const GameCore::Definition::GreatWorkCollection & greatWorks = Definitions::GetGreatWorkDefinitions();
    const GameCore::Definition::GreatWork_ImprovementTypeCollection & mappings =
        Definitions::GetGreatWork_ImprovementTypeDefinitions();
    if (origin) {
        for (auto* const& greatWork : greatWorks) {
            if (GameCore::Definition::Utility::NameToGreatWorkObjectType(
                    greatWork->GetGreatWorkObjectTypeHash()) !=
                GameCore::GREATWORKOBJECT_PRODUCT) continue;
            if (GameCore::Game::Culture::Get().HasGreatWorkBeenCreated(
                    static_cast<GameCore::GreatWorkTypes>(greatWork->GetCollectionIndex()))) continue;
            const GameCore::Definition::GreatWork_ImprovementType * mapping =
                mappings.Find(greatWork->GetTypeHash());
            if (!mapping) continue;
            [[maybe_unused]] const uint32_t greatWorkResourceHash = mapping->GetResourceTypeHash();
            if (static_cast<uint32_t>(mapping->GetResourceTypeHash()) != resourceTypeHash) continue;
            candidates.push_back(static_cast<int>(greatWork->GetCollectionIndex()), 1);
        }
        if (candidates.size() > 0) {
            const int selected = candidates.ChooseAtRandom(&random, "Choosing a Corporation Product");
            ::String::Basic corporation("Corporation");
            const int greatWorkIndex = GameCore::Game::Culture::Edit().FindOrAddGreatWork(
                static_cast<GameCore::GreatWorkTypes>(selected));
            GameCore::BuildingTypes building = static_cast<GameCore::BuildingTypes>(-1);
            const GameCore::GreatWorkListIndex listIndex =
                static_cast<GameCore::GreatWorkListIndex>(greatWorkIndex);
            if (origin->GetBuildings().CanAddGreatWork(listIndex, &building)) {
                const int slot = origin->GetBuildings().GetFreeSlot(building);
                if (slot >= 0) {
                    GameCore::Game::Culture & culture = GameCore::Game::Culture::Edit();
                    const int index = culture.FindOrAddGreatWork(
                        static_cast<GameCore::GreatWorkTypes>(selected));
                    culture.SetGreatWorkPlayer(index, actingPlayer);
                    origin->EditBuildings().AddGreatWorkToSlot(
                        static_cast<GameCore::GreatWorkListIndex>(index), building, slot);
                    if (building != static_cast<GameCore::BuildingTypes>(-1)) {
                        auto& gameSignals = Context::Globals::GetGame()->GetSignals();
                        gameSignals.OnGreatWorkAdded.Dispatch(
                            origin, static_cast<GameCore::GreatWorkTypes>(selected));
                        const GameCore::Player::CityID cityID(actingPlayer, origin->GetID());
                        Reporting::Event::Send(
                            0x1a71e9f0u, cityID,
                            origin->GetLocation(), static_cast<int>(building), index);
                        const auto& works = Definitions::GetGreatWorkDefinitions();
                        const auto& buildings = Definitions::GetBuildingDefinitions();
                        Localization::String summary;
                        summary = Localization::Lookup("LOC_NOTIFICATION_PRODUCT_CREATED_SUMMARY");
                        summary << works.At(static_cast<uint>(selected))->GetName();
                        summary << buildings.At(static_cast<uint>(building))->GetName();
                        summary << origin->GetName();
                        Localization::String message;
                        message = Localization::Lookup("LOC_NOTIFICATION_PRODUCT_CREATED_MESSAGE");
                        Reporting::Notification::Send(
                            origin->GetOwner(), 0x3fa86954u,
                            message, summary, Data::TypedVariantVectorMap(nullptr));
                        return true;
                    }
                }
            }
            GameCore::Player::Instance & player = Context::Globals::EditPlayer(origin->GetOwner());
            for (GameCore::City::Instance & cityInstance : player.EditCities()) {
                if (cityInstance.GetID() == origin->GetID()) continue;
                if (cityInstance.GetBuildings().CanAddGreatWork(listIndex, &building)) {
                    const int slot = cityInstance.GetBuildings().GetFreeSlot(building);
                    if (slot >= 0) {
                        cityInstance.EditBuildings().AddGreatWorkToSlot(listIndex, building, slot);
                        if (building != static_cast<GameCore::BuildingTypes>(-1)) {
                            auto& gameSignals = Context::Globals::GetGame()->GetSignals();
                            gameSignals.OnGreatWorkAdded.Dispatch(
                                &cityInstance, static_cast<GameCore::GreatWorkTypes>(selected));
                            const GameCore::Player::CityID cityID(actingPlayer, cityInstance.GetID());
                            Reporting::Event::Send(
                                0x1a71e9f0u, cityID,
                                cityInstance.GetLocation(), static_cast<int>(building), greatWorkIndex);
                            const auto& works = Definitions::GetGreatWorkDefinitions();
                            const auto& buildings = Definitions::GetBuildingDefinitions();
                            Localization::String summary;
                            summary = Localization::Lookup("LOC_NOTIFICATION_PRODUCT_CREATED_SUMMARY");
                            summary << works.At(static_cast<uint>(selected))->GetName();
                            summary << buildings.At(static_cast<uint>(building))->GetName();
                            // The notification still names the originating city.
                            summary << origin->GetName();
                            Localization::String message;
                            message = Localization::Lookup("LOC_NOTIFICATION_PRODUCT_CREATED_MESSAGE");
                            Reporting::Notification::Send(
                                origin->GetOwner(), 0x3fa86954u,
                                message, summary, Data::TypedVariantVectorMap(nullptr));
                            return true;
                        }
                    }
                    break;
                }
            }
        }
    }
    return false;
}

} // namespace GameCore::Game::Economic

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game::Economic {
Manager::~Manager() {}
}

namespace GameCore::Game::Economic {

void Manager::UnsubscribeFromSignals() {
    m_kOnImprovementConstructedHandle.Unsubscribe();
    m_kOnImprovementPillagedHandle.Unsubscribe();
    m_kOnImprovementRepairedHandle.Unsubscribe();
    m_kOnImprovementDestroyedHandle.Unsubscribe();
    m_kOnImprovementDestroyedByUnitHandle.Unsubscribe();
    m_kOnTechResearchedHandle.Unsubscribe();
    m_kOnCityTransferredHandle.Unsubscribe();
    m_kOnResourceVisibilityChanged.Unsubscribe();
}

int Manager::GetNumControlledResources(GameCore::PlayerTypes player,
                                       GameCore::ResourceTypes resource) const {
    return m_aPlayerControlledResources.get()[static_cast<unsigned int>(player)]
        [static_cast<unsigned int>(resource)];
}

void Manager::GetMapResources(eastl::vector<int, eastl::allocator> & buffer) const {
    for (int i = 0; i < m_iNumResources; ++i) {
        int resource = m_aMapResources.get()[static_cast<unsigned int>(i)];
        buffer.push_back(std::move(resource));
    }
}

void Manager::GetResourceMonopolies(
    eastl::vector<ResourceMonopolySummary, eastl::allocator> & buffer) const {
    for (unsigned int i = 0; i < m_aResourceMonopolies.get().size(); ++i)
        buffer.push_back(m_aResourceMonopolies.get()[i]);
}

GameCore::PlayerTypes Manager::GetCorporationPlayer(GameCore::ResourceTypes resource) {
    GameCore::PlayerTypes player = GameCore::PlayerTypes::NO_PLAYER;
    for (PlayerCorporation corporation : m_aPlayerCorporations.get())
        if (corporation.m_eResource == resource) player = corporation.m_ePlayer;
    return player;
}

bool Manager::HasIndustryOf(GameCore::PlayerTypes player, GameCore::ResourceTypes resource) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerIndustry & industry : m_aPlayerIndustries.get())
        if (industry.m_ePlayer == player && industry.m_eResource == resource) return true;
    return false;
}

void Manager::EstablishIndustry(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (resource != GameCore::ResourceTypes::NO_RESOURCE) {
        PlayerIndustry industry;
        industry.m_ePlayer = player;
        industry.m_eResource = resource;
        industry.m_bDisabled = false;
        m_aPlayerIndustries.edit().push_back(industry);
    }
    HandleLogging(::String::Basic("Industry Established"), resource, 2, player);
}

void Manager::DeactivateCorporation(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::ImprovementTypes improvement = plot->GetImprovementType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE ||
        improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    for (PlayerCorporation corporation : m_aPlayerCorporations.edit()) {
        if (corporation.m_ePlayer == player && corporation.m_eResource == resource) {
            corporation.m_bDisabled = true;
            return;
        }
    }
}

void Manager::ReactivateCorporation(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::ImprovementTypes improvement = plot->GetImprovementType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE ||
        improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    for (PlayerCorporation corporation : m_aPlayerCorporations.edit()) {
        if (corporation.m_ePlayer == player && corporation.m_eResource == resource) {
            corporation.m_bDisabled = false;
            return;
        }
    }
}

void Manager::RemoveIndustry(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE) return;
    for (auto iterator = m_aPlayerIndustries.edit().begin();
         iterator != m_aPlayerIndustries.edit().end(); ++iterator) {
        if (iterator->m_ePlayer == player && iterator->m_eResource == resource) {
            m_aPlayerIndustries.edit().erase(iterator);
            return;
        }
    }
}

void Manager::RemoveCorporation(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE) return;
    for (auto iterator = m_aPlayerCorporations.edit().begin();
         iterator != m_aPlayerCorporations.edit().end(); ++iterator) {
        if (iterator->m_ePlayer == player && iterator->m_eResource == resource) {
            m_aPlayerCorporations.edit().erase(iterator);
            return;
        }
    }
}

// Linux XP2 RVA 0x2649e50
void Manager::OnPlotAnnexed(GameCore::PlayerTypes player, GameCore::City::Instance *,
                            GameCore::Map::Plot::Instance * plot, GameCore::Player::CityID) {
    if (player == GameCore::PlayerTypes::NO_PLAYER || !plot) return;
    const GameCore::Player::CityID owningCity = plot->GetCityAttributes().GetOwningCity();
    if (owningCity.GetPlayer() == player) return;
    const GameCore::ImprovementTypes improvementType = plot->GetImprovementType();
    if (improvementType == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    const GameCore::Definition::Improvement * improvement =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    const GameCore::Definition::Improvement_MODE * mode =
        Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
    if (!mode || !mode->IsIndustry() || !HasIndustryOf(player, plot->GetResourceType())) return;
    return Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
        plot->GetLocation().x, plot->GetLocation().y,
        GameCore::ImprovementTypes::NO_IMPROVEMENT, player,
        GameCore::DirectionTypes::NO_DIRECTION, false);
}

// Linux XP2 RVA 0x264a470
bool Manager::HasResourceMonopoly(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    const eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator> & controlled =
        m_aPlayerControlledResources.get();
    const unsigned int playerIndex = static_cast<unsigned int>(player);
    if (playerIndex >= controlled.size()) return false;
    const eastl::vector<int, eastl::allocator> & resources = controlled[playerIndex];
    for (unsigned int i = 0; i < resources.size(); ++i) {
        if (i >= m_aMapResources.get().size()) continue;
        const FixedPointT<8> worldAmount(m_aMapResources.get()[i]);
        if (!(worldAmount > FixedPointT<8>(0))) continue;
        int requiredAmount = 1;
        if (worldAmount > FixedPointT<8>(1)) {
            const float requiredPercent = static_cast<float>(
                Context::Globals::GetParameters()->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE()) * 0.01f;
            requiredAmount = (worldAmount * FixedPointT<8>(requiredPercent)).AsInt();
        }
        if (resources[i] >= requiredAmount) return true;
    }
    return false;
}

// Linux XP2 RVA 0x264abb0
bool Manager::HasIndustry(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerIndustry & industry : m_aPlayerIndustries.get())
        if (industry.m_ePlayer == player) return true;
    return false;
}

// Linux XP2 RVA 0x264ac00
bool Manager::HasCorporation(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerCorporation & corporation : m_aPlayerCorporations.get())
        if (corporation.m_ePlayer == player) return true;
    return false;
}

// Linux XP2 RVA 0x264acc0
bool Manager::CityHasImprovementType(const GameCore::City::Instance * city,
                                     GameCore::ImprovementTypes improvement) const {
    const int count = static_cast<int>(GameCore::City::CityHexspace::GetNumPlots());
    for (int i = 0; i < count; ++i) {
        const GameCore::Map::Plot::Instance * plot =
            GameCore::City::CityHexspace::GetPlotFromCityIndex(city, i);
        if (!plot) continue;
        const GameCore::ImprovementTypes plotImprovement = plot->GetImprovementType();
        if (plotImprovement == improvement)
            if (plotImprovement != GameCore::ImprovementTypes::NO_IMPROVEMENT) return true;
    }
    return false;
}

// Linux XP2 RVA 0x264b860
bool Manager::IsResourceMonopoly(GameCore::ResourceTypes resource) {
    const int index = static_cast<int>(resource);
    return index < m_aResourceMonopolies.get().size() &&
        m_aResourceMonopolies.get()[index].m_ePlayer != GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x264b8a0
GameCore::PlayerTypes Manager::GetResourceMonopolyPlayer(GameCore::ResourceTypes resource) {
    const int index = static_cast<int>(resource);
    return index < m_aResourceMonopolies.get().size()
        ? m_aResourceMonopolies.get()[index].m_ePlayer : GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x264bbe0
const ::String::BasicU8 Manager::GetCorporationName(GameCore::PlayerTypes player,
                                                    GameCore::ResourceTypes resource) const {
    for (PlayerCorporation corporation : m_aPlayerCorporations.get())
        if (corporation.m_ePlayer == player && corporation.m_eResource == resource &&
            corporation.m_sName != String::Base<String::UTF8>::EmptyString)
            return corporation.m_sName;
    return ::String::BasicU8(String::Base<String::UTF8>::EmptyString);
}

} // namespace GameCore::Game::Economic

// Linux XP2 RVA 0x264bd80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::ResourceMonopolySummary & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x264bdd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::PlayerIndustry & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x264be20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Economic::PlayerCorporation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Game::Economic {

PlayerCorporation::PlayerCorporation()
    : m_ePlayer(GameCore::PlayerTypes::NO_PLAYER),
      m_eResource(GameCore::ResourceTypes::NO_RESOURCE),
      m_bDisabled(false),
      m_kLocation(),
      m_sName(String::Base<String::UTF8>::EmptyString) {}
}
namespace GameCore::Game::Economic {
inline AutoVariableString PlayerCorporation::toString() const {
    AutoVariableString text;
    text += "m_ePlayer: ";
    text << m_ePlayer;
    text += "m_eResource: ";
    text << m_eResource;
    text += "m_bDisabled: ";
    text << m_bDisabled;
    text += "m_kLocation: ";
    text << m_kLocation;
    text += "m_sName: ";
    text += m_sName.c_str();
    return text;
}

// Linux XP2 RVA 0x26472c0
void Manager::RecalculateValues() {
    if (!IsActive()) return;
    CalculatePlayerControlledResources();
    CalculateResourceMonopolies();
}

// Linux XP2 RVA 0x26481c0
void Manager::OnImprovementPillaged(GameCore::Map::Plot::Instance * plot,
                                    GameCore::ImprovementTypes improvementType) {
    RecalculateValues();
    const GameCore::Definition::Improvement * improvement =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    if (!plot || !improvement) return;
    const GameCore::PlayerTypes player = plot->GetOwner();
    const GameCore::Definition::Improvement_MODE * mode =
        Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
    if (!mode) return;
    if (mode->IsIndustry()) DeactivateIndustry(player, plot->GetLocation());
    else if (mode->IsCorporation()) DeactivateCorporation(player, plot->GetLocation());
}

// Linux XP2 RVA 0x2648290
void Manager::OnImprovementRepaired(GameCore::Map::Plot::Instance * plot,
                                    GameCore::ImprovementTypes improvementType) {
    RecalculateValues();
    const GameCore::Definition::Improvement * improvement =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    if (!plot || !improvement) return;
    const GameCore::PlayerTypes player = plot->GetOwner();
    const GameCore::Definition::Improvement_MODE * mode =
        Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
    if (!mode) return;
    if (mode->IsIndustry()) ReactivateIndustry(player, plot->GetLocation());
    else if (mode->IsCorporation()) ReactivateCorporation(player, plot->GetLocation());
}

// Linux XP2 RVA 0x2648360
void Manager::OnImprovementDestroyed(GameCore::Map::Plot::Instance * plot,
                                     GameCore::PlayerTypes,
                                     GameCore::ImprovementTypes improvementType, bool) {
    RecalculateValues();
    const GameCore::Definition::Improvement * improvement =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    if (!plot || !improvement) return;
    const GameCore::PlayerTypes player = plot->GetOwner();
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    (void)resource;
    const GameCore::Definition::Improvement_MODE * mode =
        Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
    if (!mode) return;
    if (mode->IsIndustry()) RemoveIndustry(player, plot->GetLocation());
    else if (mode->IsCorporation()) RemoveCorporation(player, plot->GetLocation());
}

// Linux XP2 RVA 0x2648440
void Manager::OnImprovementDestroyedByUnit(GameCore::ImprovementTypes improvementType,
                                           const GameCore::Unit::Instance * unit) {
    RecalculateValues();
    const GameCore::Definition::Improvement * improvement =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    if (!unit || !improvement) return;
    const GameCore::PlayerTypes player = unit->GetOwner();
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(unit->GetLocation());
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::Definition::Improvement_MODE * mode =
        Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
    if (!mode) return;
    if (mode->IsIndustry()) {
        if (!CanHaveIndustry(player, resource, nullptr))
            RemoveIndustry(player, plot->GetLocation());
    } else if (mode->IsCorporation()) {
        if (!CanHaveCorporation(player, resource, nullptr))
            RemoveCorporation(player, plot->GetLocation());
    }
}

// Linux XP2 RVA 0x2648a80
void Manager::OnCityTransferred(const GameCore::City::Instance * city,
                                GameCore::PlayerTypes player,
                                GameCore::CityTransferTypes) {
    if (!city || player == GameCore::PlayerTypes::NO_PLAYER) return;
    const int numPlots = static_cast<int>(GameCore::City::CityHexspace::GetNumPlots());
    for (int i = 0; i < numPlots; ++i) {
        const GameCore::Map::Plot::Instance * plot =
            GameCore::City::CityHexspace::GetPlotFromCityIndex(city, i);
        if (!plot) continue;
        const GameCore::Player::CityID owningCity = plot->GetCityAttributes().GetOwningCity();
        if (owningCity.GetPlayer() == player) continue;
        const GameCore::ImprovementTypes improvementType = plot->GetImprovementType();
        if (improvementType == GameCore::ImprovementTypes::NO_IMPROVEMENT) continue;
        const GameCore::Definition::Improvement * improvement =
            Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
        const GameCore::Definition::Improvement_MODE * mode =
            Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
        if (mode && mode->IsIndustry() && HasIndustryOf(player, plot->GetResourceType()))
            Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
                plot->GetLocation().x, plot->GetLocation().y,
                GameCore::ImprovementTypes::NO_IMPROVEMENT, player,
                GameCore::DirectionTypes::NO_DIRECTION, false);
    }
}

// Linux XP2 RVA 0x2648c00
void Manager::OnResourceVisibilityChanged(GameCore::Player::Instance * player,
                                          GameCore::ResourceTypes resource) {
    if (player && resource != GameCore::ResourceTypes::NO_RESOURCE) RecalculateValues();
}

// Linux XP2 RVA 0x26494f0
bool Manager::CanHaveCorporation(GameCore::PlayerTypes player, GameCore::ResourceTypes resource,
                                 GameCore::Unit::Operations::ResultsType * results) const {
    if (player != GameCore::PlayerTypes::NO_PLAYER && resource != GameCore::ResourceTypes::NO_RESOURCE &&
        IsAllowedToUse(player)) {
        for (const PlayerCorporation & corporation : m_aPlayerCorporations.get()) {
            if (corporation.m_eResource != resource) continue;
            if (corporation.m_ePlayer == player) {
                if (results) {
                    Localization::String message = Localization::Lookup(
                        "LOC_HUD_UNIT_ACTION_CORPORATION_INVALID_ALREADY_HAVE_RESOURCE_CORPORATION");
                    Reporting::AddString(*results, 0x87150719u, message);
                }
                return false;
            }

            const int iCurrentOwnerControlled = GetNumControlledResources(corporation.m_ePlayer, resource);
            const int iPotentialOwnerControlled = GetNumControlledResources(player, resource);
            if (iCurrentOwnerControlled >= iPotentialOwnerControlled) {
                if (results) {
                    Localization::String message = Localization::Lookup(
                        "LOC_HUD_UNIT_ACTION_CORPORATION_INVALID_RESOURCE_AMOUNT_TO_STEAL");
                    message << iCurrentOwnerControlled;
                    message << iPotentialOwnerControlled;
                    Reporting::AddString(*results, 0x87150719u, message);
                }
                return false;
            }
        }
        bool bHasIndustry = false;
        for (const PlayerIndustry & industry : m_aPlayerIndustries.get()) {
            if (industry.m_ePlayer == player && industry.m_eResource == resource) {
                bHasIndustry = true;
                break;
            }
        }
        if (!bHasIndustry) {
            if (results) {
                Localization::String message = Localization::Lookup(
                    "LOC_HUD_UNIT_ACTION_CORPORATION_INVALID_NEED_RESOURCE_INDUSTRY");
                Reporting::AddString(*results, 0x87150719u, message);
            }
            return false;
        }
        const auto& resourceInfo =
            Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
        const GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(player);
        const GameCore::Player::Techs & kPlayerTechs = kPlayer.GetTechs();
        if (!resourceInfo) return false;
        const GameCore::Definition::TechnologyCollection & technologies =
            Definitions::GetTechnologyDefinitions();
        const unsigned int requiredCorporationTechHash = Utilities::MakeHash("TECH_ECONOMICS");
        auto requiredTech = std::find_if(technologies.begin(), technologies.end(),
            [&requiredCorporationTechHash](const GameCore::Definition::Technology * const & technology) {
                return technology->GetTypeHash() == requiredCorporationTechHash;
            });
        bool bHasTech = false;
        if (requiredTech != technologies.end())
            bHasTech = kPlayerTechs.HasTech(
                static_cast<GameCore::TechTypes>((*requiredTech)->GetCollectionIndex()));
        if (bHasTech) {
            const auto & controlledResources = m_aPlayerControlledResources.get()[static_cast<unsigned int>(player)];
            const unsigned int resourceIndex = static_cast<unsigned int>(resource);
            if (resourceIndex < controlledResources.size()) {
                const unsigned int luxuryHash = Utilities::MakeHash("RESOURCECLASS_LUXURY");
                const unsigned int classHash = Utilities::MakeHash(resourceInfo->GetResourceClassType());
                if (luxuryHash == classHash) {
                    int iNumResourcesRequired = Context::Globals::GetParameters()->CORPORATION_NUM_REQUIRED_RESOURCES();
                    if (GetNumResourceType(resource) < iNumResourcesRequired)
                        iNumResourcesRequired = GetNumResourceType(resource);
                    if (controlledResources[resourceIndex] >= iNumResourcesRequired) return true;
                    if (results) {
                        Localization::String message = Localization::Lookup(
                            "LOC_HUD_UNIT_ACTION_CORPORATION_INVALID_RESOURCE_AMOUNT");
                        message << iNumResourcesRequired;
                        message << controlledResources[resourceIndex];
                        Reporting::AddString(*results, 0x87150719u, message);
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2649940
void Manager::DeactivateIndustry(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::ImprovementTypes improvement = plot->GetImprovementType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE ||
        improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    for (PlayerIndustry & industry : m_aPlayerIndustries.edit())
        if (industry.m_ePlayer == player && industry.m_eResource == resource)
            return;
}

// Linux XP2 RVA 0x2649ad0
void Manager::ReactivateIndustry(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::ImprovementTypes improvement = plot->GetImprovementType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE ||
        improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    for (PlayerIndustry & industry : m_aPlayerIndustries.edit())
        if (industry.m_ePlayer == player && industry.m_eResource == resource)
            return;
}

// Linux XP2 RVA 0x264a0c0
void Manager::GetPlayerCorporations(PlayerCorporationArray & buffer) const {
    buffer.clear();
    for (PlayerCorporation itr : m_aPlayerCorporations.get()) {
        PlayerCorporation corp;
        corp.m_ePlayer = itr.m_ePlayer;
        corp.m_eResource = itr.m_eResource;
        corp.m_bDisabled = itr.m_bDisabled;
        corp.m_kLocation = itr.m_kLocation;
        corp.m_sName = itr.m_sName;
        buffer.push_back(corp);
    }
}

// Linux XP2 RVA 0x264a1b0
bool Manager::CityHasResourceCorporation(
    const GameCore::City::Instance * city, GameCore::ResourceTypes resource, bool finalCheck,
    GameCore::City::Operations::ResultsType * results) const {
    if (city) {
        const GameCore::Map::Instance & map = Map::GetInstance();
        const GameCore::Map::CityPlots & cityPlots = map.GetCityPlots();
        GameCore::Map::CityPlotArray plots;
        GameCore::Player::CityID cityID(city->GetOwner(), city->GetID());
        cityPlots.GetPurchasedPlots(cityID, plots);
        const uint corporationHash = Utilities::MakeHash("IMPROVEMENT_CORPORATION");
        const GameCore::ImprovementTypes corporationImprovement =
            GameCore::Types::GetIndexT<GameCore::ImprovementTypes>(GameCore::HashID(corporationHash));
        for (int plotIndex : plots) {
            const GameCore::Map::Plot::Instance * plot = map.GetPlot(plotIndex);
            if (plot) {
                const GameCore::Map::Improvement::Instance improvement = plot->GetImprovement();
                if (improvement.GetType() == corporationImprovement) {
                    const GameCore::ResourceTypes plotResource = plot->GetResourceType();
                    if (resource != GameCore::ResourceTypes::NO_RESOURCE && plotResource == resource) {
                        if (finalCheck && improvement.IsPillaged()) {
                            if (results) {
                                Localization::String message = Localization::Lookup(
                                    "LOC_PROJECT_FAILED_PRODUCT_CORPORATION_PILLAGED");
                                Reporting::AddString(*results, 0x87150719u, message);
                            }
                            return false;
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x264a3e0
bool Manager::IsAllowedToUse(GameCore::PlayerTypes player) const {
    if (!IsActive()) return false;
    if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
        if (!Player::Manager::Get().IsHuman(player)) return true;
        const GameCore::AllowanceTypes allowance =
            Capabilities::Manager::Get().GetAllowance(player, 0x10c40410u);
        return allowance == GameCore::AllowanceTypes::Full ||
               allowance == GameCore::AllowanceTypes::View;
    }
    const GameCore::PlayerTypes local = Game::GetInstance().GetLocalPlayer();
    if (local == GameCore::PlayerTypes::NO_PLAYER) return true;
    return Capabilities::Manager::Get().GetAllowance(local, 0x10c40410u) ==
        GameCore::AllowanceTypes::Full;
}

// Linux XP2 RVA 0x264a5c0
bool Manager::HasResourceMonopolyOf(GameCore::PlayerTypes player,
                                    GameCore::ResourceTypes resource) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    if (resource == GameCore::ResourceTypes::NO_RESOURCE) return false;
    const int resourceIndex = static_cast<int>(resource);
    if (resourceIndex < m_iNumResources) {
        const GameCore::Definition::Resource * definition =
            Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resourceIndex));
        const unsigned int luxuryClassHash = Utilities::MakeHash("RESOURCECLASS_LUXURY");
        if (definition && definition->GetResourceClassTypeHash() != luxuryClassHash) return false;
        const FixedPointT<8> worldAmount(m_aMapResources.get()[static_cast<unsigned int>(resourceIndex)]);
        if (worldAmount > FixedPointT<8>(0)) {
            int minimumControlledAmount = 1;
            if (worldAmount > FixedPointT<8>(1)) {
                const float requiredPercent = static_cast<float>(
                    Context::Globals::GetParameters()->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE()) * 0.01f;
                minimumControlledAmount = (worldAmount * FixedPointT<8>(requiredPercent)).Ceil();
            }
            if (static_cast<unsigned int>(player) < m_aPlayerControlledResources.get().size()) {
                const auto& resources = m_aPlayerControlledResources.get()[static_cast<unsigned int>(player)];
                if (static_cast<unsigned int>(resourceIndex) < resources.size()) {
                    if (resources[static_cast<unsigned int>(resourceIndex)] >= minimumControlledAmount)
                        return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x264aa30
bool Manager::CanFoundCorporationAt(
    GameCore::PlayerTypes player, GameCore::ImprovementTypes improvementType,
    const GameCore::Map::Plot::Instance * plot,
    GameCore::Unit::Operations::ResultsType * results) const {
    if (!IsAllowedToUse(player)) return false;
    if (player == GameCore::PlayerTypes::NO_PLAYER || !plot) return false;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (!CanHaveCorporation(player, resource, results)) return false;
    const GameCore::ImprovementTypes currentImprovement = plot->GetImprovementType();
    if (currentImprovement == GameCore::ImprovementTypes::NO_IMPROVEMENT ||
        plot->IsImprovementPillaged()) return false;
    const GameCore::Definition::Improvement * currentDefinition =
        Definitions::GetImprovementDefinitions().Find(static_cast<unsigned int>(currentImprovement));
    if (!currentDefinition) return false;
    const GameCore::Definition::Improvement_MODE * currentMode =
        Definitions::GetImprovement_MODEDefinitions().Find(currentDefinition->GetTypeHash());
    if (!currentMode || !currentMode->IsIndustry() ||
        improvementType == GameCore::ImprovementTypes::NO_IMPROVEMENT) return false;
    const GameCore::Definition::Improvement * improvement =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    const GameCore::Definition::Improvement_MODE * mode =
        Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
    if (!mode || !mode->IsCorporation()) return false;
    for (const GameCore::Definition::Improvement_ValidResource * validResource : improvement->GetValidResources())
        if (validResource->GetResourceReference()->GetCollectionIndex() ==
            static_cast<unsigned int>(resource)) return true;
    return false;
}

// Linux XP2 RVA 0x264ac50
bool Manager::HasCorporationOf(GameCore::PlayerTypes player, GameCore::ResourceTypes resource) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerCorporation & corporation : m_aPlayerCorporations.get())
        if (corporation.m_ePlayer == player && corporation.m_eResource == resource) return true;
    return false;
}

// Linux XP2 RVA 0x264b680
void Manager::GetPlayerControlledResources(PlayerResourceArray & buffer) const {
    buffer.clear();
    const eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator> & controlled =
        m_aPlayerControlledResources.get();
    buffer.resize(static_cast<unsigned int>(controlled.size()));
    for (uint i = 0; i < controlled.size(); ++i) {
        buffer[i].resize(static_cast<unsigned int>(controlled[i].size()));
        for (uint j = 0; j < controlled[i].size(); ++j)
            buffer[i][j] = controlled[i][j];
    }
}

// Linux XP2 RVA 0x264b790
int Manager::GetNumIndustries(GameCore::PlayerTypes player, bool activeOnly) const {
    int count = 0;
    for (const PlayerIndustry & industry : m_aPlayerIndustries.get())
        if (industry.m_ePlayer == player) ++count;
    return count;
}

// Linux XP2 RVA 0x264b7e0
int Manager::GetNumCorporations(GameCore::PlayerTypes player, bool activeOnly) const {
    int count = 0;
    for (PlayerCorporation corporation : m_aPlayerCorporations.get())
        if (corporation.m_ePlayer == player) ++count;
    return count;
}

// Linux XP2 RVA 0x264b8e0
int Manager::GetGoldFromMonopolies(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return 0;
    int goldAmount = 0;
    for (uint i = 0; i < m_aResourceMonopolies.get().size(); ++i) {
        const ResourceMonopolySummary & summary =
            m_aResourceMonopolies.get()[i];
        if (summary.m_ePlayer != player) continue;
        int baseAmount = Context::Globals::GetParameters()->MONOPOLY_GOLD_BASE_AMOUNT();
        const int resourceAmount = m_aResourceMonopolies.get()[i].m_iResourceAmount;
        const int worldAmount = GetNumResourceType(static_cast<GameCore::ResourceTypes>(i));
        if (worldAmount <= 0) continue;
        const int percent = resourceAmount * 100 / worldAmount;
        if (percent >= Context::Globals::GetParameters()->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MED())
            baseAmount = Context::Globals::GetParameters()->MONOPOLY_GOLD_MED_AMOUNT();
        if (percent >= Context::Globals::GetParameters()->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MAX())
            baseAmount = Context::Globals::GetParameters()->MONOPOLY_GOLD_MAX_AMOUNT();
        goldAmount += baseAmount;
    }
    int partners = 0;
    const GameCore::Player::Manager & players = GameCore::Player::Manager::GetInstance();
    for (GameCore::PlayerTypes major : players.GetAliveMajorIDs())
        if (major != player && GameCore::Trade::Manager::Get().HasRouteTo(player, major)) ++partners;
    if (goldAmount > 0)
        goldAmount += partners * Context::Globals::GetParameters()->MONOPOLY_GOLD_FROM_FOREIGN_TRADE();
    return goldAmount;
}

// Linux XP2 RVA 0x264ba80
int Manager::GetTourismFromMonopolies(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return 0;
    int tourismAmount = 0;
    for (uint i = 0; i < m_aResourceMonopolies.get().size(); ++i) {
        const ResourceMonopolySummary & summary =
            m_aResourceMonopolies.get()[i];
        if (summary.m_ePlayer != player) continue;
        const int resourceAmount = m_aResourceMonopolies.get()[i].m_iResourceAmount;
        int multiplier = 1;
        if (HasIndustryOf(player, static_cast<GameCore::ResourceTypes>(i))) multiplier += 2;
        if (HasCorporationOf(player, static_cast<GameCore::ResourceTypes>(i))) multiplier += 2;
        const int amount = multiplier * resourceAmount;
        int foreignCivs = 0;
        const GameCore::Player::Manager & players = GameCore::Player::Manager::GetInstance();
        for (GameCore::PlayerTypes major : players.GetAliveMajorIDs())
            if (major != player &&
                GetNumControlledResources(major, static_cast<GameCore::ResourceTypes>(i)) == 0)
                ++foreignCivs;
        tourismAmount += amount * foreignCivs;
    }
    return tourismAmount;
}

// Linux XP2 RVA 0x264bcd0
void Manager::SetCorporationName(GameCore::PlayerTypes player,
                                 GameCore::ResourceTypes resource,
                                 ::String::BasicU8 name) {
    for (PlayerCorporation & corporation : m_aPlayerCorporations.edit()) {
        if (corporation.m_ePlayer != player || corporation.m_eResource != resource) continue;
        corporation.m_sName = name;
        Reporting::Event::Send(Reporting::Event::Type(0xd924d25eu), corporation.m_kLocation,
                               static_cast<int>(player), static_cast<int>(resource));
        return;
    }
}

} // namespace GameCore::Game::Economic
