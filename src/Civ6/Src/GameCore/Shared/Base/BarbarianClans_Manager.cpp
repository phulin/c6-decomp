#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_UnitCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationTrait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_DisperseClan.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_RaidClan.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Goody_Hut.h"
#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include <algorithm>
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribe.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.parts/GovernorPromotionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInitializationParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.parts/BarbarianAttackForce.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribe.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.parts/BarbarianTribe_MapCondition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.parts/BarbarianTribe_MapConditionSet.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_UnitCondition.parts/BarbarianTribe_UnitCondition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationTrait.parts/CivilizationTrait.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.parts/Difficulty.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.parts/Trait.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_RaidClan.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace Serialization {

static const int CurrentVersion = 3;

// Linux XP2 RVA 0x2636cb0
OStream& operator<<(OStream& stream, const GameCore::Barbarian::ClansManager& value) {
    stream << CurrentVersion;
    stream << value.m_aUniqueUnitClaims;
    stream << value.m_iUniqueUnitClaimCounter;
    return stream;
}

// Linux XP2 RVA 0x2636d00
IStream& operator>>(IStream& stream, GameCore::Barbarian::ClansManager& value) {
    int version;
    stream >> version;
    ReadVersioned(stream, value.m_aUniqueUnitClaims, version, 2, value.m_aUniqueUnitClaims);
    ReadVersioned(stream, value.m_iUniqueUnitClaimCounter, version, 3, 0);
    return stream;
}

// Linux XP2 RVA 0x2636d80
OStream& operator<<(OStream& stream, const GameCore::Barbarian::UniqueUnitClaimData& value) {
    stream << CurrentVersion;
    stream << value.m_eUnitType;
    stream << value.m_iTribeIndex;
    stream << value.m_iTurnClaimed;
    return stream;
}

} // namespace Serialization

namespace GameCore { extern YieldTypes YIELD_GOLD; extern YieldTypes YIELD_FAITH; }
namespace GameCore::Configuration::Player { extern Data::VariantKey Key_SlotStatus; }

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x2637070
void ClansManager::SubscribeToSignals() {
    if (!IsActive()) return;
    auto& kSignals = Context::Globals::GetGame()->GetSignals();
    m_kOnTribeCreated = kSignals.OnBarbarianTribeCreated.Subscribe(
        Message::Slot(this, &ClansManager::OnTribeCreated));
    m_kOnTribeDestroyed = kSignals.OnBarbarianTribeDestroyed.Subscribe(
        Message::Slot(this, &ClansManager::OnTribeDestroyed));
    m_kOnTribeStoleTech = kSignals.OnBarbarianTribeStoleTech.Subscribe(
        Message::Slot(this, &ClansManager::OnTribeStoleTech));
    m_kOnTribeClaimedUniqueUnit = kSignals.OnBarbarianTribeClaimedUniqueUnit.Subscribe(
        Message::Slot(this, &ClansManager::OnTribeClaimedUniqueUnit));
    m_kOnTribeConvertedToCiv = kSignals.OnBarbarianTribeConvertedToCiv.Subscribe(
        Message::Slot(this, &ClansManager::OnTribeConvertedToCiv));
    m_kOnTribeRaided = kSignals.OnBarbarianTribeRaided.Subscribe(
        Message::Slot(this, &ClansManager::OnTribeRaided));
    m_kOnTribeHired = kSignals.OnBarbarianTribeHired.Subscribe(
        Message::Slot(this, &ClansManager::OnTribeHired));
    m_kOnTribeBribed = kSignals.OnBarbarianTribeBribed.Subscribe(
        Message::Slot(this, &ClansManager::OnTribeBribed));
    m_kOnTribeBribeExpired = kSignals.OnBarbarianTribeBribeExpired.Subscribe(
        Message::Slot(this, &ClansManager::OnTribeBribeExpired));
    m_kOnTribeRansomed = kSignals.OnBarbarianTribeUnitRansomed.Subscribe(
        Message::Slot(this, &ClansManager::OnTribeRansomed));
    m_kOnTribeIncited = kSignals.OnBarbarianTribeIncited.Subscribe(
        Message::Slot(this, &ClansManager::OnTribeIncited));
    m_kOnGameTurnEnded = kSignals.OnGameTurnEnded.Subscribe(
        Message::Slot(this, &ClansManager::OnGameTurnEnded));
    m_kOnCityBuilt = kSignals.OnCityBuilt.Subscribe(
        [this](GameCore::City::Instance* pkCity, bool) { OnCityBuilt(pkCity); });
}

// Linux XP2 RVA 0x2638c40
GameCore::BarbarianTribeTypes GameCore::Barbarian::ClansManager::SelectTribeTypeForPlot(
    GameCore::Map::Plot::Instance * pkPlot) const {
    if (!pkPlot) return static_cast<GameCore::BarbarianTribeTypes>(-1);
    GameCore::Utilities::WeightedVector<int, 1> aWeightedValidTribes;
    for (const auto* pkTribeInfo : GameCore::Definitions::GetBarbarianTribeDefinitions()) {
        const auto eTribeType = static_cast<GameCore::BarbarianTribeTypes>(pkTribeInfo->GetCollectionIndex());
        if (int(m_pBarbarianManager->FindTribeOfType(eTribeType, false)) == -1) continue;
        const int iTribeWeight = GetTribePriorityForPlot(eTribeType, pkPlot);
        if (iTribeWeight <= 0) continue;
        const int iWeightedTribe = int(eTribeType);
        aWeightedValidTribes.push_back(iWeightedTribe, iTribeWeight);
    }
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
        &GameCore::Game::Instance::GetRandNum);
    const int iSelectedTribe = aWeightedValidTribes.ChooseByWeight(
        &fcn, "[ClansManager::SelectTribeTypeForPlot] Choosing Weighted Tribe");
    return static_cast<GameCore::BarbarianTribeTypes>(iSelectedTribe);
}

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x2638250
bool GameCore::Barbarian::ClansManager::AttemptTribeClaimUniqueUnit(
    GameCore::Barbarian::Instance * pkTribe) {
    const auto& kUnitInfos = GameCore::Definitions::GetUnitDefinitions();
    int iBestMeleeStrength = 0;
    int iBestRangedStrength = 0;
    for (const auto* pkUnitInfo : kUnitInfos) {
        if (!pkUnitInfo) continue;
        if (!m_pBarbarianManager->CanTribeTrainUnitNow(
                pkTribe->GetTribeIndex(),
                static_cast<GameCore::UnitTypes>(pkUnitInfo->GetCollectionIndex())))
            continue;
        if (iBestMeleeStrength <= pkUnitInfo->GetCombat())
            iBestMeleeStrength = pkUnitInfo->GetCombat();
        if (iBestRangedStrength <= pkUnitInfo->GetRangedCombat())
            iBestRangedStrength = pkUnitInfo->GetRangedCombat();
    }
    if (iBestMeleeStrength <= 0) return false;
    if (iBestRangedStrength <= 0) return false;

    const int iStrengthPctVariance = 100 + GameCore::Context::Globals::GetParameters()
        ->BARBARIAN_CLANS_UNIQUE_UNIT_STRENGTH_RANGE();
    const int iMaxCombatStrength = iBestMeleeStrength * iStrengthPctVariance / 100;
    const int iMaxRangedStrength = iBestRangedStrength * iStrengthPctVariance / 100;
    GameCore::Utilities::WeightedVector<int, 1> aWeightedClaimIndices;
    for (int i = 0; i < int(m_aUniqueUnitClaims.size()); ++i) {
        auto& kClaimData = m_aUniqueUnitClaims[static_cast<uint>(i)];
        if (int(kClaimData.m_eUnitType) == -1 || kClaimData.m_iTribeIndex >= 0) continue;
        if (!CanTribeClaimUniqueUnit(pkTribe, kClaimData.m_eUnitType)) continue;
        const auto* pkUniqueUnitInfo = kUnitInfos.At(static_cast<uint>(kClaimData.m_eUnitType));
        if (!pkUniqueUnitInfo) continue;
        if (pkUniqueUnitInfo->GetCombat() > iMaxCombatStrength) continue;
        if (pkUniqueUnitInfo->GetRangedCombat() > iMaxRangedStrength) continue;
        const int iMeleeWeight = iMaxCombatStrength >= pkUniqueUnitInfo->GetCombat()
            ? iMaxCombatStrength - pkUniqueUnitInfo->GetCombat() : 0;
        const int iRangedWeight = pkUniqueUnitInfo->GetRangedCombat() > 0 &&
            iMaxRangedStrength >= pkUniqueUnitInfo->GetRangedCombat()
            ? iMaxRangedStrength - pkUniqueUnitInfo->GetRangedCombat() : 0;
        const int iBestWeight = iMeleeWeight > iRangedWeight ? iMeleeWeight : iRangedWeight;
        aWeightedClaimIndices.push_back(i, iBestWeight);
    }
    if (aWeightedClaimIndices.size() == 0) return false;
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
        &GameCore::Game::Instance::GetRandNum);
    const int iSelectedClaimIdx = aWeightedClaimIndices.ChooseByWeight(
        &fcn, "[ClansManager::TribeAttemptClaimUniqueUnit] Choosing Claim");
    TribeClaimUniqueUnit(pkTribe->GetTribeIndex(), iSelectedClaimIdx);
    return true;
}

// Linux XP2 RVA 0x263a190
GameCore::EraTypes GameCore::Barbarian::ClansManager::GetCurrentEra() const {
    GameCore::EraTypes eCurrentEra = GameCore::Game::Eras::Get().GetCurrentEra();
    if (eCurrentEra == GameCore::EraTypes::NO_ERA || eCurrentEra == GameCore::EraTypes::ERA_UNDEFINED)
        eCurrentEra = GameCore::Rules::Era::Get().GetFirstEra();
    return eCurrentEra;
}

