#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2c050b0
OStream& operator<<(OStream& stream, const GameCore::Trade::Manager& value) {
    stream << CurrentVersion;
    stream << value.m_kGraph;
    stream << value.m_iTotalRoutesCreated;
    return stream;
}

// Linux XP2 RVA 0x2c05100
IStream& operator>>(IStream& stream, GameCore::Trade::Manager& value) {
    int version;
    stream >> version;
    stream >> value.m_kGraph;
    stream >> value.m_iTotalRoutesCreated;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_TradeRouteYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/InitializeOnUse.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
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
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_TradeRouteYield.parts/District_TradeRouteYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.parts/Era_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Route.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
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

namespace GameCore { extern YieldTypes YIELD_GOLD; }

// Linux XP2 RVA 0x2c066b0
bool GameCore::Trade::Manager::IsInstantRoadPlacement(GameCore::PlayerTypes) const { return false; }

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c05290
Manager * Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Trade_Manager.cpp"),
        0x61, 0x33, 0) Manager();
}

// Linux XP2 RVA 0x2c05300
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("Trade::Manager"), AutoVariable::GetSyncManager()),
      m_iTotalRoutesCreated(AutoVariableString("m_iTotalRoutesCreated"), m_syncArchive, 0, false) {
    Player::ComponentID componentID(PlayerTypes(-1), 0, Player::ComponentID::GAME_TRADEMANAGER);
    m_syncArchive.SetID(componentID.GetBits());
}

// Linux XP2 RVA 0x2c05670
void Manager::SubscribeToSignals() {
    Game::Instance * pGame = Context::Globals::EditGame();
    if (!pGame) return;
    m_onUnitDestroyed = pGame->GetSignals().OnUnitDestroyed.Subscribe(
        Message::Slot(this, &Manager::OnUnitDestroyed));
    m_onCityDestroyed = pGame->GetSignals().OnCityDestroyed.Subscribe(
        Message::Slot(this, &Manager::OnCityDestroyed));
    m_onPlayerDestroyed = pGame->GetSignals().OnPlayerDestroyed.Subscribe(
        Message::Slot(this, &Manager::OnPlayerDestroyed));
    m_onWarDeclared = pGame->GetSignals().OnWarDeclared.Subscribe(
        Message::Slot(this, &Manager::OnWarDeclared));
}

// Linux XP2 RVA 0x2c06c60
void Manager::CleanupRemovedRoute(const CityRouteInfo & removedRoute, bool relocateTrader,
                                  RouteEndedReason reason) {
    const Player::CityID & originCity = removedRoute.m_kOriginCity;
    const Player::CityID & destinationCity = removedRoute.m_kDestinationCity;
    if (!originCity.IsValid() || originCity.GetOwner() == PlayerTypes::NO_PLAYER ||
        !destinationCity.IsValid() || destinationCity.GetOwner() == PlayerTypes::NO_PLAYER) return;
    Player::Instance * pOwner = &Context::Globals::GetPlayer(originCity.GetOwner());
    const PlotIndexArray * pPath = m_kGraph.GetPathToCity(originCity, destinationCity);
    if (pPath) UpdateCitiesAlongPath(*pPath, originCity.GetOwner(), -1);
    LogRouteEnded(reason, originCity, destinationCity, removedRoute.m_kRoute);

    Context::Globals::GetGame()->GetSignals().OnResourceTraded.Dispatch(
        removedRoute.m_kRoute.GetResourceTypeAttached(), destinationCity, originCity);
    const Player::UnitID traderUnit = removedRoute.m_kRoute.GetTraderUnit();
    const Map::Instance & kMap = Map::GetInstance();
    PlotCoord originalTraderLocation;
    originalTraderLocation.SetInvalid();
    auto&& r_ = pOwner->GetUnits();
    if (r_.Find(traderUnit.GetID())) {
        originalTraderLocation = r_.Find(traderUnit.GetID())->GetLocation();
        if (relocateTrader && originalTraderLocation.IsValid() && !r_.Find(traderUnit.GetID())->IsDead() &&
            !r_.Find(traderUnit.GetID())->IsDelayedDeath()) {
            PlotCoord preferredLocation;
            preferredLocation.SetInvalid();
            City::Instance * pOriginCity = pOwner->GetCities().Find(originCity.GetID());
            if (pOriginCity && !pOriginCity->IsDelayedDeath())
                preferredLocation = pOriginCity->GetLocation();
            RelocateTrader(r_.Find(traderUnit.GetID()), preferredLocation);
        }
    }

    Player::Instance * pDestinationPlayer = &Context::Globals::GetPlayer(destinationCity.GetOwner());
    const bool successfulCompletion = reason == RouteEndedReason::EXPIRED;
    Context::Globals::GetGame()->GetSignals().OnTradeRouteEnded.Dispatch(
        pOwner, pDestinationPlayer, originCity, destinationCity, successfulCompletion);
    Reporting::Event::Send(0x20f2116e, static_cast<int>(pOwner->GetID()));
    // XP2 requires the removed route to retain its path for reporting.
    for (int iPlot : *pPath) {
        const Map::Plot::Instance * pPlot = kMap.GetPlot(iPlot);
        if (pPlot && pPlot->IsRoute()) {
            Map::Route::Connections nConnectivityMask =
                Map::EditInstance().GetRouteBuilder().CalculateRouteConnectivity(pPlot, 0x3f);
            Reporting::Event::Send(Reporting::Event::Type(0x7b65ff2eu, 0xa5eea1c0u),
                                   pPlot->GetLocation(), nConnectivityMask.GetHighBits(),
                                   nConnectivityMask.GetLowBits());
        }
    }
    Reporting::Event::Send(0x67e685cau, originalTraderLocation, static_cast<int>(pOwner->GetID()));
    Reporting::Event::Send(0x5d706996u, originCity, destinationCity);
}

// Linux XP2 RVA 0x2c06420
void Manager::LogRouteStarted(Player::CityID originCity, Player::CityID destinationCity,
                              const Route & route) const {
    LogEvent("Route Started", originCity, destinationCity, route.toLogString().c_str());
}

// Linux XP2 RVA 0x2c0bf90
void Manager::LogRouteEnded(RouteEndedReason reason, Player::CityID originCity,
                            Player::CityID destinationCity, const Route & route) const {
    ::String::Basic sReason = "";
    switch (reason) {
    case RouteEndedReason::EXPIRED: sReason = "Expired"; break;
    case RouteEndedReason::CANCELED: sReason = "Canceled"; break;
    case RouteEndedReason::PLUNDERED: sReason = "Plundered"; break;
    case RouteEndedReason::UNIT_DESTROYED: sReason = "Unit Destroyed"; break;
    case RouteEndedReason::CITY_DESTROYED: sReason = "City Destroyed"; break;
    case RouteEndedReason::PLAYER_DESTROYED: sReason = "Player Destroyed"; break;
    case RouteEndedReason::WAR_DECLARED: sReason = "War Declared"; break;
    case RouteEndedReason::DISABLED_BY_EFFECT: sReason = "Disabled by Effect"; break;
    default: sReason = "UNKNOWN"; break;
    }
    ::String::Basic sEvent("");
    sEvent.Format("Route Ended (%s)", sReason.c_str());
    LogEvent(sEvent.c_str(), originCity, destinationCity, route.toLogString().c_str());
}

// Linux XP2 RVA 0x2c0c740
void Manager::LogEvent(const char * event, Player::CityID originCity,
                       Player::CityID destinationCity, const char * otherInfo) const {
    Interfaces::ILogFile1 * pLogFile = Context::Globals::GetLogging()->GetLogFile(0x8fb4f0c7u);
    if (!pLogFile || !pLogFile->IsEnabled()) return;
    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    ::String::Basic line("");
    line.Format("%d, %s, %s, %s", currentTurn, event,
                pOriginCity ? pOriginCity->GetName() : "Invalid Origin City",
                pDestinationCity ? pDestinationCity->GetName() : "Invalid Dest City");
    if (otherInfo) {
        line.Append(",");
        line.Append(otherInfo);
    }
    pLogFile->Message(line.c_str());
}

// Linux XP2 RVA 0x2c05a00
void Manager::StartRoute(Unit::Instance & traderUnit, Player::CityID originCity,
                         Player::CityID destinationCity, ResourceTypes resourceType) {
    Player::Instance & originPlayer = Context::Globals::GetGame()->GetPlayer(originCity.GetOwner());
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    City::Instance * pDestinationCity = City::CManager::EditCity(destinationCity);
    if (pOriginCity && pDestinationCity && CanStartRouteWithResource(originCity, destinationCity, resourceType)) {
        if (!HasExistingPath(originCity, destinationCity)) {
            PlotIndexArray newPath;
            [[maybe_unused]] const bool foundNewPath = FindNewPath(originCity, destinationCity, newPath);
            m_kGraph.AddPathToCity(originCity, destinationCity, newPath);
        }

        Route tradeRoute;
        tradeRoute.Initialize(m_iTotalRoutesCreated++, Context::Globals::GetGame()->GetCurrentGameTurn(),
                              traderUnit.GetComponentID(), originCity, destinationCity);
        traderUnit.EditTrade().SetActiveRoute(originCity, destinationCity);
        if (resourceType != ResourceTypes::NO_RESOURCE) {
            const int resourceAmount = 1;
            tradeRoute.SetResourceAttached(resourceType, resourceAmount);
        }
        m_kGraph.AddRouteToCity(originCity, destinationCity, tradeRoute);
        LogRouteStarted(originCity, destinationCity, tradeRoute);

        Context::Globals::GetGame()->GetSignals().OnResourceTraded.Dispatch(resourceType, originCity, destinationCity);
        Route * rRoute = EditTempRoute(originCity, destinationCity);
        if (rRoute) {
            rRoute->SetFinalizing();
            Context::Globals::GetGame()->GetSignals().OnPotentialTradeRouteEnded.Dispatch(
                &originPlayer, &Context::Globals::GetGame()->GetPlayer(pDestinationCity->GetOwner()),
                originCity, destinationCity);
            DestroyTempRoute(*rRoute);
        }

        const PlotIndexArray * pPath = m_kGraph.GetPathToCity(originCity, destinationCity);
        if (pPath) {
            UpdateCitiesAlongPath(*pPath, originPlayer.GetID(), 1);
            if (IsInstantRoadPlacement(originPlayer.GetID()))
                PlaceRoadAlongPath(*pPath, originPlayer.GetID());
        }

        if (originPlayer.GetTrade().IsImmediateTradingPost()) {
            if (!pDestinationCity->GetTrade().HasActiveTradingPost(originCity.GetOwner()) &&
                !pDestinationCity->GetTrade().HasInactiveTradingPost(originCity.GetOwner())) {
                Context::Globals::GetGame()->GetSignals().TradePostToBeCreated.Dispatch(
                    pDestinationCity, originPlayer);
                pDestinationCity->EditTrade().SetHasConstructedTradingPost(originCity.GetOwner(), true);
                Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_TRADING_POST_CREATED_MESSAGE");
                Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_TRADING_POST_IMMEDIATELY_CREATED_SUMMARY");
                szSummary << pDestinationCity->GetName();
                Reporting::Notification::Send(originCity.GetOwner(), 0xb2a63b95u,
                                              pDestinationCity->GetLocation(), szMessage, szSummary);
            }
        }

        Context::Globals::GetGame()->GetSignals().OnTradeRouteStarted.Dispatch(originCity, destinationCity);
        Reporting::Event::Send(0x20f2116eu, static_cast<int>(originPlayer.GetID()));
        Reporting::Event::Send(0x78932d93u, traderUnit.GetLocation(), static_cast<int>(originPlayer.GetID()));
        Reporting::Event::Send(0x5d706996u, originCity, destinationCity);
    }
}

