#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/Strategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_Priority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/VictoryRequirements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include <cstring>
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include <algorithm>
#include <utility>
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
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
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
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
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/Agenda.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.parts/Building_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x21d7fe0
OStream& operator<<(OStream& stream, const GameCore::AI::VictoryStrategy& value) {
    const unsigned int version = 4;
    stream << version;
    stream << (value.m_player != nullptr ? value.m_player->GetID() : GameCore::PlayerTypes::NO_PLAYER);
    WriteIndexHashArray(stream, value.m_pursuingStrategies.data(),
                        GameCore::Definitions::GetStrategyDefinitions());
    WriteIndexHashArray(stream, value.m_forbiddenStrategies.data(),
                        GameCore::Definitions::GetStrategyDefinitions());
    WriteIndexHashArray(stream, value.m_mustChangeState.data(),
                        GameCore::Definitions::GetStrategyDefinitions());
    WriteIndexHashArray(stream, value.m_meetsExclusiveCondition.data(),
                        GameCore::Definitions::GetStrategyDefinitions());
    WriteIndexHashArray(stream, value.m_nextTurnChangeAllowed.data(),
                        GameCore::Definitions::GetStrategyDefinitions());
    WriteIndexHashArray(stream, value.m_yieldPriorities.data(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_pseudoYieldPriorities.data(),
                        GameCore::Definitions::GetYieldDefinitions());
    return stream;
}

// Linux XP2 RVA 0x21d8170
IStream& operator>>(IStream& stream, GameCore::AI::VictoryStrategy& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    if (player != GameCore::PlayerTypes::NO_PLAYER) {
        value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
        value.InitializeLists(value.m_player.edit());
    }
    ReadIndexHashArray(stream, value.m_pursuingStrategies.data(),
                        GameCore::Definitions::GetStrategyDefinitions());
    ReadIndexHashArray(stream, value.m_forbiddenStrategies.data(),
                        GameCore::Definitions::GetStrategyDefinitions());
    ReadIndexHashArrayVersioned(stream, value.m_mustChangeState.data(),
                                GameCore::Definitions::GetStrategyDefinitions(), version, 2, false);
    ReadIndexHashArrayVersioned(stream, value.m_meetsExclusiveCondition.data(),
                                GameCore::Definitions::GetStrategyDefinitions(), version, 4, false);
    ReadIndexHashArrayVersioned(stream, value.m_nextTurnChangeAllowed.data(),
                                GameCore::Definitions::GetStrategyDefinitions(), version, 3, -1);
    ReadIndexHashArrayVersioned(stream, value.m_yieldPriorities.data(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 2, GameCore::FixedPoint(0));
    ReadIndexHashArrayVersioned(stream, value.m_pseudoYieldPriorities.data(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 2, GameCore::FixedPoint(0));
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x21d87b0
VictoryStrategy::VictoryStrategy()
    : m_player(nullptr) {
    // XP2 leaves m_isDone for BeginTurn.
}

// Linux XP2 RVA 0x21d89a0
void VictoryStrategy::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
    InitializeLists(m_player.edit());
}

// Linux XP2 RVA 0x21d8f90
void VictoryStrategy::Uninitialize() {
    m_pursuingStrategies.clear();
    m_forbiddenStrategies.clear();
    m_nextTurnChangeAllowed.clear();
    m_pseudoYieldPriorities.clear();
    m_yieldPriorities.clear();
}

// Linux XP2 RVA 0x21d9740
void VictoryStrategy::LogVictories(bool startedExclusive) const {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x1dc59580u);
    if (!log || !log->IsEnabled()) return;
    const auto& definitions = Definitions::GetStrategyDefinitions();
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    for (size_t i = 0; i < definitions.GetCount(); ++i) {
        if (m_mustChangeState[i]) {
            log->Message("%d, %d, %s, %s", gameTurn, m_player->GetID(),
                         definitions.At(static_cast<uint>(i))->GetStrategyType(),
                         m_forbiddenStrategies[i] ? "Forbidden"
                         : !m_pursuingStrategies[i] ? "Stopped"
                         : m_meetsExclusiveCondition[i] ? "Exclusive" : "Following");
        } else if (startedExclusive && m_pursuingStrategies[i]
                   && definitions.At(static_cast<uint>(i))->GetVictoryReference()) {
            log->Message("%d, %d, %s, %s", gameTurn, m_player->GetID(),
                         definitions.At(static_cast<uint>(i))->GetStrategyType(), "Exclusive");
        }
    }
}

// Linux XP2 RVA 0x21d89f0
void VictoryStrategy::InitializePostLoad() {
    const auto& strategies = Definitions::GetStrategyDefinitions();
    for (unsigned i = 0; i < strategies.GetCount(); ++i)
        if (m_pursuingStrategies[i]) StartStrategy(*strategies.At(i), false);
}

// Linux XP2 RVA 0x21d8fd0
void VictoryStrategy::DoTurnActivate() {
    const auto& strategies = Definitions::GetStrategyDefinitions();
    bool hasExclusiveVictoryStrategy = false;
    unsigned exclusiveStrategy = 0;
    bool startedExclusive = false;
    for (unsigned i = 0, n_end = strategies.GetCount(); i < n_end; ++i) {
        if (!strategies.At(i)->GetVictoryReference() || !m_meetsExclusiveCondition[i] ||
            (!m_pursuingStrategies[i] && !m_mustChangeState[i])) continue;
        exclusiveStrategy = i;
        hasExclusiveVictoryStrategy = true;
        break;
    }
    if (hasExclusiveVictoryStrategy) {
        for (unsigned j = 0; j < strategies.GetCount(); ++j) {
            if (!strategies.At(j)->GetVictoryReference() || j == exclusiveStrategy) continue;
            const bool pursuing = m_pursuingStrategies[j];
            bool& mustChange = m_mustChangeState[j];
            if (pursuing == true) startedExclusive = true;
            mustChange = pursuing;
        }
    }
    for (unsigned i = 0; i < strategies.GetCount(); ++i) {
        if (!m_mustChangeState[i]) continue;
        if (m_pursuingStrategies[i]) {
            if (strategies.At(i)) EndStrategy(*strategies.At(i), true);
            m_pursuingStrategies[i] = false;
        } else if (!m_forbiddenStrategies[i]) {
            if (strategies.At(i)) StartStrategy(*strategies.At(i), true);
            m_pursuingStrategies[i] = true;
        }
    }
    LogVictories(startedExclusive);
}

// Linux XP2 RVA 0x21d9ea0
bool VictoryStrategy::IsPursuingStrategy(int iStrategyIndex) const {
    const auto& strategies = Definitions::GetStrategyDefinitions();
    return iStrategyIndex >= 0 && iStrategyIndex < static_cast<int>(strategies.GetCount()) &&
           m_pursuingStrategies[iStrategyIndex];
}

// Linux XP2 RVA 0x21d9e40
void VictoryStrategy::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetVictoryStrategyHandler();
    handler.ExecuteAgendaQuery(m_extraStrategyConditions, agenda, m_player->GetHandicap());
}

// Linux XP2 RVA 0x21d8390
void VictoryStrategy::InitializeLists(const GameCore::Player::Instance * player) {
    const auto& victoryStrategies = Definitions::GetStrategyDefinitions();
    if (GlobalAi::HasAiPersonality(player)) {
        const GameCore::LeaderTypes leaderType = GlobalAi::GetLeaderType(player);
        auto& strategyListReader =
            Context::Globals::GetGame()->GetGlobalAi().GetVictoryStrategyHandler();
        if (leaderType != static_cast<GameCore::LeaderTypes>(-1)) {
            const auto* leader = Definitions::GetLeaderDefinitions().At(unsigned(leaderType));
            const char* leaderName = leader->GetLeaderType();
            strategyListReader.ExecuteLeaderQuery(m_extraStrategyConditions, leaderName,
                player->GetCivilizationType(), player->GetHandicap());
        } else {
            m_extraStrategyConditions.assign(Definitions::GetStrategyDefinitions().GetCount(), 0);
        }
    }

    m_pursuingStrategies.assign(victoryStrategies.GetCount(), false);
    m_forbiddenStrategies.assign(victoryStrategies.GetCount(), false);
    m_mustChangeState.assign(victoryStrategies.GetCount(), false);
    m_meetsExclusiveCondition.assign(victoryStrategies.GetCount(), false);
    m_nextTurnChangeAllowed.assign(victoryStrategies.GetCount(), -1);
    m_pseudoYieldPriorities.assign(Definitions::GetPseudoYieldDefinitions().GetCount(),
        FixedPointT<8>(0));
    m_yieldPriorities.assign(Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));

    auto* logging = Context::Globals::GetLogging();
    logging->SetLogFileName(0x1dc59580u, L"AI_Victories.csv", 0,
        "Game Turn, Player, Strategy, Status");
    Context::Globals::GetLogging()->SetTypeEnabled(0x1dc59580u,
        Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

// Linux XP2 RVA 0x21d9960
void VictoryStrategy::Execute(const uint32 nThreadID) {
    const auto& victoryStrategies = Definitions::GetStrategyDefinitions();
    std::fill(m_mustChangeState.begin(), m_mustChangeState.end(), false);
    std::fill(m_meetsExclusiveCondition.begin(), m_meetsExclusiveCondition.end(), false);
    GameCore::AI::VictorySupportFunctions& supportFcns =
        Context::Globals::GetGame()->GetGlobalAi().GetVictorySupport();
    const GameCore::Game::VictoryManager& victoryManager =
        Context::Globals::GetGame()->GetVictoryManager();
    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();

    for (unsigned i = 0; i < victoryStrategies.GetCount(); ++i) {
        if (m_forbiddenStrategies[i]) continue;

        const GameCore::Definition::Strategy * const & strategy = victoryStrategies.At(i);
        if (strategy->GetVictoryReference() && !victoryManager.IsVictoryEnabled(
                static_cast<GameCore::VictoryTypes>(
                    strategy->GetVictoryReference()->GetCollectionIndex()))) {
            m_forbiddenStrategies[i] = true;
            m_mustChangeState[i] = true;
            continue;
        }

        if (static_cast<int>(unsigned(strategy->GetNumConditionsNeeded()) +
                m_extraStrategyConditions[i]) >
                static_cast<int>(strategy->GetConditionCollection().GetCount())) {
            m_forbiddenStrategies[i] = true;
            m_mustChangeState[i] = true;
            continue;
        }

        bool hasExclusionCondition = false;
        int numConditionsMet = 0;
        for (const GameCore::Definition::StrategyCondition * const & cond :
                strategy->GetConditionCollection()) {
            if (cond && supportFcns.MeetsCondition(cond->GetConditionFunctionHash(), *m_player,
                    cond->GetThresholdValue(), cond->GetStringValue())) {
                if (!cond->IsExclusive()) {
                    ++numConditionsMet;
                } else {
                    m_meetsExclusiveCondition[i] = true;
                }
                if (cond->IsDisqualifier()) {
                    m_forbiddenStrategies[i] = true;
                    m_mustChangeState[i] = true;
                    numConditionsMet = -1;
                    break;
                }
                if (cond->IsForbidden()) hasExclusionCondition = true;
            }
        }
        if (hasExclusionCondition) {
            m_mustChangeState[i] = m_pursuingStrategies[i];
        } else if (numConditionsMet >= 0 && currentTurn >= m_nextTurnChangeAllowed[i]) {
            const int numConditionsNeeded = static_cast<int>(
                unsigned(strategy->GetNumConditionsNeeded()) + m_extraStrategyConditions[i]);
            if (numConditionsMet < numConditionsNeeded)
                m_mustChangeState[i] = m_pursuingStrategies[i];
            else
                m_mustChangeState[i] = !m_pursuingStrategies[i];
        }
    }
    m_isDone = true;
}

// Linux XP2 RVA 0x21d8a70
void VictoryStrategy::StartStrategy(const GameCore::Definition::Strategy & strategy,
                                    bool signalStart) {
    for (const GameCore::Definition::Strategy_YieldPriority * const & yieldChangeRef :
            strategy.GetYieldCollection()) {
        if (yieldChangeRef) {
            if (yieldChangeRef->GetYieldReference()) {
                m_yieldPriorities[yieldChangeRef->GetYieldReference()->GetCollectionIndex()] +=
                    FixedPointT<8>(static_cast<float>(yieldChangeRef->GetPercentageDelta()) * 0.01f);
            }
            if (yieldChangeRef->GetPseudoYieldReference()) {
                m_pseudoYieldPriorities[yieldChangeRef->GetPseudoYieldReference()->GetCollectionIndex()] +=
                    FixedPointT<8>(static_cast<float>(yieldChangeRef->GetPercentageDelta()) * 0.01f);
            }
        }
    }

    const GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>&
        aiListDefinitions = Definitions::GetAiListDefinitions();
    GameCore::AI::GlobalAi& globalAi = Context::Globals::GetGame()->GetGlobalAi();
    for (const GameCore::Definition::Strategy_Priority * const & listRef :
            strategy.GetPriorityCollection()) {
        if (listRef) {
            const char* szListType = listRef->GetListType();
            for (GameCore::Definition::AiList * const & aiList : aiListDefinitions) {
                if (std::strcmp(szListType, aiList->GetListType()) == 0) {
                    const unsigned int listHash = Utilities::MakeHash(aiList->GetSystem());
                    switch (listHash) {
                    case 0x7436a90fu:
                        globalAi.GetYieldBonusHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0xd1258a11u:
                        globalAi.GetYieldSensitivityHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x413f7bdeu:
                        globalAi.GetPseudoYieldBonusHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0xd83be4e8u:
                        globalAi.GetCitySiteHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0xab05df1fu:
                        globalAi.GetTechsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x14310ae1u:
                        globalAi.GetTriggeredTreesHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x51650becu:
                        globalAi.GetOperationsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0xe9d065dcu:
                        globalAi.GetCitySettlementHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x15ed6580u:
                        globalAi.GetDistrictsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x5a1a2e0du:
                        globalAi.GetProjectsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0xea560de1u:
                        globalAi.GetScoutUseHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x54ab82b5u:
                        globalAi.GetDiploActionHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0xe501003fu:
                        globalAi.GetAgendaHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x6ffd0612u:
                        globalAi.GetAgendaHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x0751ffb9u:
                        globalAi.GetCommemorationsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }

    if (signalStart == true) {
        m_nextTurnChangeAllowed[strategy.GetCollectionIndex()] = static_cast<int>(
            unsigned(Context::Globals::GetGame()->GetCurrentGameTurn()) + MIN_TIME_IN_STRATEGY);
        Context::Globals::GetGame()->GetSignals().OnAiStrategyChange.Dispatch(
            *m_player, strategy.GetCollectionIndex(), true);
    }
}

// Linux XP2 RVA 0x21d9210
void VictoryStrategy::EndStrategy(const GameCore::Definition::Strategy & strategy,
                                  bool signalEnd) {
    m_nextTurnChangeAllowed[strategy.GetCollectionIndex()] = static_cast<int>(
        unsigned(Context::Globals::GetGame()->GetCurrentGameTurn()) + MIN_TIME_IN_STRATEGY);

    for (const GameCore::Definition::Strategy_YieldPriority * const & yieldChangeRef :
            strategy.GetYieldCollection()) {
        if (yieldChangeRef) {
            if (yieldChangeRef->GetYieldReference()) {
                m_yieldPriorities[yieldChangeRef->GetYieldReference()->GetCollectionIndex()] -=
                    FixedPointT<8>(static_cast<float>(yieldChangeRef->GetPercentageDelta()) * 0.01f);
            }
            if (yieldChangeRef->GetPseudoYieldReference()) {
                m_pseudoYieldPriorities[yieldChangeRef->GetPseudoYieldReference()->GetCollectionIndex()] -=
                    FixedPointT<8>(static_cast<float>(yieldChangeRef->GetPercentageDelta()) * 0.01f);
            }
        }
    }

    const GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>&
        aiListDefinitions = Definitions::GetAiListDefinitions();
    GameCore::AI::GlobalAi& globalAi = Context::Globals::GetGame()->GetGlobalAi();
    for (const GameCore::Definition::Strategy_Priority * const & listRef :
            strategy.GetPriorityCollection()) {
        if (listRef) {
            const char* szListType = listRef->GetListType();
            for (GameCore::Definition::AiList * const & aiList : aiListDefinitions) {
                if (std::strcmp(szListType, aiList->GetListType()) == 0) {
                    const unsigned int listHash = Utilities::MakeHash(aiList->GetSystem());
                    switch (listHash) {
                    case 0x7436a90fu:
                        globalAi.GetYieldBonusHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0xd1258a11u:
                        globalAi.GetYieldSensitivityHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x413f7bdeu:
                        globalAi.GetPseudoYieldBonusHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0xd83be4e8u:
                        globalAi.GetCitySiteHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0xab05df1fu:
                        globalAi.GetTechsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x14310ae1u:
                        globalAi.GetTriggeredTreesHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x51650becu:
                        globalAi.GetOperationsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0xe9d065dcu:
                        globalAi.GetCitySettlementHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x15ed6580u:
                        globalAi.GetDistrictsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x5a1a2e0du:
                        globalAi.GetProjectsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0xea560de1u:
                        globalAi.GetScoutUseHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x54ab82b5u:
                        globalAi.GetDiploActionHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0xe501003fu:
                        globalAi.GetAgendaHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x6ffd0612u:
                        globalAi.GetAgendaHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x0751ffb9u:
                        globalAi.GetCommemorationsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }

    if (signalEnd == true)
        Context::Globals::GetGame()->GetSignals().OnAiStrategyChange.Dispatch(
            *m_player, strategy.GetCollectionIndex(), false);
}

// Linux XP2 RVA 0x21d8620
AutoVariableString VictoryStrategy::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Player: ");
    text << (m_player != nullptr ? m_player->GetID() : PlayerTypes::NO_PLAYER);
    text.append(", Strategies: ");
    text << m_pursuingStrategies;
    text.append(", Forbidden: ");
    text << m_forbiddenStrategies;
    text.append(", MustChangeState: ");
    text << m_mustChangeState;
    text.append(", Next change: ");
    text << m_nextTurnChangeAllowed;
    text.append(", Yields: ");
    text << m_yieldPriorities;
    text.append(", PseudoYields: ");
    text << m_pseudoYieldPriorities;
    text.append(", Deltas: ");
    text << m_extraStrategyConditions;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21d85d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::VictoryStrategy & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {
VictoryStrategy::~VictoryStrategy() = default;
}

namespace GameCore {
extern YieldTypes YIELD_FAITH, YIELD_CULTURE, YIELD_SCIENCE;
extern PseudoYieldTypes PSEUDOYIELD_GPP_PROPHET;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21d9db0
bool VictorySupportFunctions::MeetsCondition(uint conditionHash, const GameCore::Player::Instance & player, int threshold, const char * stringVal) {
    auto found = m_victoryConditionFunctions.find(conditionHash);
    if (found != m_victoryConditionFunctions.end())
        return m_victoryConditionFunctions[conditionHash](player, threshold, stringVal);
    return false;
}

// Linux XP2 RVA 0x21dba50
bool VictorySupportFunctions::IsOnIsland(const GameCore::Player::Instance & player, int threshold, const char *) {
    return player.GetGrandStrategicAI().IsOnIsland();
}

// Linux XP2 RVA 0x21dbca0
void VictorySupportFunctions::Uninitialize() {
    m_victoryConditionFunctions.clear();
}

// Linux XP2 RVA 0x21d9f10
void VictorySupportFunctions::Initialize() {
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Good Faith City"))] =
        // Linux XP2 RVA 0x21dc250
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return GoodYieldCity(player, threshold, GameCore::YIELD_FAITH);
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Founded Religion"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::FoundedReligion);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Unconverted Cities"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::UnconvertedCities);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Good Culture City"))] =
        // Linux XP2 RVA 0x21dc350
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return GoodYieldCity(player, threshold, GameCore::YIELD_CULTURE);
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Good Culture"))] =
        // Linux XP2 RVA 0x21dc450
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return GoodYieldEmpire(player, threshold, GameCore::YIELD_CULTURE);
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Great Writer"))] =
        // Linux XP2 RVA 0x21dc550
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return HasGreatPerson(player, threshold,
                                  GameCore::Definitions::GetGreatPersonClassDefinitions().Find(
                                      GameCore::Utilities::MakeHash("GREAT_PERSON_CLASS_WRITER")));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Great Artist"))] =
        // Linux XP2 RVA 0x21dc680
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return HasGreatPerson(player, threshold,
                                  GameCore::Definitions::GetGreatPersonClassDefinitions().Find(
                                      GameCore::Utilities::MakeHash("GREAT_PERSON_CLASS_ARTIST")));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Great Musician"))] =
        // Linux XP2 RVA 0x21dc7b0
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return HasGreatPerson(player, threshold,
                                  GameCore::Definitions::GetGreatPersonClassDefinitions().Find(
                                      GameCore::Utilities::MakeHash("GREAT_PERSON_CLASS_MUSICIAN")));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Great Works"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasGreatWorks);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Tourists Taken"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::TouristsTaken);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Taken Capital"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasTakenCapital);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Opponents"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasOpponents);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Leads Military"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::AheadInMilitary);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Leads Score"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::AheadInScore);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Next Lower Score"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::LeadsNextPlaceInScore);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Good Tech City"))] =
        // Linux XP2 RVA 0x21dc8e0
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return GoodYieldCity(player, threshold, GameCore::YIELD_SCIENCE);
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Ancient"))] =
        // Linux XP2 RVA 0x21dc9e0
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_ANCIENT"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Classical"))] =
        // Linux XP2 RVA 0x21dcaf0
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_CLASSICAL"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Medieval"))] =
        // Linux XP2 RVA 0x21dcc00
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_MEDIEVAL"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Renaissance"))] =
        // Linux XP2 RVA 0x21dcd10
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_RENAISSANCE"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Industrial"))] =
        // Linux XP2 RVA 0x21dce20
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_INDUSTRIAL"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Modern"))] =
        // Linux XP2 RVA 0x21dcf30
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_MODERN"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Atomic"))] =
        // Linux XP2 RVA 0x21dd040
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_ATOMIC"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Information"))] =
        // Linux XP2 RVA 0x21dd150
        [this](const GameCore::Player::Instance & player, int threshold, const char *) {
            return IsInEra(player, threshold, GameCore::Utilities::MakeHash("ERA_INFORMATION"));
        };
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Science Wonders"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasScientificWonder);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Tech Lead"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasTechLead);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Finished Space Project"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::FinishedSpaceProject);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Lags Military"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::BehindInMilitary);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Diplomatic Victory Points"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasTakenCapital);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Leads Diplomatic Victory Points"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasTakenCapital);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Percentage Diplomatic Victory Points"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasTakenCapital);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Agenda"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HasAgenda);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Has Settle Spot"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::CanSeeSettleSpot);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Fewer Cities"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::FewCities);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Cities Under Threat"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::FewCityUnderThreat);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Major Civ Wars"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::FewMajorWars);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is In Dark Age"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::IsInDarkAge);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Call Lua Function"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::CallLuaFunction);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is On Island"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::IsOnIsland);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Cannot Found Religion"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::CannotFoundReligion);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Handicap at or below"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::HandicapBelow);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Religion Destroyed"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::ReligionDestroyed);
    m_victoryConditionFunctions[static_cast<const uint &>(GameCore::Utilities::MakeHash("Is Not Major"))] =
        GameCore::Message::Slot(this, &VictorySupportFunctions::IsNotMajorCiv);
}