// Linux XP2 RVA 0x2637ad0
void GameCore::Barbarian::ClansManager::ConvertTribeToMinorCiv(
    GameCore::Barbarian::Instance * pkTribe) {
    if (!pkTribe) return;
    const auto* pkTribeNameInfo = pkTribe->GetTribeNameReference();
    if (!pkTribeNameInfo) return;
    auto* pkGameConfig = GameCore::Context::Globals::EditConfiguration();
    GameCore::Configuration::Player::Instance* pkNextPlayerConfig = nullptr;
    for (auto itr = pkGameConfig->EditPlayers().begin(); itr != pkGameConfig->EditPlayers().end(); ++itr) {
        auto& kPlayerConfig = *itr;
        if (int(kPlayerConfig.GetSlotStatus()) == 5) {
            pkNextPlayerConfig = &kPlayerConfig;
            break;
        }
    }
    if (!pkNextPlayerConfig) return;
    const GameCore::PlayerTypes eNewPlayer = pkNextPlayerConfig->GetID();
    const GameCore::PlotCoord kTribeLocation = pkTribe->GetCampLocation();
    if (!IsTribeValidCityLocation(pkTribe)) return;
    const auto* pkCampPlot = GameCore::Context::Globals::GetMap()->GetPlot(kTribeLocation);
    pkNextPlayerConfig->SetSlotStatus(static_cast<GameCore::SlotStatus>(1));
    GameCore::Reporting::ConfigurationEvent::Send(
        GameCore::Reporting::ConfigurationEvent::Type(0x6d134254u, GameCore::Configuration::Player::Key_SlotStatus),
        eNewPlayer, GameCore::Context::Globals::EditContext()->EditConfiguration().EditRootValues());

    GameCore::Player::InitializationParameters kParams;
    kParams.m_ePlayer = eNewPlayer;
    kParams.m_eHandicap = pkNextPlayerConfig->GetHandicapTypeID();
    GameCore::Player::Manager::Edit().InitializePlayer(kParams);
    auto& kPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(eNewPlayer);
    if (!kPlayer.IsInitialized()) return;
    kPlayer.SetAlive(true);
    kPlayer.EditStartingValues().SetLocation(kPlayer, kTribeLocation);
    kPlayer.InitializeListeners();
    const GameCore::EraTypes eCurrentEra = GetCurrentEra();
    kPlayer.EditEras().SetStartingEra(eCurrentEra);
    kPlayer.InitializeAiSystems();
    kPlayer.InitializeCivilization();
    PopulatePlayerStatsFromTribe(kPlayer, pkTribe);
    GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerInitialized.Dispatch(&kPlayer);
    GameCore::Rules::Players::Get().PlayerIntroduced(
        eNewPlayer, static_cast<GameCore::PlayerIntroductionTypes>(0xc6b5c993u));

    pkTribe->ExpelForeignUnitsFromCamp();
    const int iTribeIndex = pkTribe->GetTribeIndex();
    m_pBarbarianManager->RemoveTribe(iTribeIndex);
    GameCore::City::InitializationParameters kCityParams;
    kCityParams.m_bCapital = true;
    kCityParams.m_bOriginalCapital = true;
    GameCore::City::Placement::Parameters kPlacement;
    kPlacement.m_kWhere = kTribeLocation;
    GameCore::City::Instance* pkNewCapitalCity =
        kPlayer.EditCities().Create(kCityParams, kPlacement, false);

    auto& kBarbarianPlayer = GameCore::Context::Globals::EditPlayer(
        m_pBarbarianManager->GetPlayer()->GetID());
    for (auto& kUnit : kBarbarianPlayer.EditUnits()) {
        if (kUnit.IsDead() || kUnit.IsDelayedDeath()) continue;
        if (kUnit.GetBarbarianTribeIndex() == iTribeIndex) {
            if (!IsClanExcludeUnitType(kUnit.GetType())) {
                GameCore::Unit::Instance* pUnit = nullptr;
                GameCore::Unit::Manager::Edit().ChangeOwner(
                    &kUnit, eNewPlayer, false, true, &pUnit);
                pUnit->SetOriginalOwner(eNewPlayer);
            }
        }
    }
    kPlayer.GetAiControlManager().InitializePostLoad();
    GameCore::Context::Globals::GetGame()->GetSignals().OnBarbarianTribeConvertedToCiv.Dispatch(
        pkTribe, eNewPlayer);
    Localization::String szMessage;
    szMessage = Localization::Lookup("LOC_NOTIFICATION_CLAN_CONVERTED_TO_CITY_STATE_MESSAGE");
    Localization::String szSummary;
    szSummary = Localization::Lookup("LOC_NOTIFICATION_CLAN_CONVERTED_TO_CITY_STATE_SUMMARY");
    szSummary << pkTribeNameInfo->GetTribeDisplayName();
    szSummary << pkNextPlayerConfig->GetCivilizationShortDescription();
    for (auto* pkOtherPlayer : GameCore::Player::Manager::GetInstance().GetAlive()) {
        if (pkOtherPlayer->GetVisibility().IsRevealed(kTribeLocation)) {
            GameCore::Player::Manager::GetInstance().Meet(
                pkOtherPlayer->GetID(), eNewPlayer, pkCampPlot, GameCore::Player::ComponentID());
            if (pkOtherPlayer->IsHuman()) {
                GameCore::Reporting::Notification::Send(
                    pkOtherPlayer->GetID(), 0xada8bc3fu,
                    kTribeLocation, szMessage, szSummary);
            }
        }
    }
}

// Linux XP2 RVA 0x263abe0
int GameCore::Barbarian::ClansManager::GetHireClanGoldCost(
    int, GameCore::PlayerTypes ePlayer, GameCore::UnitTypes eUnitType) const {
    if (int(ePlayer) == -1 || int(eUnitType) == -1) return -1;
    const int iProductionCost = GameCore::Context::Globals::GetPlayer(ePlayer).GetUnits().GetCost(eUnitType);
    GameCore::FixedPoint xCost(GameCore::Rules::Economic::Get().CalculatePurchaseCostFromProductionCost(
        iProductionCost, GameCore::YIELD_GOLD));
    const GameCore::FixedPoint xScalar(GameCore::Context::Globals::GetParameters()
        ->BARBARIAN_CLANS_HIRE_COST_SCALAR());
    xCost *= xScalar;
    return xCost.AsInt();
}

// Linux XP2 RVA 0x263ad80
int GameCore::Barbarian::ClansManager::GetRansomClanGoldCost(
    int, GameCore::PlayerTypes ePlayer, GameCore::Unit::Instance * pkTargetUnit) const {
    const int iProductionCost = GameCore::Context::Globals::GetPlayer(ePlayer).GetUnits()
        .GetCost(pkTargetUnit->GetType());
    GameCore::FixedPoint xCost(GameCore::Rules::Economic::Get().CalculatePurchaseCostFromProductionCost(
        iProductionCost, GameCore::YIELD_GOLD));
    const GameCore::FixedPoint xScalar(GameCore::Context::Globals::GetParameters()
        ->BARBARIAN_CLANS_RANSOM_COST_SCALAR());
    xCost *= xScalar;
    return xCost.AsInt();
}

// Linux XP2 RVA 0x263b580
void GameCore::Barbarian::ClansManager::OnTribeHired(
    GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer,
    GameCore::UnitTypes) {
    if (!pkTribe) return;
    const auto* pkPlayer = GameCore::Player::Manager::GetInstance().GetValidPlayer(eByPlayer);
    if (!pkPlayer) return;
    const auto& kPlayerConfig = pkPlayer->GetConfiguration();
    const char* strPlayer = kPlayerConfig.GetCivilizationShortDescription();
    const auto kLocation = pkTribe->GetCampLocation();
    Localization::String szMessage;
    {
        const auto& szMessageLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_HIRED_MESSAGE");
        szMessage = szMessageLookup;
    }
    Localization::String szSummary;
    {
        const auto& szSummaryLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_HIRED_SUMMARY");
        szSummary = szSummaryLookup;
    }
    szSummary << strPlayer;
    szSummary << pkTribe->GetTribeNameReference()->GetTribeDisplayName();
    for (auto* pkOtherPlayer : GameCore::Player::Manager::GetInstance().GetAlive()) {
        if (!pkOtherPlayer->IsHuman()) continue;
        if (pkOtherPlayer->GetID() == eByPlayer) continue;
        if (!pkOtherPlayer->GetDiplomacy().HasMet(eByPlayer)) continue;
        if (!pkOtherPlayer->GetVisibility().IsVisible(kLocation)) continue;
        GameCore::Reporting::Notification::Send(
            pkOtherPlayer->GetID(), 0x10117226u,
            kLocation, szMessage, szSummary);
    }
    ::String::Basic sLogString("");
    {
        auto szPlayerName = Localization::Lookup(strPlayer);
        sLogString.Format("Hired by %s", szPlayerName.toUTF8());
    }
    LogEvent(pkTribe->GetTribeIndex(), sLogString.c_str());
}