// Linux XP2 RVA 0x2c06210
bool Manager::FindNewPath(Player::CityID originCity, Player::CityID destinationCity,
                          PlotIndexArray & pathPlots) const {
    pathPlots.clear();
    const Map::Instance * pMap = Context::Globals::GetMap();
    if (!pMap) return false;
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    if (!pOriginCity || !pDestinationCity) return false;

    bool success = false;
    const PlotIndexArray * pReversePath = m_kGraph.GetPathToCity(destinationCity, originCity);
    if (pReversePath) {
        for (auto reverseItr = pReversePath->rbegin(); reverseItr != pReversePath->rend(); ++reverseItr)
            pathPlots.push_back(*reverseItr);
        success = true;
    } else {
        Pathfinder::ResultNodeArray kReversePath;
        success = Movement::TestPath(originCity.GetOwner(), pOriginCity->GetLocation(),
                                     pDestinationCity->GetLocation(), 0, &kReversePath);
        if (success) {
            for (int i = static_cast<int>(kReversePath.size() - 1); i >= 0; --i) {
                const Map::Plot::Instance * pPlot = pMap->GetPlot(kReversePath.at(i).GetLocation());
                if (pPlot) pathPlots.push_back(pPlot->GetIndex());
            }
        }
    }
    return success;
}

// Linux XP2 RVA 0x2c065d0
void Manager::UpdateCitiesAlongPath(const PlotIndexArray & pathPlots, PlayerTypes tradePlayer, int routeChange) {
    if (pathPlots.empty()) return;
    if (routeChange < -1 || routeChange > 1) routeChange = Utilities::Range(routeChange, -1, 1);
    const Map::Instance * pMap = Context::Globals::GetMap();
    if (!pMap) return;
    for (int plotIndex : pathPlots) {
        const Map::Plot::Instance * pPlot = pMap->GetPlot(plotIndex);
        if (!pPlot || !pPlot->IsCity()) continue;
        City::Instance * pCity = City::CManager::EditCityAt(static_cast<unsigned>(plotIndex));
        if (!pCity || pCity->GetOwner() == tradePlayer) continue;
        pCity->EditTrade().ChangeNumForeignRoutesPassingThrough(routeChange);
    }
}

// Linux XP2 RVA 0x2c06870
void Manager::ExpireRoute(Player::CityID originCity, Player::CityID destinationCity) {
    if (!HasOutgoingRoute(originCity, destinationCity)) return;
    CityRouteInfo expiredRoute;
    m_kGraph.RemoveRouteByCityPair(originCity, destinationCity, expiredRoute);
    City::Instance * pOriginCity = City::CManager::EditCity(originCity);
    City::Instance * pDestinationCity = City::CManager::EditCity(destinationCity);
    if (pOriginCity && pDestinationCity) {
        if (!pOriginCity->GetTrade().HasActiveTradingPost(originCity.GetOwner()) &&
            !pOriginCity->GetTrade().HasInactiveTradingPost(originCity.GetOwner())) {
            Context::Globals::GetGame()->GetSignals().TradePostToBeCreated.Dispatch(
                pOriginCity, Context::Globals::GetPlayer(originCity.GetOwner()));
            pOriginCity->EditTrade().SetHasConstructedTradingPost(originCity.GetOwner(), true);
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_TRADING_POST_CREATED_MESSAGE");
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_TRADING_POST_CREATED_SUMMARY");
            szSummary << pOriginCity->GetName();
            Reporting::Notification::Send(originCity.GetOwner(), 0xb2a63b95u,
                                              pOriginCity->GetLocation(), szMessage, szSummary);
        }
        if (!pDestinationCity->GetTrade().HasActiveTradingPost(originCity.GetOwner()) &&
            !pDestinationCity->GetTrade().HasInactiveTradingPost(originCity.GetOwner())) {
            Context::Globals::GetGame()->GetSignals().TradePostToBeCreated.Dispatch(
                pDestinationCity, Context::Globals::GetPlayer(originCity.GetOwner()));
            pDestinationCity->EditTrade().SetHasConstructedTradingPost(originCity.GetOwner(), true);
            Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_TRADING_POST_CREATED_MESSAGE");
            Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_TRADING_POST_CREATED_SUMMARY");
            szSummary << pDestinationCity->GetName();
            Reporting::Notification::Send(originCity.GetOwner(), 0xb2a63b95u,
                                              pDestinationCity->GetLocation(), szMessage, szSummary);
        }
        CleanupRemovedRoute(expiredRoute, true, RouteEndedReason::EXPIRED);
    }
}

// Linux XP2 RVA 0x2c066c0
void Manager::PlaceRoadAlongPath(const PlotIndexArray & pathPlots, PlayerTypes tradePlayer) {
    if (pathPlots.empty()) return;
    const Map::Instance * pMap = Context::Globals::GetMap();
    if (!pMap) return;
    for (int plotIndex : pathPlots) {
        const Map::Plot::Instance * pPlot = pMap->GetPlot(plotIndex);
        if (!pPlot) continue;
        RouteTypes routeType = pMap->GetRouteBuilder().GetBestRouteToBuild(
            pPlot, tradePlayer, UnitTypes::NO_UNIT);
        if (routeType == RouteTypes::NO_ROUTE) continue;
        if (!pMap->GetRouteBuilder().CanHaveRoute(pPlot, routeType)) continue;
        if (pPlot->GetRouteType() != routeType || pPlot->IsRoutePillaged()) {
            Map::Plot::Instance * editPlot = Map::EditInstance().EditPlot(plotIndex);
            Map::EditInstance().GetRouteBuilder().SetRouteType(editPlot, routeType, tradePlayer);
        }
        if (!pPlot->IsRoute()) continue;
        Map::Route::Connections nConnectivityMask =
            Map::EditInstance().GetRouteBuilder().CalculateRouteConnectivity(pPlot, 0x3f);
        Reporting::Event::Type eventType(0x7b65ff2eu, 0xa5eea1c0u);
        const int highBits = nConnectivityMask.GetHighBits();
        const int lowBits = nConnectivityMask.GetLowBits();
        Reporting::Event::Send(eventType, pPlot->GetLocation(), highBits, lowBits);
    }
}

// Linux XP2 RVA 0x2c07e90
bool Manager::IsRouteAllowed(Player::CityID originCity, Player::CityID destinationCity, bool ignoreCapacity) {
    if (originCity == destinationCity) return false;
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    if (!pOriginCity || !pDestinationCity) return false;
    Player::Instance & originPlayer = Context::Globals::GetPlayer(originCity.GetPlayer());
    Player::Instance & destinationPlayer = Context::Globals::GetPlayer(destinationCity.GetPlayer());

    if (originCity.GetPlayer() != destinationCity.GetPlayer()) {
        if (!originPlayer.GetDiplomacy().HasMet(destinationCity.GetPlayer())) return false;
        if (originPlayer.IsAtWarWith(destinationCity.GetPlayer())) return false;
        const bool bMajorCivInvolved = originPlayer.IsMajor() || destinationPlayer.IsMajor();
        const bool bMinorCivInvolved = !originPlayer.IsMajor() || !destinationPlayer.IsMajor();
        if (bMajorCivInvolved &&
            (originPlayer.GetTrade().IsInternationalMajorsTradeDisabled() ||
             destinationPlayer.GetTrade().IsInternationalMajorsTradeDisabled())) return false;
        if (bMinorCivInvolved &&
            (originPlayer.GetTrade().IsInternationalMinorsTradeDisabled() ||
             destinationPlayer.GetTrade().IsInternationalMinorsTradeDisabled())) return false;
    } else {
        if (originPlayer.GetTrade().IsDomesticTradeDisabled()) return false;
    }

    const Map::Player::Visibility::Instance & visibility =
        Context::Globals::GetPlayerVisibility(originPlayer.GetID());
    if (!visibility.IsRevealed(pOriginCity->GetLocation())) return false;
    if (originPlayer.IsMajor() && !visibility.IsRevealed(pDestinationCity->GetLocation())) return false;
    if (HasOutgoingRoute(originCity, destinationCity)) return false;
    if (!ignoreCapacity &&
        CountOutgoingRoutes(originCity.GetPlayer()) >= originPlayer.GetTrade().GetOutgoingRouteCapacity())
        return false;
    return true;
}