// Linux XP2 RVA 0x21db850
bool VictorySupportFunctions::FewCities(const GameCore::Player::Instance & player, int threshold, const char *) {
    return static_cast<int>(player.GetCities().GetCount()) <= threshold;
}

// Linux XP2 RVA 0x21dbb50
bool VictorySupportFunctions::HandicapBelow(const GameCore::Player::Instance & player, int threshold, const char *) {
    return static_cast<int>(player.GetHandicap()) <= threshold;
}

// Linux XP2 RVA 0x21dbc90
bool VictorySupportFunctions::IsNotMajorCiv(const GameCore::Player::Instance & player, int threshold, const char *) {
    return !player.IsMajor();
}

// Linux XP2 RVA 0x21daab0
bool VictorySupportFunctions::FoundedReligion(const GameCore::Player::Instance & player, int, const char *) {
    return player.GetReligion().HasCreatedReligion();
}

// Linux XP2 RVA 0x21db920
bool VictorySupportFunctions::FewMajorWars(const GameCore::Player::Instance & player, int threshold, const char *) {
    return player.GetDiplomacy().NumMajorCivWars() <= threshold;
}

// Linux XP2 RVA 0x21db940
bool VictorySupportFunctions::IsInDarkAge(const GameCore::Player::Instance & player, int, const char *) {
    return GameCore::Game::Eras::Get().HasDarkAge(player.GetID());
}