// Linux XP2 RVA 0x263bca0
void GameCore::Barbarian::ClansManager::OnTribeRansomed(
    GameCore::Barbarian::Instance * pkTribe, GameCore::Unit::Instance * pkUnit,
    GameCore::PlayerTypes eByPlayer) {
    if (!pkTribe || !pkUnit) return;
    const char* strUnit = pkUnit->GetName();
    const auto* pkPlayer = GameCore::Player::Manager::GetInstance().GetValidPlayer(eByPlayer);
    if (!pkPlayer) return;
    const auto& kPlayerConfig = pkPlayer->GetConfiguration();
    const char* strPlayer = kPlayerConfig.GetCivilizationShortDescription();
    const GameCore::PlotCoord kLocation = pkUnit->GetLocation();
    Localization::String szMessage;
    {
        const auto& szMessageLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_UNIT_RANSOMED_MESSAGE");
        szMessage = szMessageLookup;
    }
    Localization::String szSummary;
    {
        const auto& szSummaryLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_UNIT_RANSOMED_SUMMARY");
        szSummary = szSummaryLookup;
    }
    szSummary << strPlayer;
    szSummary << pkTribe->GetTribeNameReference()->GetTribeDisplayName();
    szSummary << strUnit;
    for (auto* pkOtherPlayer : GameCore::Player::Manager::GetInstance().GetAlive()) {
        if (!pkOtherPlayer->IsHuman()) continue;
        if (pkOtherPlayer->GetID() == eByPlayer) continue;
        if (!pkOtherPlayer->GetDiplomacy().HasMet(eByPlayer)) continue;
        if (!pkOtherPlayer->GetVisibility().IsVisible(kLocation)) continue;
        GameCore::Reporting::Notification::Send(
            pkOtherPlayer->GetID(), 0xe8171fbeu,
            kLocation, szMessage, szSummary);
    }
    ::String::Basic sLogString("");
    {
        auto szPlayerName = Localization::Lookup(strPlayer);
        const char* strPlayerName = szPlayerName.toUTF8();
        auto szUnitName = Localization::Lookup(strUnit);
        sLogString.Format("Ransom Paid by %s for unit %s", strPlayerName, szUnitName.toUTF8());
    }
    LogEvent(pkTribe->GetTribeIndex(), sLogString.c_str());
}

// Linux XP2 RVA 0x263c040
void GameCore::Barbarian::ClansManager::OnTribeIncited(
    GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer,
    GameCore::PlayerTypes eAgainstPlayer) {
    if (!pkTribe) return;
    const GameCore::PlotCoord kLocation = pkTribe->GetCampLocation();
    const char* strTribeName = pkTribe->GetTribeNameReference()->GetTribeDisplayName();
    const auto* pkByPlayer = GameCore::Player::Manager::GetInstance().GetValidPlayer(eByPlayer);
    if (!pkByPlayer) return;
    const char* strByPlayer = pkByPlayer->GetConfiguration().GetCivilizationShortDescription();
    const auto* pkAgainstPlayer = GameCore::Player::Manager::GetInstance().GetValidPlayer(eAgainstPlayer);
    if (!pkAgainstPlayer) return;
    const char* strAgainstPlayer =
        pkAgainstPlayer->GetConfiguration().GetCivilizationShortDescription();
    Localization::String szMessage;
    Localization::String szSummary;
    {
        const auto& szMessageLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_INCITED_MESSAGE");
        szMessage = szMessageLookup;
    }
    {
        const auto& szSummaryLookup =
            Localization::Lookup("LOC_NOTIFICATION_CLAN_INCITED_AGAINST_CIV_SUMMARY");
        szSummary = szSummaryLookup;
    }
    szSummary << strTribeName;
    szSummary << strAgainstPlayer;
    GameCore::Reporting::Notification::Send(
        eByPlayer, 0x3168241au,
        kLocation, szMessage, szSummary);
    if (pkAgainstPlayer->IsHuman()) {
        if (pkAgainstPlayer->GetVisibility().IsVisible(kLocation)) {
            {
                const auto& szSummaryLookup =
                    Localization::Lookup("LOC_NOTIFICATION_CLAN_INCITED_BY_CIV_SUMMARY");
                szSummary = szSummaryLookup;
            }
            szSummary << strByPlayer;
            szSummary << strTribeName;
        } else {
            {
                const auto& szSummaryLookup =
                    Localization::Lookup("LOC_NOTIFICATION_CLAN_INCITED_BY_UNKNOWN_SUMMARY");
                szSummary = szSummaryLookup;
            }
            szSummary << strTribeName;
        }
        GameCore::Reporting::Notification::Send(
            eAgainstPlayer, 0x3168241au,
            kLocation, szMessage, szSummary);
    }
    ::String::Basic sLogString("");
    {
        auto szTribeName = Localization::Lookup(strTribeName);
        const char* strTribeNameUTF8 = szTribeName.toUTF8();
        auto szByPlayerName = Localization::Lookup(strByPlayer);
        const char* strByPlayerNameUTF8 = szByPlayerName.toUTF8();
        auto szAgainstPlayerName = Localization::Lookup(strAgainstPlayer);
        const char* strAgainstPlayerNameUTF8 = szAgainstPlayerName.toUTF8();
        sLogString.Format("%s Incited by %s against %s", strTribeNameUTF8,
            strByPlayerNameUTF8, strAgainstPlayerNameUTF8);
    }
    LogEvent(pkTribe->GetTribeIndex(), sLogString.c_str());
}

// Linux XP2 RVA 0x2639430
void GameCore::Barbarian::ClansManager::ClearCamp(
    GameCore::PlotCoord kCampLocation, GameCore::PlayerTypes ePlayer,
    GameCore::Unit::Instance * pkUnit) {
    if (!kCampLocation.IsValid()) return;
    const auto* pkMap = GameCore::Context::Globals::GetMap();
    if (!pkMap) return;
    const auto* pkCampPlot = pkMap->GetPlot(kCampLocation);
    if (!pkCampPlot) return;
    const auto ePlotImprovement = pkCampPlot->GetImprovementType();
    const auto eCampImprovement = GameCore::Context::Globals::GetMap()
        ->GetImprovementBuilder().GetBarbarianCampImprovement();
    if (ePlotImprovement != eCampImprovement) return;
    const auto* pkImprovementInfo = GameCore::Definitions::GetImprovementDefinitions().At(
        static_cast<uint>(ePlotImprovement));
    GameCore::Reporting::Event::Send(
        0xf391d7b3u, kCampLocation, 0);
    if (pkUnit)
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xd857b21bu, 0), pkUnit->GetComponentID(),
            pkUnit->GetLocation(), int(ePlotImprovement), int(pkCampPlot->GetImprovementOwner()));
    auto* pkEditCampPlot = const_cast<GameCore::Map::Plot::Instance*>(pkCampPlot);
    GameCore::Map::EditInstance().GetImprovementBuilder().SetImprovementType(
        pkEditCampPlot, static_cast<GameCore::ImprovementTypes>(-1),
        static_cast<GameCore::PlayerTypes>(-1), static_cast<GameCore::DirectionTypes>(-1), false);
    const auto uiReplaceImprovementHash = pkImprovementInfo->GetImprovementOnRemoveHash();
    if (uiReplaceImprovementHash) {
        const auto eReplaceImprovement = GameCore::Types::GetIndex(
            static_cast<GameCore::ImprovementTypes>(uiReplaceImprovementHash));
        if (int(eReplaceImprovement) != -1)
            GameCore::Map::EditInstance().GetImprovementBuilder().SetImprovementType(
                pkEditCampPlot, eReplaceImprovement, static_cast<GameCore::PlayerTypes>(-1),
                static_cast<GameCore::DirectionTypes>(-1), false);
    }
    GameCore::Game::GetInstance().GetSignals().OnImprovementDestroyedByUnit.Dispatch(
        ePlotImprovement, pkUnit);
    auto& kPlayer = GameCore::Context::Globals::EditPlayer(ePlayer);
    kPlayer.EditStats().ChangeBarbarianCampsCleared(1);
    if (auto* pkTribe = GameCore::Barbarian::Manager::Edit().GetTribeByCampLocation(kCampLocation)) {
        const int iTribeIndex = pkTribe->GetTribeIndex();
        GameCore::Barbarian::Manager::Edit().EditClansManager().GrantBoostsFromStolenTechs(
            pkTribe, kPlayer.GetID());
        GameCore::Reporting::Event::Send(
            0xe30b97a5u, kCampLocation, iTribeIndex,
            int(kPlayer.GetID()));
    }
    const int iFaith = kPlayer.GetReligion().GetFaithFromDispersal();
    if (iFaith != 0) {
        const int iAdjustedFaith = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iFaith);
        kPlayer.EditReligion().ChangeFaithBalance(GameCore::FixedPoint(iAdjustedFaith));
        auto szString = Localization::Lookup("LOC_BARB_CAMP_DISPERSAL_DESCRIPTION_FAITH");
        szString << iAdjustedFaith;
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<uint>(GameCore::YIELD_FAITH)),
            pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
    }
    if (!pkUnit) return;
    const int iXP = GameCore::Unit::Commands::DisperseClan::GetDispersalXPReward();
    if (iXP > 0 && pkUnit->GetExperience().CanEarnExperience(nullptr))
        pkUnit->EditExperience().ChangeExperience(iXP);
    const auto eModifiedGoody = kPlayer.GetModifiedGoody(ePlotImprovement);
    if (int(eModifiedGoody) != -1) {
        const auto* pkGoodyInfo = GameCore::Definitions::GetImprovementDefinitions().At(
            static_cast<uint>(eModifiedGoody));
        if (pkGoodyInfo->IsGoody())
            kPlayer.EditGoodyHut().ApplyGoodyHut(pkUnit, pkCampPlot, eModifiedGoody);
    }
    const int iHealing = kPlayer.GetHealingFromDispersal();
    if (iHealing > 0) {
        pkUnit->ChangeDamage(-iHealing);
        auto szString = Localization::Lookup("LOC_BARB_CAMP_DISPERSAL_DESCRIPTION_HEALING");
        szString << iHealing;
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<uint>(GameCore::YIELD_FAITH)),
            pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
    }
}

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x2638560
void ClansManager::LogStats() {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0xbd83c46cu);
    if (!log) return;
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const uint tribeCount = m_pBarbarianManager->GetTribes().size();
    if (tribeCount == 0) {
        ::String::Basic text("");
        text.Format("%i, 0, NO ACTIVE TRIBES", gameTurn);
        log->MessageV(text.c_str());
        return;
    }
    eastl::vector<int> unitCounts;
    unitCounts.resize(tribeCount);
    for (const auto& unit : m_pBarbarianManager->GetPlayer()->GetUnits()) {
        const int tribeIndex = unit.GetBarbarianTribeIndex();
        if (tribeIndex >= 0 && tribeIndex < static_cast<int>(unitCounts.size())) ++unitCounts[tribeIndex];
    }
    for (const auto& tribe : m_pBarbarianManager->GetTribes()) {
        if (!tribe.IsAlive()) continue;
        const auto* tribeName = tribe.GetTribeNameReference();
        const char* name = tribeName ? tribeName->GetTribeDisplayName() : "Unnamed Tribe";
        const int tribeIndex = tribe.GetTribeIndex();
        const int conversionPoints = tribe.GetConversionPoints();
        const int food = tribe.GetLocalFoodYield();
        const int units = unitCounts[tribeIndex];
        const int claims = CountTribeUniqueUnitClaims(tribeIndex);
        const int value1 = tribe.GetDynamicProperties().GetVariant(0xf52acf1u);
        const int value2 = tribe.GetDynamicProperties().GetVariant(0x4bdc643au);
        const int value3 = tribe.GetDynamicProperties().GetVariant(0x6d0cafau);
        const int value4 = tribe.GetDynamicProperties().GetVariant(0x5766bce2u);
        const int value5 = tribe.GetDynamicProperties().GetVariant(0xbe04240du);
        ::String::Basic text("");
        text.Format("%i, %i, %s, %i, %i, %i, %i, %i, %i, %i, %i, %i", gameTurn, tribeIndex,
                    Localization::Lookup(name).toUTF8(), food, conversionPoints, units, claims, value1, value2,
                    value3, value4, value5);
        log->MessageV(text.c_str());
    }
}

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x263a560
void GameCore::Barbarian::ClansManager::PopulatePlayerStatsFromTribe(
    GameCore::Player::Instance& kPlayer, GameCore::Barbarian::Instance * pkTribe) const {
    int iBestMeleeStrength = 0;
    int iBestRangedStrength = 0;
    int iBestBombardStrength = 0;
    if (pkTribe) {
        const auto* pkTribeInfo = GameCore::Definitions::GetBarbarianTribeDefinitions().At(
            static_cast<uint>(pkTribe->GetTribeType()));
        if (pkTribeInfo) {
            eastl::vector<GameCore::UnitTypes> aBestUnitTypes;
            aBestUnitTypes.push_back(
                GameCore::UnitTypes(pkTribe->FindBestAvailableUnit(pkTribeInfo->GetMeleeTag())));
            aBestUnitTypes.push_back(
                GameCore::UnitTypes(pkTribe->FindBestAvailableUnit(pkTribeInfo->GetRangedTag())));
            aBestUnitTypes.push_back(
                GameCore::UnitTypes(pkTribe->FindBestAvailableUnit(pkTribeInfo->GetDefenderTag())));
            aBestUnitTypes.push_back(
                GameCore::UnitTypes(pkTribe->FindBestAvailableUnit(pkTribeInfo->GetSupportTag())));
            aBestUnitTypes.push_back(
                GameCore::UnitTypes(pkTribe->FindBestAvailableUnit(pkTribeInfo->GetSiegeTag())));
            aBestUnitTypes.push_back(
                GameCore::UnitTypes(pkTribe->FindBestAvailableUnit(pkTribeInfo->GetScoutTag())));
            for (const auto eUnit : aBestUnitTypes) {
                if (int(eUnit) == -1) continue;
                const auto* pkUnitInfo = GameCore::Definitions::GetUnitDefinitions().At(
                    static_cast<uint>(eUnit));
                if (!pkUnitInfo) continue;
                if (iBestMeleeStrength <= pkUnitInfo->GetCombat())
                    iBestMeleeStrength = pkUnitInfo->GetCombat();
                if (iBestRangedStrength <= pkUnitInfo->GetRangedCombat())
                    iBestRangedStrength = pkUnitInfo->GetRangedCombat();
                if (iBestBombardStrength <= pkUnitInfo->GetBombard())
                    iBestBombardStrength = pkUnitInfo->GetBombard();
            }
        }
    }
    kPlayer.EditStats().UpdateMaxMeleeStrengthTrained(iBestMeleeStrength);
    kPlayer.EditStats().UpdateMaxRangedStrengthTrained(iBestRangedStrength);
    kPlayer.EditStats().UpdateMaxBombardStrengthTrained(iBestBombardStrength);
}