// Linux XP2 RVA 0x2c08270
bool Manager::FindPotentialRouteDestinations(const Unit::Instance & traderUnit,
                                              PlotIndexFixedArray * pDestinations) {
    if (pDestinations) pDestinations->clear();
    const Definition::Unit * pUnitInfo =
        Definitions::GetUnitDefinitions().At(static_cast<uint>(traderUnit.GetType()));
    if (!pUnitInfo) return false;
    if (!pUnitInfo->IsMakeTradeRoute()) return false;
    const Map::Plot::Instance * originPlot = traderUnit.GetPlot();
    if (!originPlot) return false;
    if (!originPlot->IsCity()) return false;
    const Player::CityID originCity = originPlot->GetCityAttributes().GetWorkingCity();
    if (originCity.GetOwner() != traderUnit.GetOwner()) return false;
    for (Player::Instance * pkPlayer : Player::Manager::GetInstance().GetAlive()) {
        if (pkPlayer->IsBarbarian()) continue;
        const Player::Cities & kPlayerCities = pkPlayer->GetCities();
        for (auto destinationCity = kPlayerCities.Begin(); destinationCity != kPlayerCities.End(); ++destinationCity) {
            if (!CanStartRoute(originCity, destinationCity->GetComponentID(), false)) continue;
            const Map::Plot::Instance * pDestinationPlot = destinationCity->GetPlot();
            if (pDestinationPlot) {
                if (!pDestinations) return true;
                pDestinations->push_back(static_cast<uint>(pDestinationPlot->GetIndex()));
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2c085c0
FixedPoint Manager::CalculateOriginYieldFromPotentialRoute(Player::CityID originCity,
                                                            Player::CityID destinationCity,
                                                            YieldTypes yield) const {
    FixedPoint value(0);
    const bool domestic = originCity.GetOwner() == destinationCity.GetOwner();
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    if (pOriginCity && pDestinationCity) {
        const City::Districts & kOriginCityDistricts = pOriginCity->GetDistricts();
        const City::Districts & kDestinationCityDistricts = pDestinationCity->GetDistricts();
        const auto & districtTradeYields = Definitions::GetDistrict_TradeRouteYieldDefinitions();
        for (auto it = districtTradeYields.begin(); it != districtTradeYields.end(); ++it) {
            if (static_cast<int>(yield) == (*it)->GetYieldReference()->GetCollectionIndex()) {
                const auto district = static_cast<DistrictTypes>((*it)->GetDistrictReference()->GetCollectionIndex());
                value += FixedPoint(
                    kOriginCityDistricts.GetNumDistrictsOfType(district, true, false) * (*it)->GetYieldChangeAsOrigin());
                const int destinationDistricts = kDestinationCityDistricts.GetNumDistrictsOfType(district, true, false);
                if (domestic)
                    value += FixedPoint(
                        destinationDistricts * (*it)->GetYieldChangeAsDomesticDestination());
                else
                    value += FixedPoint(
                        destinationDistricts * (*it)->GetYieldChangeAsInternationalDestination());
            }
        }
    }
    return value;
}

// Linux XP2 RVA 0x2c08780
void Manager::CalculateOriginYieldsFromPotentialRoute(Player::CityID originCity,
                                                       Player::CityID destinationCity,
                                                       FixedPointBufferVector * paYields) const {
    const uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    paYields->assign(uiYieldCount, FixedPoint(0));
    const bool domestic = originCity.GetOwner() == destinationCity.GetOwner();
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    if (pOriginCity && pDestinationCity) {
        const City::Districts & kOriginCityDistricts = pOriginCity->GetDistricts();
        const City::Districts & kDestinationCityDistricts = pDestinationCity->GetDistricts();
        const auto & districtTradeYields = Definitions::GetDistrict_TradeRouteYieldDefinitions();
        for (auto it = districtTradeYields.begin(); it != districtTradeYields.end(); ++it) {
            const auto yield = static_cast<YieldTypes>((*it)->GetYieldReference()->GetCollectionIndex());
            if (static_cast<uint>(yield) < uiYieldCount) {
                const auto district = static_cast<DistrictTypes>((*it)->GetDistrictReference()->GetCollectionIndex());
                (*paYields)[static_cast<int>(yield)] += FixedPoint(
                    kOriginCityDistricts.GetNumDistrictsOfType(district, true, false) * (*it)->GetYieldChangeAsOrigin());
                const int destinationDistricts = kDestinationCityDistricts.GetNumDistrictsOfType(district, true, false);
                if (domestic)
                    (*paYields)[static_cast<int>(yield)] += FixedPoint(
                        destinationDistricts * (*it)->GetYieldChangeAsDomesticDestination());
                else
                    (*paYields)[static_cast<int>(yield)] += FixedPoint(
                        destinationDistricts * (*it)->GetYieldChangeAsInternationalDestination());
            }
        }
    }
}

// Linux XP2 RVA 0x2c08f00
void Manager::CountTransportationFeaturesAlongPath(const PlotIndexArray & pathPlots,
                                                    PlayerTypes tradePlayer,
                                                    PathTransportationFeatures & transportationFeatures,
                                                    bool includeOrigin) const {
    if (pathPlots.empty()) return;
    const Map::Instance * pMap = Context::Globals::GetMap();
    if (!pMap) return;
    for (int i = includeOrigin ? 0 : 1; i < static_cast<int>(pathPlots.size()); ++i) {
        const int plotIndex = pathPlots[static_cast<unsigned>(i)];
        const Map::Plot::Instance * pPlot = pMap->GetPlot(plotIndex);
        if (!pPlot) continue;
        if (pPlot->IsCity()) {
            const City::Instance * pCity = City::CManager::GetCityAt(static_cast<unsigned>(plotIndex));
            if (pCity && pCity->GetTrade().HasActiveTradingPost(tradePlayer)) {
                if (pCity->GetOwner() != tradePlayer) ++transportationFeatures.foreignTradingPosts;
                else ++transportationFeatures.ownTradingPosts;
            }
        } else {
            if (pPlot->HasCityAttributes() &&
                pPlot->GetCityAttributes().IsDomainValid(DomainTypes(2)) &&
                pPlot->GetCityAttributes().IsDomainValid(DomainTypes(0)))
                ++transportationFeatures.multipleDomainFeatures;
        }
        if (i >= 1) {
            const Map::Plot::Instance * pPreviousPlot = pMap->GetPlot(pathPlots[static_cast<unsigned>(i - 1)]);
            if (pPreviousPlot && pMap->GetPlotDistance(pPreviousPlot->GetLocation(), pPlot->GetLocation()) > 1)
                ++transportationFeatures.portalUses;
        }
        if (pPlot->IsRoute() && !pPlot->IsRoutePillaged()) {
            const RouteTypes bestRoute = pMap->GetRouteBuilder().GetBestRoutePossibleInGame();
            if (bestRoute != RouteTypes::NO_ROUTE && bestRoute == pPlot->GetRouteType())
                ++transportationFeatures.bestRouteTiles;
        }
        if (pPlot->IsWater()) ++transportationFeatures.waterTiles;
    }
}

// Linux XP2 RVA 0x2c08a80
FixedPoint Manager::CalculateOriginYieldFromPath(Player::CityID originCity,
                                                  Player::CityID destinationCity,
                                                  YieldTypes yield) const {
    if (originCity.GetOwner() == PlayerTypes::NO_PLAYER ||
        destinationCity.GetOwner() == PlayerTypes::NO_PLAYER) return FixedPoint(0);
    int pathLength = 0;
    PathTransportationFeatures transportationFeatures;
    const PlotIndexArray *const pExistingPath = GetExistingPath(originCity, destinationCity);
    if (pExistingPath) {
        pathLength = static_cast<int>(pExistingPath->size());
        CountTransportationFeaturesAlongPath(*pExistingPath, originCity.GetOwner(), transportationFeatures, false);
    } else {
        PlotIndexArray newPath;
        if (FindNewPath(originCity, destinationCity, newPath)) {
            pathLength = static_cast<int>(newPath.size());
            CountTransportationFeaturesAlongPath(newPath, originCity.GetOwner(), transportationFeatures, false);
        }
    }

    const Player::Trade & originPlayerTrade = Context::Globals::GetPlayer(originCity.GetOwner()).GetTrade();
    FixedPoint value(0);
    value += originPlayerTrade.GetYieldPerTradingPostInForeignCity(yield) *
             FixedPoint(transportationFeatures.foreignTradingPosts);
    value += originPlayerTrade.GetYieldPerTradingPostInOwnCity(yield) *
             FixedPoint(transportationFeatures.ownTradingPosts);
    FixedPoint valueFromPathLength =
        originPlayerTrade.GetYieldPerPathTile(yield) * FixedPoint(pathLength);
    valueFromPathLength += originPlayerTrade.GetYieldPerPathTile(yield) / FixedPoint(2);
    value += FixedPoint(valueFromPathLength.Floor());
    if (pathLength > 0 && yield == YIELD_GOLD) {
        int transportationEfficiencyScore = transportationFeatures.CalculateTransportationEfficiencyScore();
        FixedPoint transportationEfficiencyRatio = FixedPoint(transportationEfficiencyScore) / FixedPoint(pathLength);
        transportationEfficiencyRatio =
            transportationEfficiencyRatio <
                    FixedPoint(Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO())
                ? transportationEfficiencyRatio
                : FixedPoint(Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO());
        if (transportationEfficiencyRatio > FixedPoint(0)) {
            FixedPoint baseGoldAmount =
                CalculateOriginYieldFromPotentialRoute(originCity, destinationCity, yield);
            FixedPoint modifiedGoldAmount = baseGoldAmount * transportationEfficiencyRatio;
            value += modifiedGoldAmount;
        }
    }
    return value;
}

// Linux XP2 RVA 0x2c09140
void Manager::CalculateOriginYieldsFromPath(Player::CityID originCity,
                                            Player::CityID destinationCity,
                                            FixedPointBufferVector * paYields) const {
    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    paYields->assign(uiYieldCount, FixedPoint(0));
    if (originCity.GetOwner() == PlayerTypes::NO_PLAYER ||
        destinationCity.GetOwner() == PlayerTypes::NO_PLAYER) return;
    int pathLength = 0;
    PathTransportationFeatures transportationFeatures;
    const PlotIndexArray *const pExistingPath = GetExistingPath(originCity, destinationCity);
    if (pExistingPath) {
        pathLength = static_cast<int>(pExistingPath->size());
        CountTransportationFeaturesAlongPath(*pExistingPath, originCity.GetOwner(), transportationFeatures, false);
    } else {
        PlotIndexArray newPath;
        if (FindNewPath(originCity, destinationCity, newPath)) {
            pathLength = static_cast<int>(newPath.size());
            CountTransportationFeaturesAlongPath(newPath, originCity.GetOwner(), transportationFeatures, false);
        }
    }

    const Player::Trade & originPlayerTrade = Context::Globals::GetPlayer(originCity.GetOwner()).GetTrade();
    for (uint uiYield = 0; uiYield < uiYieldCount; ++uiYield) {
        const YieldTypes yield = static_cast<YieldTypes>(uiYield);
        (*paYields)[uiYield] += originPlayerTrade.GetYieldPerTradingPostInForeignCity(yield) *
                                FixedPoint(transportationFeatures.foreignTradingPosts);
        (*paYields)[uiYield] += originPlayerTrade.GetYieldPerTradingPostInOwnCity(yield) *
                                FixedPoint(transportationFeatures.ownTradingPosts);
        FixedPoint valueFromPathLength =
            originPlayerTrade.GetYieldPerPathTile(yield) * FixedPoint(pathLength);
        valueFromPathLength += originPlayerTrade.GetYieldPerPathTile(yield) / FixedPoint(2);
        (*paYields)[uiYield] += FixedPoint(valueFromPathLength.Floor());
        if (yield == YIELD_GOLD && pathLength > 0) {
            int transportationEfficiencyScore = transportationFeatures.CalculateTransportationEfficiencyScore();
            FixedPoint transportationEfficiencyRatio = FixedPoint(transportationEfficiencyScore) / FixedPoint(pathLength);
            transportationEfficiencyRatio =
                transportationEfficiencyRatio <
                        FixedPoint(Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO())
                    ? transportationEfficiencyRatio
                    : FixedPoint(Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO());
            if (transportationEfficiencyRatio > FixedPoint(0)) {
                const FixedPoint baseGoldAmount =
                    CalculateOriginYieldFromPotentialRoute(originCity, destinationCity, yield);
                const FixedPoint modifiedGoldAmount = baseGoldAmount * transportationEfficiencyRatio;
                (*paYields)[uiYield] += modifiedGoldAmount;
            }
        }
    }
}

// Linux XP2 RVA 0x2c0ab70
Route & Manager::CreateTempRoute(Player::CityID originCity, Player::CityID destinationCity, ResourceTypes resourceType) {
    Route route;
    route.Initialize(-1, Context::Globals::GetGame()->GetCurrentGameTurn(), Player::UnitID(), originCity, destinationCity);
    m_tempRoutes.emplace_back(route);
    return m_tempRoutes.at(m_tempRoutes.size() - 1);
}

// Linux XP2 RVA 0x2c09600
FixedPoint Manager::CalculateOriginYieldFromModifiers(Player::CityID originCity,
                                                       Player::CityID destinationCity,
                                                       YieldTypes yield, ResourceTypes resourceType,
                                                       bool includeTempRoute) {
    if (yield != static_cast<YieldTypes>(-1)) {
        const uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
        auto * storage = static_cast<FixedPoint *>(__builtin_alloca(sizeof(FixedPoint) * uiYieldCount));
        FixedPointBufferVector aYields(storage, uiYieldCount);
        CalculateOriginYieldsFromModifiers(originCity, destinationCity, &aYields, resourceType,
                                           includeTempRoute, yield);
        const FixedPoint result = aYields[static_cast<int>(yield)];
        return result;
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2c096f0
void Manager::CalculateOriginYieldsFromModifiers(Player::CityID originCity,
                                                  Player::CityID destinationCity,
                                                  FixedPointBufferVector * paYields,
                                                  ResourceTypes resourceType,
                                                  bool includeTempRoute,
                                                  YieldTypes onlyYield) {
    const uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    paYields->assign(uiYieldCount, FixedPoint(0));
    const bool domestic = originCity.GetOwner() == destinationCity.GetOwner();
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    if (pOriginCity && pDestinationCity && pOriginCity->GetPlot() && pDestinationCity->GetPlot()) {
        Player::Instance & originOwner = Context::Globals::GetPlayer(originCity.GetOwner());
        Player::Instance & destinationOwner = Context::Globals::GetPlayer(destinationCity.GetOwner());
        const Player::Trade & originPlayerTrade = originOwner.GetTrade();
        const Player::Trade & destinationPlayerTrade = destinationOwner.GetTrade();
        const City::Trade & originCityTrade = pOriginCity->GetTrade();
        const City::Trade & destinationCityTrade = pDestinationCity->GetTrade();

        const auto initDestinationCityNumDistricts = [pDestinationCity]() {
            return pDestinationCity->GetDistricts().GetNumDistricts(true, true, false, true, false);
        };
        InitializeOnUse<int> varDestinationCityNumDistricts(initDestinationCityNumDistricts);
        const auto initDestinationCityNumLocalStrategicResources = [pDestinationCity]() {
            return pDestinationCity->GetResources().CountLocalResources(
                ResourceClassTypes::RESOURCECLASS_STRATEGIC);
        };
        InitializeOnUse<int> varDestinationCityNumLocalStrategicResources(
            initDestinationCityNumLocalStrategicResources);
        const auto initDestinationCityNumLocalLuxuryResources = [pDestinationCity]() {
            return pDestinationCity->GetResources().CountLocalResources(
                ResourceClassTypes::RESOURCECLASS_LUXURY);
        };
        InitializeOnUse<int> varDestinationCityNumLocalLuxuryResources(
            initDestinationCityNumLocalLuxuryResources);
        const auto initOriginCityNumDistricts = [pOriginCity]() {
            return pOriginCity->GetDistricts().GetNumDistricts(true, true, false, true, false);
        };
        InitializeOnUse<int> varOriginCityNumDistricts(initOriginCityNumDistricts);
        const auto initOriginCityNumLocalBonusResources = [pOriginCity]() {
            return pOriginCity->GetResources().CountLocalResources(
                ResourceClassTypes::RESOURCECLASS_BONUS);
        };
        InitializeOnUse<int> varOriginCityNumLocalBonusResources(initOriginCityNumLocalBonusResources);
        const auto initOriginCityNumLocalLuxuryResources = [pOriginCity]() {
            return pOriginCity->GetResources().CountLocalResources(
                ResourceClassTypes::RESOURCECLASS_LUXURY);
        };
        InitializeOnUse<int> varOriginCityNumLocalLuxuryResources(initOriginCityNumLocalLuxuryResources);
        const auto initOriginCityNumLocalStrategicResources = [pOriginCity]() {
            return pOriginCity->GetResources().CountLocalResources(
                ResourceClassTypes::RESOURCECLASS_STRATEGIC);
        };
        InitializeOnUse<int> varOriginCityNumLocalStrategicResources(
            initOriginCityNumLocalStrategicResources);

        const bool bCityOwnersAllied = destinationOwner.GetDiplomacy().HasAllied(originCity.GetOwner());
        const bool bCityOwnersSuzerain =
            destinationOwner.GetInfluence().GetSuzerain() == originCity.GetOwner() ||
            originOwner.GetInfluence().GetSuzerain() == destinationCity.GetOwner();
        const bool bIntercontinental = pOriginCity->GetPlot()->GetContinentType() !=
                                       pDestinationCity->GetPlot()->GetContinentType();

        Route * rRoute = nullptr;
        if (includeTempRoute) {
            rRoute = EditRoute(originCity, destinationCity);
            if (!rRoute) rRoute = EditTempRoute(originCity, destinationCity);
            if (!rRoute) {
                rRoute = &CreateTempRoute(originCity, destinationCity, resourceType);
                Context::Globals::GetGame()->GetSignals().OnPotentialTradeRouteStarted.Dispatch(
                    originCity, destinationCity);
            }
        }

        for (uint uiYield = 0; uiYield < uiYieldCount; ++uiYield) {
            const YieldTypes yield = static_cast<YieldTypes>(uiYield);
            if (onlyYield != static_cast<YieldTypes>(-1) && yield != onlyYield) continue;
            FixedPoint value = originPlayerTrade.GetFlatYieldBonus(yield);
            if (domestic) {
                value += originPlayerTrade.GetFlatYieldBonusForDomestic(yield, false);
                value += originPlayerTrade.GetPerSpecialtyDistrictYieldBonusForDomestic(yield) *
                         FixedPoint(varDestinationCityNumDistricts.Get());
                if (bIntercontinental)
                    value += originPlayerTrade.GetFlatYieldBonusForDomestic(yield, true);
                value += originCityTrade.GetFlatYieldBonusForDomestic(yield);
                value += destinationCityTrade.GetFlatYieldBonusToOthersForDomestic(yield);
                const FixedPoint localBonusYield =
                    originCityTrade.GetYieldPerLocalBonusResourceForDomestic(yield);
                if (localBonusYield > FixedPoint(0))
                    value += localBonusYield * FixedPoint(varOriginCityNumLocalBonusResources.Get());
                const FixedPoint destinationStrategicYield =
                    originCityTrade.GetYieldPerDestinationStrategicResourceForDomestic(yield);
                if (destinationStrategicYield > FixedPoint(0))
                    value += destinationStrategicYield *
                             FixedPoint(varDestinationCityNumLocalStrategicResources.Get());
                if (originPlayerTrade.GetYieldPerFollower(yield) > FixedPoint(0) &&
                    originPlayerTrade.GetYieldPerFollowerReligion() != ReligionTypes::NO_RELIGION) {
                    value += originPlayerTrade.GetYieldPerFollower(yield) *
                        FixedPoint(pOriginCity->GetReligion().GetNumFollowers(
                            originPlayerTrade.GetYieldPerFollowerReligion()));
                }
                const uint iNumPlotsAroundCity = City::CityHexspace::GetNumPlots();
                for (uint iPlotIndex = 0; iPlotIndex < iNumPlotsAroundCity; ++iPlotIndex) {
                    const Map::Plot::Instance * pDestinationPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pDestinationCity, iPlotIndex);
                    if (pDestinationPlot &&
                        pDestinationPlot->GetOwner() == pDestinationCity->GetOwner() &&
                        pDestinationPlot->GetCityAttributes().GetOwningCity().GetID() ==
                            pDestinationCity->GetID()) {
                        if (pDestinationPlot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT) {
                            value += originPlayerTrade.GetOriginYieldPerImprovementAtDestination(
                                yield, pDestinationPlot->GetImprovementType());
                        }
                    }
                    const Map::Plot::Instance * pOriginPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pOriginCity, iPlotIndex);
                    if (pOriginPlot && pOriginPlot->GetOwner() == pOriginCity->GetOwner() &&
                        pOriginPlot->GetCityAttributes().GetOwningCity().GetID() == pOriginCity->GetID()) {
                        if (pOriginPlot->GetTerrainType() != TerrainTypes::NO_TERRAIN) {
                            value += originPlayerTrade.GetOriginYieldPerTerrainForDomestic(
                                yield, pOriginPlot->GetTerrainType());
                        }
                    }
                }
            } else {
                value += originPlayerTrade.GetFlatYieldBonusForInternational(yield, false);
                value += originPlayerTrade.GetPerSpecialtyDistrictYieldBonusForInternational(yield) *
                         FixedPoint(varDestinationCityNumDistricts.Get());
                value += originPlayerTrade.GetYieldBonusForProgressDifference(
                    yield, destinationCity.GetOwner());
                value += destinationPlayerTrade.GetFlatYieldBonusToOthers(yield);
                const FixedPoint flatYieldBonusToOthers =
                    destinationCityTrade.GetFlatYieldBonusToOthers(yield);
                if (destinationOwner.IsMinor() &&
                    destinationOwner.GetMinorCivBonus() != MinorCivBonusTypes::NO_MINOR_CIV_BONUS) {
                    const FixedPoint congressBonus(Player::Congress::Get(originOwner.GetID())
                        .GetSendTradeRouteByBonusTypeModifier(destinationOwner.GetMinorCivBonus()));
                    if (congressBonus > FixedPoint(0) && flatYieldBonusToOthers > FixedPoint(0)) {
                        const FixedPoint modifier = flatYieldBonusToOthers *
                            (FixedPoint(100) + congressBonus) / FixedPoint(100);
                        value += modifier;
                    }
                } else {
                    value += flatYieldBonusToOthers;
                }
                if (bIntercontinental)
                    value += originPlayerTrade.GetFlatYieldBonusForInternational(yield, true);
                if (originOwner.GetCulture().IsDominantOver(destinationOwner.GetID())) {
                    if (yield == YIELD_GOLD)
                        value += FixedPoint(Context::Globals::GetParameters()->
                            TRADE_ROUTE_GOLD_CULTURAL_DOMINANCE());
                    value += originPlayerTrade.GetFlatYieldBonusForCulturalDominance(yield);
                }
                value += originCityTrade.GetFlatYieldBonusForInternational(yield);
                const FixedPoint localBonusYield =
                    originCityTrade.GetYieldPerLocalBonusResourceForInternational(yield);
                if (localBonusYield > FixedPoint(0))
                    value += localBonusYield * FixedPoint(varOriginCityNumLocalBonusResources.Get());
                const FixedPoint destinationLuxuryYield =
                    originCityTrade.GetYieldPerDestinationLuxuryResourceForInternational(yield);
                if (destinationLuxuryYield > FixedPoint(0))
                    value += destinationLuxuryYield *
                             FixedPoint(varDestinationCityNumLocalLuxuryResources.Get());
                const FixedPoint destinationStrategicYield =
                    originCityTrade.GetYieldPerDestinationStrategicResourceForInternational(yield);
                if (destinationStrategicYield > FixedPoint(0))
                    value += destinationStrategicYield *
                             FixedPoint(varDestinationCityNumLocalStrategicResources.Get());
                const FixedPoint localLuxuryYield =
                    originCityTrade.GetYieldPerLocalLuxuryResourceForInternational(yield);
                if (localLuxuryYield > FixedPoint(0))
                    value += localLuxuryYield * FixedPoint(varOriginCityNumLocalLuxuryResources.Get());
                const FixedPoint localStrategicYield =
                    originCityTrade.GetYieldPerLocalStrategicResourceForInternational(yield);
                if (localStrategicYield > FixedPoint(0))
                    value += localStrategicYield * FixedPoint(varOriginCityNumLocalStrategicResources.Get());
                if (destinationOwner.GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) {
                    FixedPoint cityStateDistrictYield =
                        originPlayerTrade.GetCityStateDistrictTradeRouteBonus(yield);
                    cityStateDistrictYield *= FixedPoint(varOriginCityNumDistricts.Get());
                    value += cityStateDistrictYield;
                    const FixedPoint cityStateFlatYield = originPlayerTrade.GetFlatYieldBonusForCityState(yield);
                    value += cityStateFlatYield;
                }
                if (originPlayerTrade.GetYieldPerFollower(yield) > FixedPoint(0) &&
                    originPlayerTrade.GetYieldPerFollowerReligion() != ReligionTypes::NO_RELIGION) {
                    value += originPlayerTrade.GetYieldPerFollower(yield) *
                        FixedPoint(pOriginCity->GetReligion().GetNumFollowers(
                            originPlayerTrade.GetYieldPerFollowerReligion()));
                }
                if (bCityOwnersAllied) value += originPlayerTrade.GetOriginYieldForAllyRoute(yield);
                if (bCityOwnersSuzerain) value += originPlayerTrade.GetOriginYieldForSuzerainRoute(yield);

                const uint iNumPlotsAroundCity = City::CityHexspace::GetNumPlots();
                for (uint iPlotIndex = 0; iPlotIndex < iNumPlotsAroundCity; ++iPlotIndex) {
                    const Map::Plot::Instance * pDestinationPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pDestinationCity, iPlotIndex);
                    if (pDestinationPlot &&
                        pDestinationPlot->GetOwner() == pDestinationCity->GetOwner() &&
                        pDestinationPlot->GetCityAttributes().GetOwningCity().GetID() ==
                            pDestinationCity->GetID()) {
                        if (pDestinationPlot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT) {
                            value += originPlayerTrade.GetOriginYieldPerImprovementAtDestination(
                                yield, pDestinationPlot->GetImprovementType());
                        }
                    }
                    const Map::Plot::Instance * pOriginPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pOriginCity, iPlotIndex);
                    if (pOriginPlot && pOriginPlot->GetOwner() == pOriginCity->GetOwner() &&
                        pOriginPlot->GetCityAttributes().GetOwningCity().GetID() == pOriginCity->GetID()) {
                        if (pOriginPlot->GetTerrainType() != TerrainTypes::NO_TERRAIN) {
                            value += originPlayerTrade.GetOriginYieldPerTerrainForInternational(
                                yield, pOriginPlot->GetTerrainType());
                        }
                    }
                }

                const uint iNumOriginPlotsAroundCity = City::CityHexspace::GetNumPlots();
                for (uint iPlotIndex = 0; iPlotIndex < iNumOriginPlotsAroundCity; ++iPlotIndex) {
                    const Map::Plot::Instance * pOriginPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pOriginCity, iPlotIndex);
                    if (pOriginPlot &&
                        pOriginPlot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT) {
                        value += originPlayerTrade.GetInternationalYieldPerImprovementAtOrigin(
                            yield, pOriginPlot->GetImprovementType());
                    }
                }
            }
            if (rRoute) value += rRoute->GetOriginYieldBonus(yield);
            (*paYields)[uiYield] = value;
        }
    } else {
        const Player::Instance * pOriginOwner =
            Player::Manager::GetInstance().GetValidPlayer(originCity.GetOwner());
        if (pOriginOwner) {
            const Player::Trade & originPlayerTrade = pOriginOwner->GetTrade();
            for (uint uiYield = 0; uiYield < uiYieldCount; ++uiYield) {
                if (onlyYield == static_cast<YieldTypes>(-1) ||
                    uiYield == static_cast<uint>(onlyYield))
                    (*paYields)[uiYield] = originPlayerTrade.GetFlatYieldBonus(
                        static_cast<YieldTypes>(uiYield));
            }
        } else {
            paYields->assign(uiYieldCount, FixedPoint(0));
        }
    }
}

// Linux XP2 RVA 0x2c0ac80
FixedPoint Manager::CalculateDestinationYieldFromModifiers(Player::CityID originCity,
                                                            Player::CityID destinationCity,
                                                            YieldTypes yield, ResourceTypes resourceType,
                                                            bool includeTempRoute) {
    if (yield != static_cast<YieldTypes>(-1)) {
        const uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
        auto * storage = static_cast<FixedPoint *>(__builtin_alloca(sizeof(FixedPoint) * uiYieldCount));
        FixedPointBufferVector aYields(storage, uiYieldCount);
        CalculateDestinationYieldsFromModifiers(originCity, destinationCity, &aYields, resourceType,
                                                includeTempRoute, yield);
        return aYields[static_cast<int>(yield)];
    }
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2c0ad70
void Manager::CalculateDestinationYieldsFromModifiers(Player::CityID originCity,
                                                       Player::CityID destinationCity,
                                                       FixedPointBufferVector * paYields,
                                                       ResourceTypes resourceType,
                                                       bool includeTempRoute,
                                                       YieldTypes onlyYield) {
    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    paYields->assign(uiYieldCount, FixedPoint(0));

    bool domestic = originCity.GetOwner() == destinationCity.GetOwner();
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    if (pOriginCity && pDestinationCity) {
        Player::Instance & originOwner = Context::Globals::GetPlayer(originCity.GetOwner());
        Player::Instance & destinationOwner = Context::Globals::GetPlayer(destinationCity.GetOwner());
        const Player::Trade & originPlayerTrade = originOwner.GetTrade();
        const Player::Trade & destinationPlayerTrade = destinationOwner.GetTrade();
        const City::Trade & originCityTrade = pOriginCity->GetTrade();
        bool bCityOwnersAllied = destinationOwner.GetDiplomacy().HasAllied(originCity.GetOwner());
        const bool bCityOwnersSuzerain =
            destinationOwner.GetInfluence().GetSuzerain() == originCity.GetOwner() ||
            originOwner.GetInfluence().GetSuzerain() == destinationCity.GetOwner();

        Route * pRoute = nullptr;
        if (includeTempRoute) {
            pRoute = EditRoute(originCity, destinationCity);
            if (!pRoute) pRoute = EditTempRoute(originCity, destinationCity);
            if (!pRoute) {
                pRoute = &CreateTempRoute(originCity, destinationCity, resourceType);
                Context::Globals::GetGame()->GetSignals().OnPotentialTradeRouteStarted.Dispatch(
                    originCity, destinationCity);
            }
        }

        for (uint uiYield = 0; uiYield < uiYieldCount; ++uiYield) {
            if (onlyYield != static_cast<YieldTypes>(-1) && uiYield != static_cast<uint>(onlyYield)) continue;
            YieldTypes yield = static_cast<YieldTypes>(uiYield);
            FixedPoint value(0);
            if (domestic) {
                uint iNumPlotsAroundCity = City::CityHexspace::GetNumPlots();
                for (uint iPlotIndex = 0; iPlotIndex < iNumPlotsAroundCity; ++iPlotIndex) {
                    const Map::Plot::Instance * pDestinationPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pDestinationCity, iPlotIndex);
                    if (pDestinationPlot && pDestinationPlot->GetOwner() == pDestinationCity->GetOwner() &&
                        pDestinationPlot->GetCityAttributes().GetOwningCity().GetID() == pDestinationCity->GetID() &&
                        pDestinationPlot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT) {
                        value += destinationPlayerTrade.GetDestinationYieldPerImprovementAtDestination(
                            yield, pDestinationPlot->GetImprovementType());
                    }

                    const Map::Plot::Instance * pOriginPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pOriginCity, iPlotIndex);
                    if (pOriginPlot && pOriginPlot->GetOwner() == pOriginCity->GetOwner() &&
                        pOriginPlot->GetCityAttributes().GetOwningCity().GetID() == pOriginCity->GetID() &&
                        pOriginPlot->GetTerrainType() != TerrainTypes::NO_TERRAIN) {
                        value += destinationPlayerTrade.GetDestinationYieldPerTerrainForDomestic(
                            yield, pOriginPlot->GetTerrainType());
                    }
                }
            } else {
                value += pDestinationCity->GetTrade().GetFlatYieldBonusFromOthers(yield);
                if (bCityOwnersAllied) {
                    const Player::Trade & originPlayerTrade =
                        Context::Globals::GetPlayer(originCity.GetOwner()).GetTrade();
                    value += originPlayerTrade.GetDestinationYieldForAllyRoute(yield);
                }
                if (bCityOwnersSuzerain) {
                    const Player::Trade & originPlayerTrade =
                        Context::Globals::GetPlayer(originCity.GetOwner()).GetTrade();
                    value += originPlayerTrade.GetDestinationYieldForSuzerainRoute(yield);
                }

                uint iNumPlotsAroundCity = City::CityHexspace::GetNumPlots();
                for (uint iPlotIndex = 0; iPlotIndex < iNumPlotsAroundCity; ++iPlotIndex) {
                    const Map::Plot::Instance * pDestinationPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pDestinationCity, iPlotIndex);
                    if (pDestinationPlot && pDestinationPlot->GetOwner() == pDestinationCity->GetOwner() &&
                        pDestinationPlot->GetCityAttributes().GetOwningCity().GetID() == pDestinationCity->GetID() &&
                        pDestinationPlot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT) {
                        value += destinationPlayerTrade.GetDestinationYieldPerImprovementAtDestination(
                            yield, pDestinationPlot->GetImprovementType());
                    }

                    const Map::Plot::Instance * pOriginPlot =
                        City::CityHexspace::GetPlotFromCityIndex(pOriginCity, iPlotIndex);
                    if (pOriginPlot && pOriginPlot->GetOwner() == pOriginCity->GetOwner() &&
                        pOriginPlot->GetCityAttributes().GetOwningCity().GetID() == pOriginCity->GetID() &&
                        pOriginPlot->GetTerrainType() != TerrainTypes::NO_TERRAIN) {
                        value += destinationPlayerTrade.GetDestinationYieldPerTerrainForInternational(
                            yield, pOriginPlot->GetTerrainType());
                    }
                }
            }
            if (pRoute) value += pRoute->GetOriginYieldBonus(yield);
            (*paYields)[uiYield] = value;
        }
    } else {
        paYields->assign(uiYieldCount, FixedPoint(0));
    }
}