// Linux XP2 RVA 0x21db7f0
bool VictorySupportFunctions::CanSeeSettleSpot(const GameCore::Player::Instance & player, int threshold, const char *) {
    GameCore::PlotCoord bestSpot;
    return player.GetGrandStrategicAI().GetBestSettleLocation(bestSpot, GameCore::PlotCoord{}) >= threshold;
}

// Linux XP2 RVA 0x21dbf30
bool VictorySupportFunctions::IsInEra(const GameCore::Player::Instance & player, int, uint eraHash) {
    const auto * era = GameCore::Definitions::GetEraDefinitions().Find(eraHash);
    if (era && static_cast<int>(player.GetEra()) != -1) {
        const int currentChronology = GameCore::Definitions::GetEraDefinitions()
                                          .At(static_cast<uint32>(player.GetEra()))->GetChronologyIndex();
        const int requiredChronology = era->GetChronologyIndex();
        if (currentChronology >= requiredChronology) return true;
    }
    return false;
}

// Linux XP2 RVA 0x21dac90
bool VictorySupportFunctions::HasGreatWorks(const GameCore::Player::Instance & player, int threshold, const char *) {
    int numGreatWorks = 0;
    for (const auto & greatWork : GameCore::Game::Culture::Get().GetGreatWorks()) {
        if (greatWork.m_ePlayer == player.GetID()) ++numGreatWorks;
    }
    return numGreatWorks >= threshold;
}