// Linux XP2 RVA 0x263c860
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Barbarian::ClansManager & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Barbarian {

void ClansManager::InitializeLogging() {
    ::String::Basic clanStatsHeader(
        "Turn, TribeIndex, TribeName, LocalFood, ConversionProgress, NumUnits, NumUniqueUnitClaims, "
        "RaidCount, HireCount, BribeCount, InciteCount, RansomCount");
    Context::Globals::GetLogging()->SetLogFileName(
        0xbd83c46cu, L"Barbarian_ClansMode_ClanStats.csv", 0, clanStatsHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0xbd83c46cu, true);

    ::String::Basic eventsHeader("Turn, TribeIndex, Event");
    Context::Globals::GetLogging()->SetLogFileName(
        0xcd7a5a71u, L"Barbarian_ClansMode_Events.csv", 0, eventsHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0xcd7a5a71u, true);
}

void ClansManager::UnsubscribeFromSignals() {
    m_kOnTribeCreated.Unsubscribe();
    m_kOnTribeDestroyed.Unsubscribe();
    m_kOnTribeStoleTech.Unsubscribe();
    m_kOnTribeClaimedUniqueUnit.Unsubscribe();
    m_kOnTribeConvertedToCiv.Unsubscribe();
    m_kOnTribeRaided.Unsubscribe();
    m_kOnTribeHired.Unsubscribe();
    m_kOnTribeBribed.Unsubscribe();
    m_kOnTribeBribeExpired.Unsubscribe();
    m_kOnTribeRansomed.Unsubscribe();
    m_kOnTribeIncited.Unsubscribe();
    m_kOnGameTurnEnded.Unsubscribe();
    m_kOnCityBuilt.Unsubscribe();
}

int ClansManager::GetUniqueUnitClaimTribe(UnitTypes eUnitType) const {
    if (int(eUnitType) != -1)
        for (const auto& claim : m_aUniqueUnitClaims)
            if (claim.m_eUnitType == eUnitType) return claim.m_iTribeIndex;
    return -1;
}

bool ClansManager::IsClanExcludeUnitType(UnitTypes eUnitType) const {
    if (int(eUnitType) == -1) return true;
    const auto* unit = Definitions::GetUnitDefinitions().At(uint(eUnitType));
    const auto* property = unit->FindProperty(0x850b3362u);
    return property && bool(*property);
}

void ClansManager::Initialize(Manager * pkParent) {
    m_pBarbarianManager = ParentPtr<Manager>(pkParent);
    Reset();
    SubscribeToSignals();
    InitializeLogging();
}

int ClansManager::GetTribePriorityForPlot(BarbarianTribeTypes eTribeType, Map::Plot::Instance * pkPlot) const {
    if (int(eTribeType) == -1 || !pkPlot) return 0;
    const auto* tribe = Definitions::GetBarbarianTribeDefinitions().At(uint(eTribeType));
    if (!tribe) return 0;
    Context::Globals::GetMap();
    const bool coastal = pkPlot->IsCoastalLand(-1);
    if (tribe->IsIsCoastal() && !coastal) return 0;
    int priority = 0;
    bool noConditions = true;
    for (auto* set : Definitions::GetBarbarianTribe_MapConditionSetDefinitions()) {
        if (set->GetTribeTypeHash() != tribe->GetTypeHash()) continue;
        noConditions = false;
        if (TestBarbarianTribeMapCondition(set, pkPlot) && set->GetPriority() > priority)
            priority = set->GetPriority();
    }
    if (noConditions) priority = 1;
    return coastal && tribe->IsIsCoastal() ? int(unsigned(priority) * 3u) : priority;
}

void ClansManager::DoTurnActivate(bool bFirstActivation) {
    if (!IsActive() || !bFirstActivation) return;
    GameCore::Utilities::WeightedVector<int, 1> aWeightedConversionCandidates;
    for (auto& kTribe : m_pBarbarianManager->EditTribes()) {
        if (CanTribeConvertToMinorCivNow(&kTribe) && kTribe.GetConversionPercent() >= 100) {
            aWeightedConversionCandidates.push_back(kTribe.GetTribeIndex(), kTribe.GetConversionPoints());
        }
    }
    if (aWeightedConversionCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
            &GameCore::Game::Instance::GetRandNum);
        const int iSelectedTribeIndex = aWeightedConversionCandidates.ChooseByWeight(
            &fcn, "[ClansManager::DoTurnActivate] Choosing Tribe to Convert");
        if (iSelectedTribeIndex >= 0) {
            auto* pkTribe = m_pBarbarianManager->GetTribe(iSelectedTribeIndex);
            if (pkTribe) ConvertTribeToMinorCiv(pkTribe);
        }
    }
    int iTurnInterval = GameCore::Context::Globals::GetParameters()
        ->BARBARIAN_CLANS_UNIQUE_UNIT_CLAIM_INTERVAL_STANDARD();
    iTurnInterval = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iTurnInterval);
    ++m_iUniqueUnitClaimCounter;
    if (m_iUniqueUnitClaimCounter >= iTurnInterval) {
        const int iTribeIndex = SelectNextTribeToClaimUniqueUnit();
        if (iTribeIndex >= 0) {
            auto* pkTribe = m_pBarbarianManager->GetTribe(iTribeIndex);
            if (AttemptTribeClaimUniqueUnit(pkTribe)) {
                m_iUniqueUnitClaimCounter = 0;
            }
        }
    }
    LogStats();
}