// Linux XP2 RVA 0x2c0b460
FixedPoint Manager::CalculateOriginReligiousPressureFromPotentialRoute(Player::CityID originCity,
                                                                        Player::CityID destinationCity,
                                                                        ReligionTypes religion) const {
    FixedPoint value(0);
    const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
    if (!pDestinationCity || pDestinationCity->GetReligion().GetMajorityReligion() != religion) return value;
    value += FixedPoint(Context::Globals::GetParameters()->RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_ORIGIN());
    if (originCity.GetPlayer() == PlayerTypes::NO_PLAYER) return value;
    const Player::Instance & kRouteOwnerPlayer =
        Context::Globals::GetGame()->GetPlayer(originCity.GetPlayer());
    const int modifier = kRouteOwnerPlayer.GetReligion().GetSpreadTradeRoutePressureOriginModifier();
    value += value * FixedPoint(modifier) / FixedPoint(100);
    return value;
}

// Linux XP2 RVA 0x2c0b570
FixedPoint Manager::CalculateDestinationReligiousPressureFromPotentialRoute(Player::CityID originCity,
                                                                             Player::CityID destinationCity,
                                                                             ReligionTypes religion) const {
    FixedPoint value(0);
    const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
    if (!pOriginCity || pOriginCity->GetReligion().GetMajorityReligion() != religion) return value;
    value += FixedPoint(Context::Globals::GetParameters()->RELIGION_SPREAD_TRADE_ROUTE_PRESSURE_FOR_DESTINATION());
    if (originCity.GetPlayer() == PlayerTypes::NO_PLAYER) return value;
    const Player::Instance & kRouteOwnerPlayer =
        Context::Globals::GetGame()->GetPlayer(originCity.GetPlayer());
    const int modifier = kRouteOwnerPlayer.GetReligion().GetSpreadTradeRoutePressureDestinationModifier();
    value += value * FixedPoint(modifier) / FixedPoint(100);
    return value;
}