// Linux XP2 RVA 0x21dad10
bool VictorySupportFunctions::TouristsTaken(const GameCore::Player::Instance & player, int threshold,
                                             const char *) {
    int touristsNeeded = 0;
    const auto & aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    const auto aliveMajorsEnd = aliveMajors.end();
    auto aliveMajor = aliveMajors.begin();
    for (; aliveMajorsEnd != aliveMajor; ++aliveMajor) {
        if ((*aliveMajor)->GetID() != player.GetID()) {
            touristsNeeded = std::max(touristsNeeded, (*aliveMajor)->GetCulture().GetStaycationers());
        }
    }
    if (touristsNeeded <= 0) return false;
    const int touristsTo = player.GetCulture().GetTouristsTo();
    touristsNeeded = static_cast<int>(static_cast<float>(touristsNeeded * threshold) * 0.01f);
    if (touristsTo >= touristsNeeded) return true;
    return false;
}

// Linux XP2 RVA 0x21dadd0
bool VictorySupportFunctions::HasTakenCapital(const GameCore::Player::Instance & player, int threshold,
                                               const char *) {
    int numCapitalsTaken = 0;
    for (const auto & city : player.GetCities()) {
        if (city.IsOriginalCapital() && city.GetOriginalOwner() != player.GetID()) ++numCapitalsTaken;
    }
    return numCapitalsTaken >= threshold;
}