AutoVariableString ClansManager::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_iUniqueUnitClaimCounter = %i", m_iUniqueUnitClaimCounter);
    return text;
}

// Linux XP2 RVA 0x26377a0
void ClansManager::Uninitialize() {
    UnsubscribeFromSignals();
}

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x2637840
void GameCore::Barbarian::ClansManager::Reset() {
    m_iUniqueUnitClaimCounter = 0;
    m_iConversionPointThreshold = GameCore::Game::GetInstance().GetParameters()
        .BARBARIAN_CLANS_CIV_CONVERSION_POINTS_STANDARD();
    m_iConversionPointThreshold = GameCore::Rules::Economic::Get().AdjustForGameSpeed(m_iConversionPointThreshold);
}

// Linux XP2 RVA 0x2637a90
bool GameCore::Barbarian::ClansManager::CanTribeConvertToMinorCivNow(
    GameCore::Barbarian::Instance * pkTribe) const {
    if (!IsTribeValidCityLocation(pkTribe)) return false;
    const GameCore::PlotCoord kTribeLocation = pkTribe->GetCampLocation();
    return GameCore::City::Placement::IsValidFoundLocation(
        static_cast<GameCore::PlayerTypes>(-1), kTribeLocation.x, kTribeLocation.y);
}

// Linux XP2 RVA 0x26380f0
int GameCore::Barbarian::ClansManager::SelectNextTribeToClaimUniqueUnit() {
    GameCore::Utilities::WeightedVector<int, 1> aWeightedTribeIndices;
    for (const auto& kTribe : m_pBarbarianManager->GetTribes()) {
        if (!kTribe.IsAlive()) continue;
        int iWeight = 100 / (CountTribeUniqueUnitClaims(kTribe.GetTribeIndex()) + 1);
        if (iWeight < 0) iWeight = 0;
        aWeightedTribeIndices.push_back(kTribe.GetTribeIndex(), iWeight);
    }
    if (aWeightedTribeIndices.size() == 0) return -1;
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
        &GameCore::Game::Instance::GetRandNum);
    const int iSelectedTribeIndex = aWeightedTribeIndices.ChooseByWeight(
        &fcn, "[ClansManager::AttemptNextTribeUniqueUnitClaim] Choosing Tribe");
    auto* pkTribe = m_pBarbarianManager->GetTribe(iSelectedTribeIndex);
    return pkTribe ? iSelectedTribeIndex : -1;
}

// Linux XP2 RVA 0x2638980
void GameCore::Barbarian::ClansManager::OnGameStarted() {
    if (IsActive()) RebuildUniqueUnitClaimList();
}

// Linux XP2 RVA 0x26389a0
void GameCore::Barbarian::ClansManager::RebuildUniqueUnitClaimList() {
    m_aUniqueUnitClaims.clear();
    const auto& kPlayerManager = GameCore::Player::Manager::Get();
    const auto& kCivTraitInfos = GameCore::Definitions::GetCivilizationTraitDefinitions();
    const auto& kCivInfos = GameCore::Definitions::GetCivilizationDefinitions();
    const uint uiBarbarianTraitHash = GameCore::Utilities::MakeHash("TRAIT_BARBARIAN");

    for (const auto* pkUnitInfo : GameCore::Definitions::GetUnitDefinitions()) {
        const auto* pkUnitTraitInfo = pkUnitInfo->GetTraitReference();
        if (!pkUnitTraitInfo || pkUnitTraitInfo->GetTraitTypeHash() == uiBarbarianTraitHash) continue;

        for (const auto* pkCivTraitInfo : kCivTraitInfos) {
            if (pkCivTraitInfo->GetTraitTypeHash() != pkUnitTraitInfo->GetTraitTypeHash()) continue;
            bool bCivPresent = false;
            for (auto* pkMajorPlayer : kPlayerManager.GetWasEverAliveMajors()) {
                const auto eMajorPlayerCiv = pkMajorPlayer->GetCivilizationType();
                if (int(eMajorPlayerCiv) == -1) continue;
                const auto* pkMajorCivInfo = kCivInfos.Find(static_cast<uint>(eMajorPlayerCiv));
                if (pkMajorCivInfo && pkMajorCivInfo->GetCivilizationTypeHash() ==
                        pkCivTraitInfo->GetCivilizationTypeHash()) {
                    bCivPresent = true;
                    break;
                }
            }
            if (!bCivPresent) {
                GameCore::Barbarian::UniqueUnitClaimData kNewClaimData;
                kNewClaimData.m_eUnitType = static_cast<GameCore::UnitTypes>(pkUnitInfo->GetCollectionIndex());
                m_aUniqueUnitClaims.push_back(kNewClaimData);
            }
        }
    }
}

// Linux XP2 RVA 0x2638b80
void GameCore::Barbarian::ClansManager::InitializePostLoad() {
    if (IsActive()) RefreshAllTribeConversionValidity();
}

// Linux XP2 RVA 0x2638ba0
void GameCore::Barbarian::ClansManager::RefreshAllTribeConversionValidity() {
    const int iCandidatesRemaining = CountConversionCandidatesAvailable();
    for (auto& kTribe : m_pBarbarianManager->EditTribes()) {
        bool bThisTribeCanConvert = false;
        if (iCandidatesRemaining > 0)
            bThisTribeCanConvert = CanTribeConvertToMinorCivNow(&kTribe);
        kTribe.SetConversionEnabled(bThisTribeCanConvert);
    }
}