// Linux XP2 RVA 0x2c051d0
const Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c051f0
Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c05210
void Manager::RegisterComponent(const char * pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2c055e0
void Manager::InitializeLogging() const {
    ::String::Basic header("Turn, Event, Origin City, Destination City, Attached Resource, Origin Yields");
    Context::Globals::GetLogging()->SetLogFileName(
        0x8fb4f0c7u, L"Game_TradeManager.csv", 0, header.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x8fb4f0c7u, true);
}

// Linux XP2 RVA 0x2c05590
void Manager::Initialize(Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    m_iTotalRoutesCreated = 0;
    m_kGraph.Initialize();
    InitializeLogging();
    SubscribeToSignals();
}

// Linux XP2 RVA 0x2c058a0
void Manager::Uninitialize() {
    m_iTotalRoutesCreated = 0;
    m_kGraph.Uninitialize();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x2c05930
void Manager::Reset() {
    auto* parent = m_pkParent;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x2c05960
void Manager::DoTurn() {
    if (ClearTempRoutes()) Context::Globals::GetGame()->GetSignals().OnPotentialTradeRoutesCleared.Dispatch();
}

// Linux XP2 RVA 0x2c05990
uint Manager::ClearTempRoutes() {
    const uint count = static_cast<uint>(m_tempRoutes.size());
    m_tempRoutes.clear();
    return count;
}

// Linux XP2 RVA 0x2c0c890
void Manager::IterateTempRoutes(const std::function<void (const Route &)> & fnCallback) const {
    for (auto route = m_tempRoutes.begin(); route != m_tempRoutes.end(); ++route) fnCallback(*route);
}

// Linux XP2 RVA 0x2c06540
void Manager::DestroyTempRoute(Route & toDestroy) {
    uint index = 0;
    for (auto route = m_tempRoutes.begin(); route != m_tempRoutes.end(); ++route) {
        if (route->GetID() == toDestroy.GetID()) {
            m_tempRoutes[index] = m_tempRoutes.back();
            m_tempRoutes.pop_back();
            break;
        }
        ++index;
    }
}

// Linux XP2 RVA 0x2c064a0
Route * Manager::EditTempRoute(Player::CityID fromCity, Player::CityID toCity) {
    for (auto route = m_tempRoutes.begin(); route != m_tempRoutes.end(); ++route) {
        if (route->GetOriginCity() == fromCity && route->GetDestinationCity() == toCity) return &*route;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c0c8d0
const Route * Manager::GetTempRoute(Player::CityID fromCity, Player::CityID toCity) const {
    for (auto route = m_tempRoutes.begin(); route != m_tempRoutes.end(); ++route) {
        if (route->GetOriginCity() == fromCity && route->GetDestinationCity() == toCity) return &*route;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c0b670
FixedPoint Manager::CalculateYieldFromOutgoingRoutes(Player::CityID city, YieldTypes yield) const {
    return m_kGraph.CountOutgoingRoutesYield(city, yield);
}

// Linux XP2 RVA 0x2c0b6c0
FixedPoint Manager::CalculateYieldFromIncomingRoutes(Player::CityID city, YieldTypes yield) const {
    return m_kGraph.CountIncomingRoutesYield(city, yield);
}

// Linux XP2 RVA 0x2c06c10
bool Manager::HasOutgoingRoute(Player::CityID originCity, Player::CityID destinationCity) const {
    return m_kGraph.HasRouteToCity(originCity, destinationCity);
}

// Linux XP2 RVA 0x2c0b900
bool Manager::HasOutgoingRoute(Player::CityID originCity, Player::CityID destinationCity, Player::UnitID traderUnit) const {
    return m_kGraph.HasRouteToCity(originCity, destinationCity, traderUnit);
}

// Linux XP2 RVA 0x2c0b970
int Manager::CountOutgoingRoutes(Player::CityID originCity) const {
    return m_kGraph.CountOutgoingRoutes(originCity);
}

// Linux XP2 RVA 0x2c0ba90
int Manager::CountIncomingRoutes(Player::CityID destinationCity) const {
    return m_kGraph.CountIncomingRoutes(destinationCity);
}

// Linux XP2 RVA 0x2c0bc60
uint64 Manager::GetPlotRouteConnectivity(PlotCoord kPlot) const {
    return m_kGraph.GetPlotRouteConnectivity(kPlot);
}

// Linux XP2 RVA 0x2c08eb0
const PlotIndexArray * Manager::GetExistingPath(Player::CityID originCity, Player::CityID destinationCity) const {
    return m_kGraph.GetPathToCity(originCity, destinationCity);
}

// Linux XP2 RVA 0x2c0bc30
bool Manager::HasActiveRoute(PlotCoord plotLocation) const {
    return HasActiveRoute(Context::Globals::GetMap()->GetPlotIndex(plotLocation));
}

// Linux XP2 RVA 0x2c061c0
bool Manager::HasExistingPath(Player::CityID originCity, Player::CityID destinationCity) const {
    return GetExistingPath(originCity, destinationCity) != nullptr;
}

// Linux XP2 RVA 0x2c08110
bool Manager::HasAnyPath(Player::CityID originCity, Player::CityID destinationCity) const {
    return HasExistingPath(originCity, destinationCity) || HasNewPath(originCity, destinationCity);
}

// Linux XP2 RVA 0x2c07e00
bool Manager::CanStartRoute(Player::CityID originCity, Player::CityID destinationCity, bool ignoreCapacity) {
    if (IsRouteAllowed(originCity, destinationCity, ignoreCapacity)) return HasAnyPath(originCity, destinationCity);
    return false;
}

// Linux XP2 RVA 0x2c0c150
bool Manager::HasNewPath(Player::CityID originCity, Player::CityID destinationCity) const {
    if (!Context::Globals::GetMap()) return false;
    const auto* destination = City::CManager::GetCity(destinationCity);
    const auto* origin = City::CManager::GetCity(originCity);
    if (origin) return destination &&
           Movement::TestPath(originCity.GetOwner(), origin->GetLocation(), destination->GetLocation(), 0, nullptr);
    return false;
}

// Linux XP2 RVA 0x2c0bc90
int Manager::BestPathConnectingValue(Player::CityID originCity, Player::CityID destinationCity) const {
    if (!Context::Globals::GetMap() || !HasExistingPath(originCity, destinationCity)) return 0;
    const auto* path = m_kGraph.GetPathToCity(originCity, destinationCity);
    return path ? CheckRoadAlongPath(*path) : 0;
}

// Linux XP2 RVA 0x2c08990
FixedPoint Manager::CalculateDestinationYieldFromPotentialRoute(Player::CityID originCity, Player::CityID destinationCity, YieldTypes yield) const {
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2c089e0
FixedPoint Manager::CalculateOriginYieldFromAttachingResource(Player::CityID originCity, Player::CityID destinationCity, YieldTypes yield, ResourceTypes resourceType) const {
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2c08a30
FixedPoint Manager::CalculateDestinationYieldFromAttachingResource(Player::CityID originCity, Player::CityID destinationCity, YieldTypes yield, ResourceTypes resourceType) const {
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2c095b0
FixedPoint Manager::CalculateDestinationYieldFromPath(Player::CityID originCity, Player::CityID destinationCity, YieldTypes yield) const {
    return FixedPoint(0);
}

// Linux XP2 RVA 0x2c089a0
void Manager::CalculateDestinationYieldsFromPotentialRoute(Player::CityID originCity, Player::CityID destinationCity, FixedPointBufferVector * paYields) const {
    paYields->assign(Definitions::GetYieldDefinitions().GetCount(), FixedPoint(0));
}

// Linux XP2 RVA 0x2c089f0
void Manager::CalculateOriginYieldsFromAttachingResource(Player::CityID originCity, Player::CityID destinationCity, FixedPointBufferVector * paYields, ResourceTypes resourceType) const {
    paYields->assign(Definitions::GetYieldDefinitions().GetCount(), FixedPoint(0));
}

// Linux XP2 RVA 0x2c08a40
void Manager::CalculateDestinationYieldsFromAttachingResource(Player::CityID originCity, Player::CityID destinationCity, FixedPointBufferVector * paYields, ResourceTypes resourceType) const {
    paYields->assign(Definitions::GetYieldDefinitions().GetCount(), FixedPoint(0));
}

// Linux XP2 RVA 0x2c095c0
void Manager::CalculateDestinationYieldsFromPath(Player::CityID originCity, Player::CityID destinationCity, FixedPointBufferVector * paYields) const {
    paYields->assign(Definitions::GetYieldDefinitions().GetCount(), FixedPoint(0));
}

// Linux XP2 RVA 0x2c084a0
bool Manager::IsWaterRouteAllowed(PlayerTypes originPlayer) const {
    return Context::Globals::GetPlayer(originPlayer).GetUnits().CanEmbark(GetTraderUnitType());
}

// Linux XP2 RVA 0x2c08510
bool Manager::IsLandRouteAllowed(PlayerTypes originPlayer, int iX, int iY) const {
    const auto* plot = Context::Globals::GetMap()->GetPlot(iX, iY);
    if (!plot || originPlayer == PlayerTypes::NO_PLAYER) return false;
    const auto& player = Context::Globals::GetPlayer(originPlayer);
    if (plot->GetOwner() == originPlayer) return !player.GetTrade().IsForbidLandRouteDomestic();
    return !player.GetTrade().IsForbidLandRouteInternational();
}

// Linux XP2 RVA 0x2c0bf20
FAutoArchive * Manager::CreateEdge(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData) {
    Context::Globals::GetGame();
    return Edit().m_kGraph.CreateEdge(archiveHeader, archiveData);
}

// Linux XP2 RVA 0x2c0bf50
bool Manager::DestroyEdge(FAutoArchiveHeader & destroyArchive) {
    Context::Globals::GetGame();
    return Edit().m_kGraph.DestroyEdge(destroyArchive);
}

// Linux XP2 RVA 0x2c0bf70
void Manager::EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase) {
    Context::Globals::GetGame();
    Edit().m_kGraph.EdgeVertexesChanged(desyncedVariableBase);
}

// Linux XP2 RVA 0x2c070d0
void Manager::CancelRoute(Player::CityID originCity, Player::CityID destinationCity) {
    if (!HasOutgoingRoute(originCity, destinationCity)) return;
    CityRouteInfo removed;
    m_kGraph.RemoveRouteByCityPair(originCity, destinationCity, removed);
    CleanupRemovedRoute(removed, true, RouteEndedReason::CANCELED);
}

// Linux XP2 RVA 0x2c07cb0
void Manager::DisableDomesticRoutesForPlayer(PlayerTypes disablePlayer) {
    if (!Context::Globals::GetPlayerManager().IsValid(disablePlayer)) return;
    CityRouteInfoArray removed;
    m_kGraph.RemoveRoutesByPlayerPair(disablePlayer, disablePlayer, removed);
    CleanupRemovedRoutes(removed, true, RouteEndedReason::DISABLED_BY_EFFECT);
}

// Linux XP2 RVA 0x2c0c690
void Manager::OnWarDeclared(Player::Instance * declaringPlayer, Player::Instance * receivingPlayer, WarTypes warType, bool) {
    if (!declaringPlayer || !receivingPlayer) return;
    CityRouteInfoArray removed;
    m_kGraph.RemoveRoutesByPlayerPair(declaringPlayer->GetID(), receivingPlayer->GetID(), removed);
    m_kGraph.RemoveRoutesByPlayerPair(receivingPlayer->GetID(), declaringPlayer->GetID(), removed);
    CleanupRemovedRoutes(removed, true, RouteEndedReason::WAR_DECLARED);
}

// Linux XP2 RVA 0x2c0c600
void Manager::OnPlayerDestroyed(Player::Instance * player) {
    if (!player || !Context::Globals::GetGame() || Context::Globals::GetGame()->IsUninitializing()) return;
    CityRouteInfoArray removed;
    m_kGraph.RemoveRoutesByPlayer(player->GetID(), removed);
    CleanupRemovedRoutes(removed, true, RouteEndedReason::PLAYER_DESTROYED);
}

// Linux XP2 RVA 0x2c0c1d0
void Manager::OnUnitDestroyed(Unit::Instance * unit) {
    if (!unit || !Context::Globals::GetGame() || Context::Globals::GetGame()->IsUninitializing()) return;
    const auto& player = Context::Globals::GetPlayer(unit->GetOwner());
    if (player.IsScratch() || player.IsObserver()) return;
    if (!unit->GetDefinition() || !unit->GetDefinition()->IsMakeTradeRoute()) return;
    CityRouteInfo removed;
    m_kGraph.RemoveRouteByUnit(unit->GetComponentID(), removed);
    CleanupRemovedRoute(removed, false, RouteEndedReason::UNIT_DESTROYED);
}

// Linux XP2 RVA 0x2c0c2d0
void Manager::OnCityDestroyed(City::Instance * city) {
    if (city && Context::Globals::GetGame() && !Context::Globals::GetGame()->IsUninitializing()) {
        CityRouteInfoArray removedRoutes;
        m_kGraph.RemoveRoutesByCity(city->GetComponentID(), removedRoutes);
        CleanupRemovedRoutes(removedRoutes, true, RouteEndedReason::CITY_DESTROYED);

        Player::Instance & kCityOwner = Context::Globals::EditPlayer(city->GetOwner());
        const Map::Instance & kMap = Map::GetInstance();
        PlotCoord newTraderLocation;
        newTraderLocation.SetInvalid();
        int closestDistance = 0x7fffffff;
        for (const City::Instance & kCity : kCityOwner.GetCities()) {
            if (kCity.GetComponentID() != city->GetComponentID() && !kCity.IsDelayedDeath()) {
                int distance = kMap.GetPlotDistance(city->GetLocation(), kCity.GetLocation());
                if (distance < closestDistance) {
                    closestDistance = distance;
                    newTraderLocation = kCity.GetLocation();
                }
            }
        }
        if (newTraderLocation.IsValid()) {
            for (Unit::Instance & kUnit : kCityOwner.EditUnits()) {
                if (kUnit.GetLocation() == city->GetLocation()) {
                    const Definition::Unit *const pkUnitInfo = kUnit.GetDefinition();
                    if (pkUnitInfo && pkUnitInfo->IsMakeTradeRoute() &&
                        !kUnit.GetTrade().IsOnActiveRoute()) {
                        Unit::Placement::Set(&kUnit, newTraderLocation, 0, 0);
                        Unit::Operations::Manager::Edit().Clear(&kUnit);
                        kUnit.FinishMoves();
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2c071a0
void Manager::PlunderTrader(Unit::Instance & plunderingUnit, Unit::Instance & traderUnit,
                            PlayerTypes plunderPlayer) {
    Player::Instance & kPlunderPlayer = Context::Globals::GetPlayer(plunderPlayer);
    FixedPoint plunderGold(0);
    Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_TRADE_ROUTE_PLUNDERED_MESSAGE");
    Localization::String szSummary =
        Localization::Lookup("LOC_NOTIFICATION_TRADE_ROUTE_PLUNDERED_SUMMARY_NO_ROUTE");
    szSummary << kPlunderPlayer.GetCivilizationDescription();

    if (traderUnit.GetTrade().IsOnActiveRoute()) {
        const PlotCoord traderLocation = traderUnit.GetLocation();
        const Player::CityID originCity = traderUnit.GetTrade().GetLastOriginTradeCity();
        const Player::CityID destinationCity = traderUnit.GetTrade().GetLastDestinationTradeCity();
        if (!HasOutgoingRoute(originCity, destinationCity)) return;
        CityRouteInfo removedRoute;
        m_kGraph.RemoveRouteByCityPair(originCity, destinationCity, removedRoute);
        for (const auto * yieldDefinition : Definitions::GetYieldDefinitions()) {
            const YieldTypes yield = static_cast<YieldTypes>(yieldDefinition->GetCollectionIndex());
            const FixedPoint baseValue = removedRoute.m_kRoute.GetOriginYieldAmount(yield) +
                                         removedRoute.m_kRoute.GetDestinationYieldAmount(yield);
            const FixedPoint multiplier(yield == YIELD_GOLD ? 1 :
                Context::Globals::GetParameters()->GOLD_EQUIVALENT_OTHER_YIELDS());
            plunderGold += baseValue * multiplier;
        }
        plunderGold *= FixedPoint(Rules::Economic::Get().AdjustForGameSpeed(
            Context::Globals::GetParameters()->TRADE_ROUTE_TURN_DURATION_BASE()) / 2);
        CleanupRemovedRoute(removedRoute, false, RouteEndedReason::PLUNDERED);

        const City::Instance * pOriginCity = City::CManager::GetCity(originCity);
        const City::Instance * pDestinationCity = City::CManager::GetCity(destinationCity);
        if (pOriginCity && pDestinationCity) {
            szSummary = Localization::Lookup(
                "LOC_NOTIFICATION_TRADE_ROUTE_PLUNDERED_SUMMARY_ACTIVE_ROUTE");
            szSummary << kPlunderPlayer.GetCivilizationDescription();
            szSummary << pOriginCity->GetName();
            szSummary << pDestinationCity->GetName();
        }
        Reporting::Notification::Send(traderUnit.GetOwner(), 0x6aaeb91fu,
                                      traderUnit.GetComponentID(),
                                      traderLocation, szMessage, szSummary);
        Context::Globals::GetGame()->GetSignals().TradeRoutePlundered.Dispatch(
            &plunderingUnit, &traderUnit, traderLocation);
    }

    plunderGold = plunderGold.AsInt() > 50 ? plunderGold.AsInt() : 50;
    FixedPoint plunderYieldModifier(plunderingUnit.GetCombatModifiers().GetPlunderYieldModifier());
    if (plunderYieldModifier > FixedPoint(0)) {
        FixedPoint extraPlunderGold = plunderGold * plunderYieldModifier / FixedPoint(100);
        plunderGold += extraPlunderGold;
    }
    kPlunderPlayer.GrantYield(YIELD_GOLD, FixedPoint(plunderGold.AsInt()));
    if (Context::Globals::ObserverCanSeePlayer(traderUnit.GetOwner()) ||
        Context::Globals::ObserverCanSeePlayer(plunderPlayer)) {
        Localization::String szGold = Localization::Lookup("LOC_KILL_GOLD");
        szGold << plunderGold.AsInt();
        Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u, static_cast<uint>(YIELD_GOLD)),
                               traderUnit.GetComponentID(), traderUnit.GetLocation(), szGold);
    }
}

// Linux XP2 RVA 0x2c07800
void Manager::RelocateTrader(Unit::Instance * pTraderUnit, PlotCoord preferredLocation) {
    if (!pTraderUnit || pTraderUnit->GetTrade().IsOnActiveRoute()) return;
    Player::Instance & kOwner = Context::Globals::EditPlayer(pTraderUnit->GetOwner());
    const Map::Instance & kMap = Map::GetInstance();
    const PlotCoord originalTraderLocation = pTraderUnit->GetLocation();
    PlotCoord newTraderLocation;
    newTraderLocation.SetInvalid();
    int closestDistance = 0x7fffffff;
    for (const City::Instance & kCity : kOwner.GetCities()) {
        if (kCity.IsDelayedDeath()) continue;
        if (preferredLocation.IsValid() && preferredLocation != originalTraderLocation &&
            preferredLocation == kCity.GetLocation()) {
            newTraderLocation = kCity.GetLocation();
            break;
        }
        const int distance = kMap.GetPlotDistance(originalTraderLocation, kCity.GetLocation());
        if (distance < closestDistance) {
            closestDistance = distance;
            newTraderLocation = kCity.GetLocation();
        }
    }
    if (newTraderLocation.IsValid() && originalTraderLocation != newTraderLocation) {
        Unit::Placement::Set(pTraderUnit, newTraderLocation, 0, 0);
        Unit::Operations::Manager::Edit().Clear(pTraderUnit);
        pTraderUnit->FinishMoves();
    }
}

// Linux XP2 RVA 0x2c0be40
int Manager::GetEarliestEndTurnForRoute(int startTurn) const {
    int end = startTurn + Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->TRADE_ROUTE_TURN_DURATION_BASE());
    const auto current = Game::Eras::Get().GetCurrentEra();
    const auto* era = Definitions::GetEraDefinitions().Find(static_cast<unsigned>(current));
    if (era) {
        const auto* expansion = Definitions::GetEra_XP2Definitions().Find(era->GetEraTypeHash());
        if (expansion && expansion->GetTradeRouteMinimumEndTurnChange().IsValid())
            end += Rules::Economic::Get().AdjustForGameSpeed(expansion->GetTradeRouteMinimumEndTurnChange().Get());
    }
    if (end <= startTurn) return startTurn + 1;
    return end;
}

// Linux XP2 RVA 0x2c0bd40
int Manager::CheckRoadAlongPath(const PlotIndexArray & pathPlots) const {
    if (pathPlots.empty()) return 0;
    const auto* map = Context::Globals::GetMap();
    if (!map) return 0;
    int minimum = 0;
    bool found = false;
    const auto& routes = Definitions::GetRouteDefinitions();
    for (int index : pathPlots) {
        const auto* plot = map->GetPlot(index);
        if (!plot) return 0;
        const auto route = plot->GetRouteType();
        if (route == RouteTypes::NO_ROUTE) return 0;
        const auto id = static_cast<unsigned>(route);
        if (!routes.At(id)) continue;
        const int value = routes.At(id)->GetPlacementValue();
        if (!found) {
            minimum = value;
            found = true;
        } else if (value >= minimum) continue;
        minimum = value;

    }
    return minimum;
}

// Linux XP2 RVA 0x2c0b710
bool Manager::HasAnyRoute(PlayerTypes firstPlayer, PlayerTypes secondPlayer) const {
    if (CountOutgoingRoutesTo(firstPlayer, secondPlayer) > 0) return true;
    return CountOutgoingRoutesTo(secondPlayer, firstPlayer) > 0;
}

// Linux XP2 RVA 0x2c0b740
int Manager::CountOutgoingRoutesTo(PlayerTypes originPlayer, PlayerTypes destinationPlayer) const {
    const auto& origin = Context::Globals::GetGame()->GetPlayer(originPlayer);
    const auto& destination = Context::Globals::GetGame()->GetPlayer(destinationPlayer);
    int count = 0;
    for (auto from = origin.GetCities().Begin(); origin.GetCities().End() != from; ++from)
        for (auto to = destination.GetCities().Begin(); to != destination.GetCities().End(); ++to)
            if (HasOutgoingRoute(from->GetComponentID(), to->GetComponentID())) ++count;
    return count;
}

// Linux XP2 RVA 0x2c0b9a0
int Manager::CountOutgoingRoutesTo(Player::CityID originCity, PlayerTypes destinationPlayer) const {
    const auto& destination = Context::Globals::GetGame()->GetPlayer(destinationPlayer);
    int count = 0;
    for (auto to = destination.GetCities().Begin(); to != destination.GetCities().End(); ++to)
        if (HasOutgoingRoute(originCity, to->GetComponentID())) ++count;
    return count;
}

// Linux XP2 RVA 0x2c08190
int Manager::CountOutgoingRoutes(PlayerTypes originPlayer) const {
    int count = 0;
    const auto& player = Context::Globals::GetGame()->GetPlayer(originPlayer);
    for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city)
        if (city.data()->m_pObject) count += CountOutgoingRoutes(city->GetComponentID());
    return count;
}

// Linux XP2 RVA 0x2c0bb80
int Manager::CountOutgoingMajorTradingPartners(PlayerTypes originPlayer) const {
    if (originPlayer == PlayerTypes::NO_PLAYER) return 0;
    int count = 0;
    for (auto other : Player::Manager::GetInstance().GetAliveMajorIDs())
        if (other != originPlayer && CountOutgoingRoutesTo(originPlayer, other) > 0) ++count;
    return count;
}

// Linux XP2 RVA 0x2c0bac0
int Manager::CountOutgoingMajorTradingPartners(Player::CityID originCity) const {
    if (!originCity.IsValid()) return 0;
    int count = 0;
    for (auto other : Player::Manager::GetInstance().GetAliveMajorIDs())
        if (other != originCity.GetOwner() && CountOutgoingRoutesTo(originCity, other) > 0) ++count;
    return count;
}

// Linux XP2 RVA 0x2c06120
bool Manager::CanStartRouteWithResource(Player::CityID originCity, Player::CityID destinationCity, ResourceTypes resourceType) {
    if (!CanStartRoute(originCity, destinationCity, false)) return false;
    const auto* city = City::CManager::GetCity(originCity);
    Context::Globals::GetGame()->GetPlayer(originCity.GetOwner());
    if (!city) return false;
    return resourceType == ResourceTypes::NO_RESOURCE;
}

// Linux XP2 RVA 0x2c07d30
void Manager::UpdatePathsForIdleTrader(const Unit::Instance & traderUnit) {
    if (traderUnit.IsDelayedDeath() || !traderUnit.GetDefinition() ||
        !traderUnit.GetDefinition()->IsMakeTradeRoute() || traderUnit.GetTrade().IsOnActiveRoute()) return;
    const PlotCoord location = traderUnit.GetLocation();
    const auto* city = City::CManager::GetCityAt(location);
    if (city && city->GetOwner() == traderUnit.GetOwner()) m_kGraph.UpdatePathsFromCity(city->GetComponentID());
}

// Linux XP2 RVA 0x2c079e0
void Manager::DisableInternationalMajorsRoutesForPlayer(PlayerTypes disablePlayer) {
    if (!Context::Globals::GetPlayerManager().IsValid(disablePlayer)) return;
    CityRouteInfoArray removed;
    for (const auto* other : Context::Globals::GetPlayerManager().GetWasEverAlive()) {
        if (!other || disablePlayer == other->GetID() || !other->IsMajor()) continue;
        m_kGraph.RemoveRoutesByPlayerPair(disablePlayer, other->GetID(), removed);
        m_kGraph.RemoveRoutesByPlayerPair(other->GetID(), disablePlayer, removed);
    }
    CleanupRemovedRoutes(removed, true, RouteEndedReason::DISABLED_BY_EFFECT);
}

// Linux XP2 RVA 0x2c07b80
void Manager::DisableInternationalMinorsRoutesForPlayer(PlayerTypes disablePlayer) {
    if (!Context::Globals::GetPlayerManager().IsValid(disablePlayer)) return;
    CityRouteInfoArray removed;
    for (const auto* other : Context::Globals::GetPlayerManager().GetWasEverAlive()) {
        if (!other || disablePlayer == other->GetID() || other->IsMajor()) continue;
        m_kGraph.RemoveRoutesByPlayerPair(disablePlayer, other->GetID(), removed);
        m_kGraph.RemoveRoutesByPlayerPair(other->GetID(), disablePlayer, removed);
    }
    CleanupRemovedRoutes(removed, true, RouteEndedReason::DISABLED_BY_EFFECT);
}

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x3c06800
uint Manager::ms_uiComponentID;

} // namespace GameCore::Trade

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Trade {
Manager::~Manager() = default;
}

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c05140
int PathTransportationFeatures::CalculateTransportationEfficiencyScore() const {
    if (!Context::Globals::GetParameters()) return 0;
    int score = multipleDomainFeatures * Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_MULTIPLE_DOMAINS();
    score += portalUses * Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_PORTAL_USE();
    score += bestRouteTiles * Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_BEST_ROUTE_TILE();
    score += waterTiles * Context::Globals::GetParameters()->TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_WATER_TILE();
    return score;
}

// Linux XP2 RVA 0x2c058e0
void Manager::UnsubscribeFromSignals() {
    if (!Context::Globals::EditGame()) return;
    m_onUnitDestroyed.Unsubscribe();
    m_onCityDestroyed.Unsubscribe();
    m_onPlayerDestroyed.Unsubscribe();
    m_onWarDeclared.Unsubscribe();
}

// Linux XP2 RVA 0x2c07b10
void Manager::CleanupRemovedRoutes(const CityRouteInfoArray & removedRoutes, bool relocateTrader, RouteEndedReason reason) {
    for (const auto& route : removedRoutes) CleanupRemovedRoute(route, relocateTrader, reason);
}

// Linux XP2 RVA 0x2c084d0
UnitTypes Manager::GetTraderUnitType() const {
    const auto* trader = Definitions::GetUnitDefinitions().Find(Utilities::MakeHash("UNIT_TRADER"));
    return trader ? static_cast<UnitTypes>(trader->GetCollectionIndex()) : UnitTypes::NO_UNIT;
}

// Linux XP2 RVA 0x2c08580
int Manager::GetLandTileRange(PlayerTypes originPlayer) const {
    return Context::Globals::GetPlayer(originPlayer).GetTrade().GetLandRangeRefuel();
}

// Linux XP2 RVA 0x2c085a0
int Manager::GetWaterTileRange(PlayerTypes originPlayer) const {
    return Context::Globals::GetPlayer(originPlayer).GetTrade().GetWaterRangeRefuel();
}

// Linux XP2 RVA 0x2c0b8f0
bool Manager::HasRouteTo(PlayerTypes firstPlayer, PlayerTypes secondPlayer) const {
    return CountOutgoingRoutesTo(firstPlayer, secondPlayer) > 0;
}

} // namespace GameCore::Trade