// Linux XP2 RVA 0x21daad0
bool VictorySupportFunctions::UnconvertedCities(const GameCore::Player::Instance & player, int threshold,
                                                 const char *) {
    int numNonreligiousCities = 0;
    const auto & knowledge = player.GetTargets().GetKnowledgeBase();
    for (const auto & cityKnowledge : knowledge.GetKnownCities()) {
        if (static_cast<int>(cityKnowledge.GetReligion()) <= 0) ++numNonreligiousCities;
    }
    return numNonreligiousCities >= threshold;
}

// Linux XP2 RVA 0x21db390
bool VictorySupportFunctions::HasScientificWonder(const GameCore::Player::Instance & player, int threshold,
                                                    const char *) {
    int numValidWonders = 0;
    for (auto* const& bldgDef : GameCore::Definitions::GetBuildingDefinitions()) {
        if (bldgDef->IsIsWonder()) {
            for (const auto& bldgYield : bldgDef->GetYieldChanges()) {
                if (bldgYield && bldgYield->GetYieldReference()->GetCollectionIndex() ==
                        static_cast<uint32>(GameCore::YIELD_SCIENCE)) {
                    for (const auto& city : player.GetCities()) {
                        if (city.GetBuildings().HasBuilding(
                                static_cast<GameCore::BuildingTypes>(bldgDef->GetCollectionIndex()))) {
                            ++numValidWonders;
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
    return numValidWonders >= threshold;
}

// Linux XP2 RVA 0x21db770
bool VictorySupportFunctions::HasAgenda(const GameCore::Player::Instance & player, int, const char * agendaName) {
    const auto * agendaDef = GameCore::Definitions::GetAgendaDefinitions().Find(agendaName);
    const GameCore::AgendaTypes agenda = agendaDef
        ? static_cast<GameCore::AgendaTypes>(agendaDef->GetCollectionIndex())
        : static_cast<GameCore::AgendaTypes>(-1);
    const auto & playerAgendas = player.GetAgendas();
    return std::find(playerAgendas.begin(), playerAgendas.end(), agenda) != playerAgendas.end();
}

// Linux XP2 RVA 0x21db5f0
bool VictorySupportFunctions::FinishedSpaceProject(const GameCore::Player::Instance & player, int threshold,
                                                    const char *) {
    int numCompleted = 0;
    const auto & playerStats = player.GetStats();
    for (const auto & project : GameCore::Definitions::GetProjectDefinitions()) {
        if (project->IsSpaceRace() &&
            playerStats.GetNumProjectsAdvanced(static_cast<GameCore::ProjectTypes>(project->GetCollectionIndex())) > 0)
            ++numCompleted;
    }
    return numCompleted >= threshold;
}

// Linux XP2 RVA 0x21db0b0
bool VictorySupportFunctions::LeadsNextPlaceInScore(const GameCore::Player::Instance & player, int threshold,
                                                     const char *) {
    const int numAliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajorsCount();
    const int score = player.GetScore();
    int ranking = numAliveMajors;
    const auto & aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    int nextLowestScore = -1;
    for (const auto * aliveMajor : aliveMajors) {
        const int currentScore = aliveMajor->GetScore();
        if (currentScore < score) {
            --ranking;
            if (currentScore >= nextLowestScore || nextLowestScore < 0) nextLowestScore = currentScore;
        }
    }
    return nextLowestScore + threshold < score;
}

// Linux XP2 RVA 0x21dae90
bool VictorySupportFunctions::HasOpponents(const GameCore::Player::Instance & player, int threshold, const char *) {
    int numOpponents = 0;
    const auto & playerDiplomacy = player.GetDiplomacy();
    for (const GameCore::PlayerTypes & other : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (playerDiplomacy.HasDenounced(other) || playerDiplomacy.HasBeenDenouncedBy(other) ||
            playerDiplomacy.IsAtWarWith(other)) {
            ++numOpponents;
        }
    }
    return numOpponents >= threshold;
}

// Linux XP2 RVA 0x21db870
bool VictorySupportFunctions::FewCityUnderThreat(const GameCore::Player::Instance & player, int threshold,
                                                  const char *) {
    int numUnderThreat = 0;
    for (const auto & city : player.GetCities()) {
        if (city.GetCityBuildAI().IsUnderThreat()) {
            if (threshold <= numUnderThreat) return false;
            ++numUnderThreat;
        }
    }
    return true;
}

// Linux XP2 RVA 0x21daf30
bool VictorySupportFunctions::AheadInMilitary(const GameCore::Player::Instance & player, int threshold,
                                               const char *) {
    int numAliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajorsCount();
    int ranking = numAliveMajors;
    const int currentRanking = static_cast<int>(threshold * 0.01f * numAliveMajors + 0.5f);
    const int militaryScore = player.GetStats().GetMilitaryStrength(static_cast<GameCore::DomainTypes>(-1), true);
    for (const GameCore::Player::Instance * const & aliveMajor :
         GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (aliveMajor->GetStats().GetMilitaryStrength(static_cast<GameCore::DomainTypes>(-1), true) > militaryScore &&
            --ranking <= currentRanking)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x21db000
bool VictorySupportFunctions::AheadInScore(const GameCore::Player::Instance & player, int threshold, const char *) {
    int numAliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajorsCount();
    int ranking = numAliveMajors;
    const int currentRanking = static_cast<int>(threshold * 0.01f * numAliveMajors + 0.5f);
    const int score = player.GetScore();
    for (const auto * aliveMajor : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (aliveMajor->GetScore() > score && --ranking <= currentRanking) return true;
    }
    return false;
}

// Linux XP2 RVA 0x21db520
bool VictorySupportFunctions::HasTechLead(const GameCore::Player::Instance & player, int threshold,
                                           const char *) {
    int ranking = 0;
    const int currentRanking = static_cast<int>(threshold * 0.01f * GameCore::Player::Manager::GetInstance().GetAliveMajorsCount() + 0.5f);
    const int numTechs = player.GetStats().GetNumTechsResearched();
    for (const GameCore::Player::Instance * const & aliveMajor :
         GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (aliveMajor->GetStats().GetNumTechsResearched() > numTechs) {
            if (ranking >= currentRanking) return false;
            ++ranking;
        }
    }
    return true;
}

// Linux XP2 RVA 0x21db680
bool VictorySupportFunctions::BehindInMilitary(const GameCore::Player::Instance & player, int threshold,
                                                const char *) {
    const int militaryScore = player.GetStats().GetMilitaryStrength(static_cast<GameCore::DomainTypes>(-1), true);
    int ranking = 1;
    const float rankingFraction = threshold * -0.01f + 1.0f;
    const int currentRanking = static_cast<int>(rankingFraction * GameCore::Player::Manager::GetInstance().GetAliveMajorsCount() + 0.5f);
    for (const GameCore::Player::Instance * const & aliveMajor :
         GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (aliveMajor->GetStats().GetMilitaryStrength(static_cast<GameCore::DomainTypes>(-1), true) > militaryScore &&
            ++ranking >= currentRanking)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x21dba70
bool VictorySupportFunctions::CannotFoundReligion(const GameCore::Player::Instance & player, int,
                                                   const char *) {
    if (player.GetReligion().HasCreatedReligion()) return false;
    const auto & greatPersonClasses = GameCore::Definitions::GetGreatPersonClassDefinitions();
    auto gpClass = greatPersonClasses.begin();
    const auto gpClassEnd = greatPersonClasses.end();
    for (; gpClass != gpClassEnd; ++gpClass) {
        if ((*gpClass)->GetPseudoYieldReference() &&
            (*gpClass)->GetPseudoYieldReference()->GetCollectionIndex() ==
                static_cast<uint32>(GameCore::PSEUDOYIELD_GPP_PROPHET)) {
            const auto & timeline = GameCore::Game::GreatPeople::Get();
            const GameCore::GreatPersonClassTypes prophetClass =
                static_cast<GameCore::GreatPersonClassTypes>((*gpClass)->GetCollectionIndex());
            return !timeline.IsClassAvailable(prophetClass) && timeline.CountPeopleReceivedByPlayer(prophetClass, player.GetID()) == 0;
        }
    }
    return true;
}

// Linux XP2 RVA 0x21dbb70
bool VictorySupportFunctions::ReligionDestroyed(const GameCore::Player::Instance & player, int,
                                                  const char *) {
    if (player.GetReligion().HasCreatedReligion()) {
        const GameCore::ReligionTypes foundedReligion = player.GetReligion().GetReligionTypeCreated();
        if (foundedReligion == GameCore::ReligionTypes::NO_RELIGION) return false;
        for (GameCore::Player::Instance * const & alivePlayer : GameCore::Player::Manager::GetInstance().GetAlive()) {
            for (const auto & city : alivePlayer->GetCities()) {
                if (city.GetReligion().GetMajorityReligion() == foundedReligion) return false;
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x21dbcb0
bool VictorySupportFunctions::GoodYieldCity(const GameCore::Player::Instance & player, int threshold,
                                             GameCore::YieldTypes yield) {
    for (const auto & city : player.GetCities().GetList()) {
        if (city.GetCityBuildAI().YieldAdvantage(yield, false) >= GameCore::FixedPoint{threshold}) return true;
    }
    return false;
}

// Linux XP2 RVA 0x21dbd90
bool VictorySupportFunctions::GoodYieldEmpire(const GameCore::Player::Instance & player, int threshold,
                                               GameCore::YieldTypes yield) {
    const auto playerYield = player.GetStats().GetYield(yield, true);
    const auto & playerDiplomacy = player.GetDiplomacy();
    int ranking = 0;
    int numMajorsMet = 0;
    const auto & aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    auto major = aliveMajors.begin();
    const auto majorEnd = aliveMajors.end();
    for (; major != majorEnd; ++major) {
        if ((*major)->GetID() == player.GetID()) {
            ++ranking;
            ++numMajorsMet;
        } else if (playerDiplomacy.HasMet((*major)->GetID())) {
            ++numMajorsMet;
            if ((*major)->GetStats().GetYield(yield, true) <= playerYield) ++ranking;
        }
    }
    const int neededRanking = numMajorsMet * threshold / 100;
    return ranking >= neededRanking;
}

// Linux XP2 RVA 0x21db970
bool VictorySupportFunctions::CallLuaFunction(const GameCore::Player::Instance& player, int threshold, const char* functionName) {
#ifndef C6_HEADLESS
    if (functionName) {
        GameCore::Lua::Args::Handle args;
        GameCore::Interfaces::IScriptSystem1* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
        args->Push(static_cast<int>(player.GetID()));
        args->Push(threshold);
        bool result = false;
        if (GameCore::Lua::Utility::CallHook(scriptSystem, functionName, args.get(), result)) return result;
    }
#endif
    return false;
}

VictorySupportFunctions::VictorySupportFunctions() = default;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21dbee0
bool VictorySupportFunctions::HasGreatPerson(const GameCore::Player::Instance & player, int threshold,
                                              const GameCore::Definition::GreatPersonClass * gpType) {
    if (!gpType) return false;
    const GameCore::GreatPersonClassTypes greatPerson =
        static_cast<GameCore::GreatPersonClassTypes>(gpType->GetCollectionIndex());
    return GameCore::Game::GreatPeople::Get().CountPeopleReceivedByPlayer(greatPerson, player.GetID()) >= threshold;
}

} // namespace GameCore::AI