// Linux XP2 RVA 0x2638ec0
bool GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(
    GameCore::Definition::BarbarianTribe_MapConditionSet * pkSetInfo,
    GameCore::Map::Plot::Instance * pkPlot) {
    if (!pkSetInfo || !pkPlot) return false;
    const auto* pkMap = GameCore::Context::Globals::GetMap();
    for (const auto* pkConditionInfo :
         GameCore::Definitions::GetBarbarianTribe_MapConditionDefinitions()) {
        if (pkConditionInfo->GetMapConditionSetTypeHash() != pkSetInfo->GetMapConditionSetTypeHash())
            continue;
        const int iRange = pkConditionInfo->GetRange();
        const bool bInvert = pkConditionInfo->IsInvert();
        bool bValidTerrain = true;
        if (pkConditionInfo->GetTerrainType()) {
            bValidTerrain = false;
            const auto* pkTerrainInfo = GameCore::Definitions::GetTerrainDefinitions().Find(
                pkConditionInfo->GetTerrainTypeHash());
            const auto eTerrain = static_cast<GameCore::TerrainTypes>(pkTerrainInfo->GetCollectionIndex());
            if (iRange > 0) {
                // Linux XP2 RVA 0x263c980
                const auto fTerrainCheck = [&eTerrain, &bValidTerrain](
                    const GameCore::Map::Plot::Instance * pkNeighbor) {
                    if (pkNeighbor->GetOwner() == static_cast<GameCore::PlayerTypes>(-1) &&
                        pkNeighbor->GetTerrainType() == eTerrain)
                        bValidTerrain = true;
                };
                pkMap->IterateNeighbors(pkPlot, iRange, fTerrainCheck);
            } else {
                bValidTerrain = pkPlot->GetTerrainType() == eTerrain;
            }
            if (bInvert) bValidTerrain = !bValidTerrain;
        }
        bool bValidFeature = true;
        if (pkConditionInfo->GetFeatureType()) {
            bValidFeature = false;
            const auto* pkFeatureInfo = GameCore::Definitions::GetFeatureDefinitions().Find(
                pkConditionInfo->GetFeatureTypeHash());
            const auto eFeature = static_cast<GameCore::FeatureTypes>(pkFeatureInfo->GetCollectionIndex());
            if (iRange > 0) {
                // Linux XP2 RVA 0x263ca90
                const auto fFeatureCheck = [&eFeature, &bValidFeature](
                    const GameCore::Map::Plot::Instance * pkNeighbor) {
                    if (pkNeighbor->GetOwner() == static_cast<GameCore::PlayerTypes>(-1) &&
                        pkNeighbor->GetFeatureType() == eFeature)
                        bValidFeature = true;
                };
                pkMap->IterateNeighbors(pkPlot, iRange, fFeatureCheck);
            } else {
                bValidFeature = pkPlot->GetFeatureType() == eFeature;
            }
            if (bInvert) bValidFeature = !bValidFeature;
        }
        bool bValidResource = true;
        if (pkConditionInfo->GetResourceType()) {
            bValidResource = false;
            const auto* pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().Find(
                pkConditionInfo->GetResourceTypeHash());
            const auto eResource = static_cast<GameCore::ResourceTypes>(pkResourceInfo->GetCollectionIndex());
            if (iRange > 0) {
                // Linux XP2 RVA 0x263cba0
                const auto fResourceCheck = [&eResource, &bValidResource](
                    const GameCore::Map::Plot::Instance * pkNeighbor) {
                    if (pkNeighbor->GetOwner() == static_cast<GameCore::PlayerTypes>(-1) &&
                        pkNeighbor->GetResourceType() == eResource)
                        bValidResource = true;
                };
                pkMap->IterateNeighbors(pkPlot, iRange, fResourceCheck);
            } else {
                bValidResource = pkPlot->GetResourceType() == eResource;
            }
            if (bInvert) bValidResource = !bValidResource;
        }
        if (!bValidTerrain || !bValidFeature || !bValidResource) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2639230
void GameCore::Barbarian::ClansManager::OnUnitEnterBarbarianCamp(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) {
    if (!pkUnit || !pkPlot) return;
    GameCore::Context::Globals::GetGame()->GetSignals().OnUnitEnterBarbarianCamp.Dispatch(pkUnit);
    GameCore::Reporting::Event::Send(
        0xa06c349eu, pkUnit->GetComponentID());
    const auto& kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (!kPlayer.IsAI() || kPlayer.IsObserver()) return;
    const auto* pkMap = GameCore::Context::Globals::GetMap();
    int nearestCityDistance = -1;
    for (const auto& playerCity : kPlayer.GetCities()) {
        const int distance = pkMap->GetPlotDistance(
            playerCity.GetLocation(), pkPlot->GetLocation());
        if (nearestCityDistance < 0 || distance < nearestCityDistance)
            nearestCityDistance = distance;
    }
    GameCore::Unit::Commands::Request pRequest = GameCore::Unit::Commands::RaidClan::MakeRequest();
    if (nearestCityDistance < 9 || !GameCore::Unit::Commands::Manager::Edit().CanStart(
            pkUnit, pRequest, false, nullptr))
        pRequest = GameCore::Unit::Commands::DisperseClan::MakeRequest();
    if (GameCore::Unit::Commands::Manager::Edit().CanStart(pkUnit, pRequest, false, nullptr))
        GameCore::Unit::Commands::Manager::Edit().Start(pkUnit, pRequest);
}

// Linux XP2 RVA 0x2639870
void GameCore::Barbarian::ClansManager::GrantBoostsFromStolenTechs(
    GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eToPlayer) {
    if (!pkTribe || int(eToPlayer) == -1) return;
    auto& kPlayerTechs = GameCore::Context::Globals::EditPlayer(eToPlayer).EditTechs();
    for (const GameCore::TechTypes eStolenTech : pkTribe->GetStolenTechs()) {
        if (!kPlayerTechs.HasTech(eStolenTech) && !kPlayerTechs.HasBoostBeenTriggered(eStolenTech))
            kPlayerTechs.TriggerBoost(eStolenTech, GameCore::BOOST_SOURCE_BARBARIAN_CLAN_STEAL);
    }
}

// Linux XP2 RVA 0x2639930
void GameCore::Barbarian::ClansManager::OnViewForeignUnit(
    const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkFromPlot) {
    if (!IsActive() || !pkUnit) return;
    const GameCore::PlayerTypes eBarbarianPlayer = m_pBarbarianManager->GetPlayer()->GetID();
    const GameCore::PlayerTypes eTargetPlayer = pkUnit->GetOwner();
    const auto& kMapUnits = GameCore::Context::Globals::GetMap()->GetUnits();
    for (int iLayerIndex = 0; iLayerIndex < kMapUnits.GetLayerCount(); ++iLayerIndex) {
        const auto& kPlotUnits = kMapUnits.GetUnitsByIndex(pkFromPlot->GetLocation(), iLayerIndex);
        for (const auto& kUnitID : kPlotUnits) {
            const auto* pkViewingUnit = GameCore::Unit::CManager::GetUnit(kUnitID);
            if (pkViewingUnit->GetOwner() != eBarbarianPlayer) continue;
            const int iTribeIndex = pkViewingUnit->GetBarbarianTribeIndex();
            if (iTribeIndex < 0) continue;
            auto* pkTribe = m_pBarbarianManager->GetTribe(iTribeIndex);
            if (eTargetPlayer != eBarbarianPlayer && pkTribe)
                pkTribe->AddInciteTarget(eTargetPlayer);
        }
    }
}

// Linux XP2 RVA 0x2639ab0
void GameCore::Barbarian::ClansManager::OnForeignUnitMovedNearCamp(
    const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkCampPlot) {
    if (!IsActive()) return;
    if (!pkUnit || !pkCampPlot) return;
    auto* pkTribe = m_pBarbarianManager->GetTribeByCampLocation(pkCampPlot->GetLocation());
    if (!pkTribe) return;
    const GameCore::PlayerTypes eTargetPlayer = pkUnit->GetOwner();
    if (eTargetPlayer != m_pBarbarianManager->GetPlayer()->GetID())
        pkTribe->AddInciteTarget(eTargetPlayer);
}

// Linux XP2 RVA 0x2639b50
bool GameCore::Barbarian::ClansManager::CanTribeTrainUnit(
    const GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnitType) const {
    if (!pkTribe || int(eUnitType) == -1) return false;
    const int iClaimingTribeIdx = GetUniqueUnitClaimTribe(eUnitType);
    if (iClaimingTribeIdx == pkTribe->GetTribeIndex()) return true;
    return IsUnitAllowedByTribeData(pkTribe, eUnitType);
}

// Linux XP2 RVA 0x2639c20
bool GameCore::Barbarian::ClansManager::IsUnitAllowedByTribeData(
    const GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnitType) const {
    if (!pkTribe) return false;
    const auto* pkTribeInfo = GameCore::Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint>(pkTribe->GetTribeType()));
    if (!pkTribeInfo) return false;
    const auto& kUnitInfos = GameCore::Definitions::GetUnitDefinitions();
    const auto* pkUnitInfo = kUnitInfos.At(static_cast<uint>(eUnitType));
    if (!pkUnitInfo) return false;
    const auto& kCivInfos = GameCore::Definitions::GetCivilizationDefinitions();
    const auto& kPlayerManager = GameCore::Player::Manager::Get();
    const auto* pkPlayer = m_pBarbarianManager->GetPlayer();
    if (!pkPlayer) return false;

    for (const auto* pkUnitConditionInfo :
         GameCore::Definitions::GetBarbarianTribe_UnitConditionDefinitions()) {
        if (pkUnitConditionInfo->GetTribeTypeHash() != pkTribeInfo->GetTypeHash()) continue;
        if (pkUnitConditionInfo->GetUnitTypeHash() != pkUnitInfo->GetTypeHash()) continue;
        if (pkUnitConditionInfo->GetReplacesUnitType()) {
            const auto* pkReplacedUnitInfo = kUnitInfos.Find(pkUnitConditionInfo->GetReplacesUnitTypeHash());
            if (pkReplacedUnitInfo) {
                const auto eReplacedUnitType = static_cast<GameCore::UnitTypes>(
                    pkReplacedUnitInfo->GetCollectionIndex());
                if (!m_pBarbarianManager->CanTribeTrainUnitNow(
                        pkTribe->GetTribeIndex(), eReplacedUnitType))
                    return false;
            }
        }

        const auto* pkUnitTraitInfo = pkUnitInfo->GetTraitReference();
        if (pkUnitTraitInfo) {
            for (auto* pkCivTraitInfo : GameCore::Definitions::GetCivilizationTraitDefinitions()) {
                // XP2 compares the trait name pointers directly, as it does the civilization names.
                if (pkCivTraitInfo->GetTraitType() == pkUnitTraitInfo->GetTraitType()) {
                    for (auto* pkMajorPlayer : kPlayerManager.GetWasEverAliveMajors()) {
                        const auto* pkMajorCivInfo = kCivInfos.At(
                            static_cast<uint>(pkMajorPlayer->GetCivilizationType()));
                        if (pkMajorCivInfo->GetCivilizationType() == pkCivTraitInfo->GetCivilizationType())
                            return false;
                    }
                }
            }
        }

        int iCurUnitsOfType = 0;
        for (const auto& kUnit : pkPlayer->GetUnits()) {
            if (kUnit.GetBarbarianTribeIndex() != pkTribe->GetTribeIndex()) continue;
            if (kUnit.GetType() == eUnitType) ++iCurUnitsOfType;
        }
        return iCurUnitsOfType < pkUnitConditionInfo->GetMaxPerTribe();
    }
    return false;
}

// Linux XP2 RVA 0x2639fa0
int GameCore::Barbarian::ClansManager::CountTribeUniqueUnitClaims(int iTribeIndex) const {
    int iTotalClaims = 0;
    for (const auto& kClaimData : m_aUniqueUnitClaims)
        if (kClaimData.m_iTribeIndex == iTribeIndex) ++iTotalClaims;
    return iTotalClaims;
}

// Linux XP2 RVA 0x2639ff0
bool GameCore::Barbarian::ClansManager::CanTribeClaimUniqueUnit(
    GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnitType) const {
    if (!pkTribe || int(eUnitType) == -1) return false;
    const auto* pkUnitInfo = GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnitType));
    if (!pkUnitInfo) return false;
    const uint uiTypeHash = pkUnitInfo->GetTypeHash();
    const auto* pkTribeInfo = GameCore::Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint>(pkTribe->GetTribeType()));
    if (!pkTribeInfo) return false;
    const auto* pkTags = GameCore::Context::Globals::GetTags();
    bool bValidTag = pkTags->HasTag(uiTypeHash, pkTribeInfo->GetMeleeTag());
    if (!bValidTag) bValidTag = pkTags->HasTag(uiTypeHash, pkTribeInfo->GetRangedTag());
    if (!bValidTag) bValidTag = pkTags->HasTag(uiTypeHash, pkTribeInfo->GetScoutTag());
    if (!bValidTag) bValidTag = pkTags->HasTag(uiTypeHash, pkTribeInfo->GetDefenderTag());
    if (!bValidTag) bValidTag = pkTags->HasTag(uiTypeHash, pkTribeInfo->GetSiegeTag());
    if (!bValidTag) {
        if (!pkTribeInfo->GetSupportTag()) return false;
        if (!pkTags->HasTag(uiTypeHash, pkTribeInfo->GetSupportTag())) return false;
    }
    const auto eUnitAvailableEra = GameCore::Rules::Units::Get().GetUnitEraAvailable(eUnitType);
    if (int(eUnitAvailableEra) == -1) return false;
    const auto* pkAvailableEraInfo = GameCore::Definitions::GetEraDefinitions().At(
        static_cast<uint>(eUnitAvailableEra));
    const auto eCurrentEra = GetCurrentEra();
    const auto* pkCurrentEraInfo = GameCore::Definitions::GetEraDefinitions().At(
        static_cast<uint>(eCurrentEra));
    if (pkAvailableEraInfo && pkCurrentEraInfo &&
        pkAvailableEraInfo->GetChronologyIndex() > pkCurrentEraInfo->GetChronologyIndex())
        return false;
    return true;
}

// Linux XP2 RVA 0x263a1c0
void GameCore::Barbarian::ClansManager::TribeClaimUniqueUnit(int iTribeIndex, int iClaimIndex) {
    if (iTribeIndex < 0 || iClaimIndex < 0 || iClaimIndex >= int(m_aUniqueUnitClaims.size())) return;
    auto& kClaim = m_aUniqueUnitClaims[iClaimIndex];
    kClaim.m_iTribeIndex = iTribeIndex;
    kClaim.m_iTurnClaimed = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    auto* pkTribe = m_pBarbarianManager->GetTribe(iTribeIndex);
    if (!pkTribe) return;
    GameCore::Context::Globals::GetGame()->GetSignals().OnBarbarianTribeClaimedUniqueUnit.Dispatch(
        pkTribe, kClaim.m_eUnitType);
}

// Linux XP2 RVA 0x263a260
GameCore::TechTypes GameCore::Barbarian::ClansManager::GetBestTechStealForTribe(
    GameCore::Barbarian::Instance * pkTribe) const {
    GameCore::Utilities::WeightedVector<int, 1> aWeightedTechs;
    const auto* const pkBarbarianPlayer = m_pBarbarianManager->GetPlayer();
    const auto& kBarbarianTechs = pkBarbarianPlayer->GetTechs();
    const auto& kPlayerManager = GameCore::Player::Manager::Get();
    const auto& kGameTechs = GameCore::Game::Techs::Get();
    for (const auto eTech : kGameTechs) {
        const auto* pkTechInfo = GameCore::Definitions::GetTechnologyDefinitions().Find(
            static_cast<uint>(eTech));
        if (!pkTechInfo) continue;
        if (pkTechInfo->IsRepeatable()) continue;
        if (kBarbarianTechs.HasTech(eTech)) continue;
        int iNumMajorsWithTechOrBoost = 0;
        for (auto* pkMajorPlayer : kPlayerManager.GetAliveMajors()) {
            if (pkMajorPlayer->GetTechs().HasTech(eTech) ||
                pkMajorPlayer->GetTechs().HasBoostBeenTriggered(eTech))
                ++iNumMajorsWithTechOrBoost;
        }
        if (iNumMajorsWithTechOrBoost > 0) {
            const int iWeight = iNumMajorsWithTechOrBoost << int(pkTechInfo->IsCritical());
            aWeightedTechs.push_back(static_cast<int>(eTech), iWeight);
        }
    }

    if (aWeightedTechs.size() == 0) return static_cast<GameCore::TechTypes>(-1);
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
        &GameCore::Game::Instance::GetRandNum);
    const int iSelectedTech = aWeightedTechs.ChooseByWeight(
        &fcn, "[ClansManager::GetBestTechStealForTribe] Choosing Weighted Tech");
    return static_cast<GameCore::TechTypes>(iSelectedTech);
}

// Linux XP2 RVA 0x263a460
int GameCore::Barbarian::ClansManager::CountConversionCandidatesAvailable() const {
    const auto* pkConfiguration = GameCore::Context::Globals::GetConfiguration();
    int iNumCandidates = 0;
    auto itr = pkConfiguration->GetPlayers().begin();
    while (itr != pkConfiguration->GetPlayers().end()) {
        if (int(itr->GetSlotStatus()) == 5) ++iNumCandidates;
        ++itr;
    }
    return iNumCandidates;
}

// Linux XP2 RVA 0x263a4e0
bool GameCore::Barbarian::ClansManager::IsTribeValidCityLocation(
    const GameCore::Barbarian::Instance * pkTribe) const {
    if (!pkTribe) return false;
    const GameCore::PlotCoord kTribeLocation = pkTribe->GetCampLocation();
    return GameCore::City::Placement::IsValidFoundLocation(
        static_cast<GameCore::PlayerTypes>(-1), kTribeLocation.x, kTribeLocation.y);
}

// Linux XP2 RVA 0x263a510
void GameCore::Barbarian::ClansManager::ClearTribeUniqueUnitClaim(GameCore::UnitTypes eUnitType) {
    for (auto& kClaim : m_aUniqueUnitClaims) {
        if (kClaim.m_eUnitType == eUnitType) {
            kClaim.m_iTribeIndex = -1;
            kClaim.m_iTurnClaimed = -1;
        }
    }
}

// Linux XP2 RVA 0x263a7f0
int GameCore::Barbarian::ClansManager::GetOperationInterval(
    const GameCore::Barbarian::Instance& kTribe,
    GameCore::Player::Operations::Types::TypeHash eOperationTypeHash) const {
    const auto* pkTribeInfo = GameCore::Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint>(kTribe.GetTribeType()));
    if (!pkTribeInfo) return 0;
    int iTurnInterval = 0;
    if (eOperationTypeHash == GameCore::Player::Operations::Types::HIRE_CLAN) {
        iTurnInterval = int(pkTribeInfo->GetProperty(0xa01fa79bu));
    } else if (eOperationTypeHash == GameCore::Player::Operations::Types::BRIBE_CLAN) {
        iTurnInterval = int(pkTribeInfo->GetProperty(0x4ce8f602u));
    } else if (eOperationTypeHash == GameCore::Player::Operations::Types::INCITE_CLAN) {
        iTurnInterval = int(pkTribeInfo->GetProperty(0x32a2418eu));
    }
    return GameCore::Rules::Economic::Get().AdjustForGameSpeed(iTurnInterval);
}

// Linux XP2 RVA 0x263a880
int GameCore::Barbarian::ClansManager::GetOperationConversionPointChange(
    const GameCore::Barbarian::Instance& kTribe,
    GameCore::Player::Operations::Types::TypeHash eOperationTypeHash) const {
    const auto* pkTribeInfo = GameCore::Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint>(kTribe.GetTribeType()));
    if (!pkTribeInfo) return 0;
    uint uiProperty = 0;
    switch (eOperationTypeHash) {
    case GameCore::Player::Operations::Types::HIRE_CLAN: uiProperty = 0xe7296347u; break;
    case GameCore::Player::Operations::Types::INCITE_CLAN: uiProperty = 0xedcccd3bu; break;
    case GameCore::Player::Operations::Types::BRIBE_CLAN: uiProperty = 0x3c16f937u; break;
    case GameCore::Player::Operations::Types::RANSOM_CLAN: uiProperty = 0x1f94481cu; break;
    default: break;
    }
    return uiProperty ? int(pkTribeInfo->GetProperty(uiProperty)) : 0;
}

// Linux XP2 RVA 0x263a910
int GameCore::Barbarian::ClansManager::GetRaidClanGoldReward(int, GameCore::PlayerTypes ePlayer) const {
    const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const auto eCampImprovement = GameCore::Context::Globals::GetMap()->GetImprovementBuilder()
        .GetBarbarianCampImprovement();
    if (int(eCampImprovement) == -1) return 0;
    const auto* pkImprovementInfo = GameCore::Definitions::GetImprovementDefinitions().At(
        static_cast<uint>(eCampImprovement));
    if (!pkImprovementInfo) return 0;
    const int iBaseReward = pkImprovementInfo->GetDispersalGold();
    const int iPlayerBonus = kPlayer.GetTreasury().GetGoldDispersalForImprovmenet(eCampImprovement).AsInt();
    const int iGold = iBaseReward + iPlayerBonus;
    return iGold ? GameCore::Rules::Economic::Get().AdjustForGameSpeed(iGold) : 0;
}

// Linux XP2 RVA 0x263a9b0
GameCore::UnitTypes GameCore::Barbarian::ClansManager::SelectBestTribeHireUnit(
    const GameCore::Barbarian::Instance& kTribe) const {
    const auto* pkTribeInfo = GameCore::Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint>(kTribe.GetTribeType()));
    if (!pkTribeInfo) return static_cast<GameCore::UnitTypes>(-1);

    eastl::vector<GameCore::UnitTypes> aBestAvailableUnits;
    GameCore::UnitTypes eTagUnit = static_cast<GameCore::UnitTypes>(kTribe.FindBestAvailableUnit(
        pkTribeInfo->GetMeleeTag()));
    if (int(eTagUnit) != -1) aBestAvailableUnits.push_back(eTagUnit);
    eTagUnit = static_cast<GameCore::UnitTypes>(kTribe.FindBestAvailableUnit(pkTribeInfo->GetScoutTag()));
    if (int(eTagUnit) != -1) aBestAvailableUnits.push_back(eTagUnit);
    eTagUnit = static_cast<GameCore::UnitTypes>(kTribe.FindBestAvailableUnit(pkTribeInfo->GetRangedTag()));
    if (int(eTagUnit) != -1) aBestAvailableUnits.push_back(eTagUnit);

    if (aBestAvailableUnits.size() <= 0)
        return static_cast<GameCore::UnitTypes>(-1);
    GameCore::UnitTypes eBestUnit = static_cast<GameCore::UnitTypes>(-1);
    int iBestCombat = 0;
    int iBestMoves = 0;
    {
        const auto& kUnitInfos = GameCore::Definitions::GetUnitDefinitions();
        for (const auto eEvalUnit : aBestAvailableUnits) {
            if (int(eEvalUnit) == -1) continue;
            const auto* pkEvalUnitInfo = kUnitInfos.At(static_cast<uint>(eEvalUnit));
            const int iEvalCombat = pkEvalUnitInfo->GetCombat() > pkEvalUnitInfo->GetRangedCombat()
                ? pkEvalUnitInfo->GetCombat() : pkEvalUnitInfo->GetRangedCombat();
            const int iEvalMoves = pkEvalUnitInfo->GetBaseMoves();
            bool bFoundBetter = false;
            if (iEvalCombat > iBestCombat) {
                bFoundBetter = true;
            } else if (iEvalCombat == iBestCombat) {
                const int iClaimingTribeIndex = GetUniqueUnitClaimTribe(eEvalUnit);
                const int iTribeIndex = kTribe.GetTribeIndex();
                if (iEvalMoves > iBestMoves || iClaimingTribeIndex == iTribeIndex)
                    bFoundBetter = true;
            }
            if (bFoundBetter) {
                eBestUnit = eEvalUnit;
                iBestCombat = iEvalCombat;
                iBestMoves = iEvalMoves;
            }
        }
    }
    return eBestUnit;
}

// Linux XP2 RVA 0x263aea0
void GameCore::Barbarian::ClansManager::OnTribeCreated(GameCore::Barbarian::Instance * pkTribe) {
    if (!pkTribe) return;
    RefreshAllTribeConversionValidity();
    const int iTribeIndex = pkTribe->GetTribeIndex();
    LogEvent(iTribeIndex, ::String::Basic("CREATED"));
}

// Linux XP2 RVA 0x263af10
void GameCore::Barbarian::ClansManager::OnTribeDestroyed(GameCore::Barbarian::Instance * pkTribe) {
    if (!pkTribe) return;
    Localization::String szMessage;
    {
        const auto& szMessageLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_DISPERSED_MESSAGE");
        szMessage = szMessageLookup;
    }
    Localization::String szSummary;
    {
        const auto& szSummaryLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_DISPERSED_SUMMARY");
        szSummary = szSummaryLookup;
    }
    szSummary << pkTribe->GetTribeNameReference()->GetTribeDisplayName();
    for (auto* pkPlayer : GameCore::Player::Manager::GetInstance().GetAlive()) {
        if (!pkPlayer->IsHuman()) continue;
        if (!pkPlayer->GetVisibility().IsRevealed(pkTribe->GetCampLocation())) continue;
        GameCore::Reporting::Notification::Send(
            pkPlayer->GetID(), 0x413b5499u,
            pkTribe->GetCampLocation(), szMessage, szSummary);
    }
    LogEvent(pkTribe->GetTribeIndex(), "DESTROYED");
}

// Linux XP2 RVA 0x263b140
void GameCore::Barbarian::ClansManager::OnTribeStoleTech(
    GameCore::Barbarian::Instance * pkTribe, GameCore::TechTypes eTech) {
    if (!pkTribe) return;
    const auto* pkTechInfo = GameCore::Definitions::GetTechnologyDefinitions().At(static_cast<uint>(eTech));
    const char* strTech = pkTechInfo ? pkTechInfo->GetName() : "Unknown Tech";
    ::String::Basic sLogString("");
    {
        Localization::String szTechName = Localization::Lookup(strTech);
        sLogString.Format("Stole Tech: %s", szTechName.toUTF8());
    }
    LogEvent(pkTribe->GetTribeIndex(), sLogString.c_str());
}

// Linux XP2 RVA 0x263b250
void GameCore::Barbarian::ClansManager::OnTribeClaimedUniqueUnit(
    GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnit) {
    if (!pkTribe) return;
    const auto* pkUnitInfo = GameCore::Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
    const char* strUnit = pkUnitInfo ? pkUnitInfo->GetName() : "Unknown Unit";
    ::String::Basic sLogString("");
    {
        Localization::String szUnitName = Localization::Lookup(strUnit);
        sLogString.Format("Claimed Unique Unit: %s", szUnitName.toUTF8());
    }
    LogEvent(pkTribe->GetTribeIndex(), sLogString.c_str());
}

// Linux XP2 RVA 0x263b360
void GameCore::Barbarian::ClansManager::OnTribeConvertedToCiv(
    GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes ePlayer) {
    if (!pkTribe) return;
    const auto& kPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(ePlayer);
    const char* strPlayer = kPlayer.GetConfiguration().GetCivilizationShortDescription();
    ::String::Basic sLogString("");
    {
        Localization::String szPlayerName = Localization::Lookup(strPlayer);
        sLogString.Format("CONVERTED into Civilization: %s", szPlayerName.toUTF8());
    }
    LogEvent(pkTribe->GetTribeIndex(), sLogString.c_str());
}

// Linux XP2 RVA 0x263b470
void GameCore::Barbarian::ClansManager::OnTribeRaided(
    GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer) {
    if (!pkTribe) return;
    const auto& kPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(eByPlayer);
    const char* strPlayer = kPlayer.GetConfiguration().GetCivilizationShortDescription();
    ::String::Basic sLogString("");
    {
        Localization::String szPlayerName = Localization::Lookup(strPlayer);
        sLogString.Format("Raided by %s", szPlayerName.toUTF8());
    }
    LogEvent(pkTribe->GetTribeIndex(), sLogString.c_str());
}

// Linux XP2 RVA 0x263b8b0
void GameCore::Barbarian::ClansManager::OnTribeBribed(
    GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer) {
    if (!pkTribe) return;
    Localization::String szMessage;
    {
        const auto& szMessageLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_BRIBED_MESSAGE");
        szMessage = szMessageLookup;
    }
    Localization::String szSummary;
    {
        const auto& szSummaryLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_BRIBED_SUMMARY");
        szSummary = szSummaryLookup;
    }
    szSummary << pkTribe->GetTribeNameReference()->GetTribeDisplayName();
    szSummary << pkTribe->GetPlayerBribeTurnsRemaining(eByPlayer);
    GameCore::Reporting::Notification::Send(
        eByPlayer, 0x8e4b63a9u,
        pkTribe->GetCampLocation(), szMessage, szSummary);
    const auto& kPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(eByPlayer);
    const char* strPlayer = kPlayer.GetConfiguration().GetCivilizationShortDescription();
    ::String::Basic sLogString("");
    {
        auto szPlayerName = Localization::Lookup(strPlayer);
        sLogString.Format("Bribed by %s", szPlayerName.toUTF8());
    }
    LogEvent(pkTribe->GetTribeIndex(), sLogString.c_str());
}

// Linux XP2 RVA 0x263bb20
void GameCore::Barbarian::ClansManager::OnTribeBribeExpired(
    GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes eByPlayer) {
    if (!pkTribe) return;
    const auto* pkPlayer = GameCore::Player::Manager::GetInstance().GetValidPlayer(eByPlayer);
    if (!pkPlayer || !pkPlayer->IsHuman()) return;
    Localization::String szMessage;
    {
        const auto& szMessageLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_BRIBE_EXPIRED_MESSAGE");
        szMessage = szMessageLookup;
    }
    Localization::String szSummary;
    {
        const auto& szSummaryLookup = Localization::Lookup("LOC_NOTIFICATION_CLAN_BRIBE_EXPIRED_SUMMARY");
        szSummary = szSummaryLookup;
    }
    szSummary << pkTribe->GetTribeNameReference()->GetTribeDisplayName();
    GameCore::Reporting::Notification::Send(
        eByPlayer, 0xe441a24bu,
        pkTribe->GetCampLocation(), szMessage, szSummary);
}

// Linux XP2 RVA 0x263c460
void GameCore::Barbarian::ClansManager::OnGameTurnEnded(uint uiCurrentTurn) {
    for (const auto& kTribe : m_pBarbarianManager->GetTribes()) {
        if (!kTribe.IsAlive()) continue;
        const Data::TypedVariant* pkLastRaidProp =
            kTribe.GetDynamicProperties().FindVariant(0x2e7b14d7u);
        if (!pkLastRaidProp || uint(*pkLastRaidProp) != uiCurrentTurn) continue;
        const auto* pkCampPlot = GameCore::Context::Globals::GetMap()->GetPlotUnchecked(
            kTribe.GetCampLocation());
        if (!pkCampPlot || pkCampPlot->GetUnitCount() <= 0) continue;
        auto* pkEditTribe = m_pBarbarianManager->GetTribe(kTribe.GetTribeIndex());
        pkEditTribe->ExpelForeignUnitsFromCamp();
        pkEditTribe->CreateDefender(kTribe.GetCampLocation());
    }
}

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x263c5c0
void ClansManager::LogEvent(int iTribeIndex, ::String::Basic sEvent) {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0xcd7a5a71u);
    if (!log || !log->IsEnabled()) return;
    const auto* tribeName = m_pBarbarianManager->GetTribe(iTribeIndex)->GetTribeNameReference();
    const char* name = tribeName ? tribeName->GetTribeDisplayName() : "Unnamed Tribe";
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    ::String::Basic text("");
    text.Format("%i, %i, %s, %s", gameTurn, iTribeIndex, Localization::Lookup(name).toUTF8(), sEvent.c_str());
    log->MessageV(text.c_str());
}

} // namespace GameCore::Barbarian

// Linux XP2 RVA 0x263c710
void GameCore::Barbarian::ClansManager::OnCityBuilt(GameCore::City::Instance * pkCity) {
    RefreshAllTribeConversionValidity();
    for (auto& kTribe : m_pBarbarianManager->EditTribes()) {
        if (kTribe.GetPlayerBribeTurnsRemaining(pkCity->GetOwner()) > 0)
            kTribe.ExpelTribeUnitsFromPlayerTerritory(pkCity->GetOwner());
    }
}
