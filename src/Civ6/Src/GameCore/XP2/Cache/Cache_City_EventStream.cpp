#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury_EventStream.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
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
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.inl"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/GameCore/Interfaces/IEngineUtility1.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City::EventStream { class Entry; }

namespace GameCore::Cache::City::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>;

} // namespace GameCore::Cache::City::EventStream

#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Gold.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"

// Linux XP2 RVA 0x2715d30
void GameCore::Cache::City::EventStream::Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_City_EventStream.cpp"),
        44, 51, 0) GameCore::Cache::City::EventStream::Manager);
    Dispatcher::RegisterEntryType("CITY");
    RegisterEvents();
}

namespace GameCore::Cache::City::EventStream {

// Linux XP2 RVA 0x27169b0
const char * Manager::GetName() const {
    return "City";
}

// Linux XP2 RVA 0x2716df0
void Manager::OnCityRemovedFromMap(uint event, const GameCore::Events::EventData1 * data, const ::Data::TypedVariantMap *) {
    PublishDestroy(event, data->kCity1);
}

// Linux XP2 RVA 0x27175f0
static void PublishCityCacheCreate(GameCore::Player::ComponentID id) {
    const auto* city = GameCore::City::CManager::GetCity(id);
    const auto idInStream = Manager::Add(Command::CREATE, city, false);
    GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
        0xfa5b1159, GameCore::Events::CacheEventStreamID(0xe431107f, idInStream));
    GameCore::Cache::CityBuildQueue::EventStream::Manager::PublishUpdate(0x2842ce14, id);
    GameCore::Cache::CityCitizens::EventStream::Manager::PublishUpdate(0xe808a01e, id);
    GameCore::Cache::PlayerCulture::EventStream::Manager::PublishUpdate(
        0xe5999d60, static_cast<PlayerTypes>(id.GetPlayer()));
    GameCore::Cache::PlayerTreasury::EventStream::Manager::PublishUpdate(
        0x20f2116e, static_cast<PlayerTypes>(id.GetPlayer()));
}

// Linux XP2 RVA 0x2717690
static void PublishCityCacheUpdate(uint event, GameCore::Player::ComponentID id) {
    if (!id.IsValid()) return;
    const auto idInStream = Manager::Add(Command::UPDATE, GameCore::City::CManager::GetCity(id), C6_CACHE_FULL);
    if (idInStream == ~0u) return;
    GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
        event, GameCore::Events::CacheEventStreamID(0xe431107f, idInStream));
}

// Linux XP2 RVA 0x2717700
static void PublishPlayerCityCacheUpdate(uint event, PlayerTypes player) {
    if (!GameCore::Player::Manager::GetInstance().IsValid(player)) return;
    const auto& owner = GameCore::Player::Manager::GetInstance().GetPlayer(player);
    for (const auto& city : owner.GetCities())
        PublishCityCacheUpdate(event, city.GetComponentID());
}

// Linux XP2 RVA 0x2715d80
void Manager::RegisterEvents() {
    Dispatcher::Register(0xe66012a7, OnBuildingChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x7c83dae, OnBuildingAddedToMap, OnCityCacheUpdate);
    Dispatcher::Register(0xe074eef4, OnBuildingAddedToMap, OnCityCacheUpdate);
    Dispatcher::Register(0xfa5b1159, OnCityAddedToMap, OnCityCacheUpdate);
    Dispatcher::Register(0x2b1ba0f8, OnCityFocusChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x53f22816, OnCityRemovedFromMap, OnCityCacheUpdate);
    Dispatcher::Register(0xe808a01e, OnCityFocusChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xc2f385c0, OnCityWorkerChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xd4820ab3, OnCityNameChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x30fbf8d2, OnCityPropertyChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x10419f1f, OnCityPopulationChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x51c84cba, OnReligionChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x99e85ec6, OnReligionFollowersChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x418bc436, OnCityMadePurchase, OnCityCacheUpdate);
    Dispatcher::Register(0xef1e2348, OnCityYieldModifiersChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xe5b20b82, OnImprovementChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x30ae2a3d, OnImprovementChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xb1a27578, OnImprovementChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xc3183902, OnDistrictChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x7bbbe6e0, OnCapitalCityChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x1d103404, OnCityCommandStarted, OnCityCacheUpdate);
    Dispatcher::Register(0x5d706996, OnTradeRouteActivityChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x14deda5a, OnTradeRouteActivityChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x7dddaff1, OnWarDeclared, OnCityCacheUpdate);
    Dispatcher::Register(0x41d2c9c0, OnPeaceMade, OnCityCacheUpdate);
    Dispatcher::Register(0xf621c5ac, OnResearchCompleted, OnCityCacheUpdate);
    Dispatcher::Register(0x44855c91, OnPolicyChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xd127ff37, OnPolicyChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xd559f80d, OnPolicyChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x379681d, OnGreatPersonActivated, OnCityCacheUpdate);
    Dispatcher::Register(0xa235ddf7, OnAiAdvisorUpdated, OnCityCacheUpdate);
    Dispatcher::Register(0xc08fc0f9, OnGoodyHutReward, OnCityCacheUpdate);
    Dispatcher::Register(0xde2d2813, OnCityOccupationChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x1153df52, OnPlayerResourceChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xe05ec908, OnCityTransfered, OnCityCacheUpdate);
    Dispatcher::Register(0xcf9c73f1, OnGovernorAssigned, OnCityCacheUpdate);
    Dispatcher::Register(0xdb0807b6, OnGovernorEstablished, OnCityCacheUpdate);
    Dispatcher::Register(0xcb6c9e05, OnGovernorChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x8c6b2399, OnGovernorPromoted, OnCityCacheUpdate);
    Dispatcher::Register(0x89de2474, OnCityLoyaltyChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x242e68c, OnCulturalIdentityConversionOutcomeChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x312df0f6, OnCulturalIdentityPerturnFromModifiersChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x2c333ac8, OnPlayerAgeChanged, OnCityCacheUpdate);
    Dispatcher::Register(0xa7e78c7a, OnPlayerDarkAgeChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x5a1081ff, OnEmergencyUpdate, OnCityCacheUpdate);
    Dispatcher::Register(0xe0e14d36, OnEmergencyUpdate, OnCityCacheUpdate);
    Dispatcher::Register(0x697de853, OnEmergencyUpdate, OnCityCacheUpdate);
    Dispatcher::Register(0xe869c8ff, OnRandomEvent, OnCityCacheUpdate);
    Dispatcher::Register(0xd210fbfb, OnCityPowerChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x1a71e9f0, OnGreatWorkChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x9648f000, OnGreatWorkChanged, OnCityCacheUpdate);
    Dispatcher::Register(0x6e63a083, OnPlayerTurnEnd, OnCityCacheUpdate);
    Dispatcher::Register(0xf16721cf, OnPlayerTurnEnd, OnCityCacheUpdate);
}

// Linux XP2 RVA 0x2716d90
void Manager::OnCityAddedToMap(unsigned, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheCreate(data->kCity1);
}

// Linux XP2 RVA 0x2716dc0
void Manager::OnCityFocusChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716e30
void Manager::OnCityNameChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716e60
void Manager::OnCityPropertyChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716e00
void Manager::OnCityWorkerChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716e90
void Manager::OnCityPopulationChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716f20
void Manager::OnCityMadePurchase(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716f50
void Manager::OnCityYieldModifiersChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716c90
void Manager::OnBuildingChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (!Reporting::Event::IsInBlock(0xe05ec908)) PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716d00
void Manager::OnBuildingAddedToMap(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (Reporting::Event::IsInBlock(0xe05ec908)) return;
    const auto* plot = GameCore::Map::GetInstance().GetPlot(data->kLocation);
    if (!plot) return;
    const auto* city = GameCore::City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity());
    if (city) PublishCityCacheUpdate(event, city->GetComponentID());
}

// Linux XP2 RVA 0x2716ec0
void Manager::OnReligionChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716ef0
void Manager::OnReligionFollowersChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2716f80
void Manager::OnImprovementChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    const auto location = data->kLocation;
    if (!location.IsValid()) return;
    const auto* plot = Context::GetMap().GetPlot(location);
    const auto* city = City::Manager::GetCity(plot->GetCityAttributes().GetOwningCity());
    if (city) PublishCityCacheUpdate(event, city->GetComponentID());
}

// Linux XP2 RVA 0x2717020
void Manager::OnDistrictChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    const auto location = data->kLocation;
    if (!location.IsValid()) return;
    if (const auto* city = GameCore::City::CManager::GetCityAt(location))
        PublishCityCacheUpdate(event, city->GetComponentID());
}

// Linux XP2 RVA 0x2717580
void Manager::OnPlayerTurnEnd(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x2717090
void Manager::OnCapitalCityChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x27170c0
void Manager::OnCityCommandStarted(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x27170f0
void Manager::OnTradeRouteActivityChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
    PublishCityCacheUpdate(event, data->kCity2);
}

// Linux XP2 RVA 0x2717140
void Manager::OnWarDeclared(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData2));
}

// Linux XP2 RVA 0x2717160
void Manager::OnPeaceMade(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData2));
}

// Linux XP2 RVA 0x2717180
void Manager::OnResearchCompleted(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x2717190
void Manager::OnPolicyChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (!Reporting::Event::IsInBlock(0xe05ec908) && !Reporting::Event::IsInBlock(0xd559f80d))
        PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x27171d0
void Manager::OnGreatPersonActivated(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->kUnit1.GetOwner()));
}

// Linux XP2 RVA 0x27171f0
void Manager::OnAiAdvisorUpdated(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x2717200
void Manager::OnGoodyHutReward(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid()) PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2717240
void Manager::OnCityOccupationChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid()) PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2717280
void Manager::OnPlayerResourceChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (!Reporting::Event::IsInBlock(0xe05ec908) && !Reporting::Event::IsInBlock(0x1153df52))
        PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x27172c0
void Manager::OnCityTransfered(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (!data->kCity1.IsValid()) return;
    for (PlayerTypes player : Player::Manager::GetInstance().GetAliveIDs()) PublishPlayerCityCacheUpdate(event, player);
}

// Linux XP2 RVA 0x2717320
void Manager::OnGovernorAssigned(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid() && data->iData1 != -1)
        PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x27173a0
void Manager::OnGovernorChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x27173b0
void Manager::OnGovernorPromoted(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x2717360
void Manager::OnGovernorEstablished(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid() && data->iData1 != -1)
        PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x27173c0
void Manager::OnCityLoyaltyChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid()) PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2717400
void Manager::OnCulturalIdentityConversionOutcomeChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid()) PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2717440
void Manager::OnCulturalIdentityPerturnFromModifiersChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid()) PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2717480
void Manager::OnPlayerAgeChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x2717490
void Manager::OnPlayerDarkAgeChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x27174a0
void Manager::OnEmergencyUpdate(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, static_cast<PlayerTypes>(data->iData1));
}

// Linux XP2 RVA 0x27174b0
void Manager::OnRandomEvent(unsigned event, const Events::EventData1*, const ::Data::TypedVariantMap*) {
    PublishPlayerCityCacheUpdate(event, Context::GetLocalPlayer());
}

// Linux XP2 RVA 0x27174d0
void Manager::OnCityPowerChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishCityCacheUpdate(event, data->kCity1);
}

// Linux XP2 RVA 0x2717500
void Manager::OnGreatWorkChanged(unsigned event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (data->kCity1.IsValid()) PublishCityCacheUpdate(event, data->kCity1);
    if (data->kCity2.IsValid()) PublishCityCacheUpdate(event, data->kCity2);
}

// Linux XP2 RVA 0x2716ce0
void Manager::OnCityCacheUpdate(const Events::CacheEventData& event) {
    if (event.kStreamID.hType == static_cast<uint>(Type::STREAM_TYPE)) Process(event.kStreamID.uiID);
}

static EventEntryVector ms_aEventInstances;

// Linux XP2 RVA 0x2716a60
uint Manager::Add(Command eCommand, const GameCore::City::Instance* pkCity, bool bChildObjects) {
    if (pkCity) {
        const auto id = ms_aEventInstances.Alloc();
        auto& entry = ms_aEventInstances[id].data;
        Instance::Fill(pkCity, entry.m_kCommon.m_kValues);
        entry.m_kCommon.m_eCommand = eCommand;
        Growth::Fill(&pkCity->GetGrowth(), entry.m_kGrowth.m_kValues);
        entry.m_kGrowth.m_eCommand = Command::UPDATE;
        Culture::Fill(&pkCity->GetCulture(), entry.m_kCulture.m_kValues);
        entry.m_kCulture.m_eCommand = Command::UPDATE;
        Gold::Fill(&pkCity->GetGold(), entry.m_kGold.m_kValues);
        entry.m_kGold.m_eCommand = Command::UPDATE;
        Religion::Fill(&pkCity->GetReligion(), entry.m_kReligion.m_kValues);
        entry.m_kReligion.m_eCommand = Command::UPDATE;
        Districts::Fill(&pkCity->GetDistricts(), entry.m_kDistricts.m_kValues);
        entry.m_kDistricts.m_eCommand = Command::UPDATE;
        Trade::Fill(&pkCity->GetTrade(), entry.m_kTrade.m_kValues);
        entry.m_kTrade.m_eCommand = Command::UPDATE;
        CulturalIdentity::Fill(&pkCity->GetCulturalIdentity(), entry.m_kCulturalIdentity.m_kValues);
        entry.m_kCulturalIdentity.m_eCommand = Command::UPDATE;
        Power::Fill(&pkCity->GetPower(), entry.m_kPower.m_kValues);
        entry.m_kPower.m_eCommand = Command::UPDATE;
        if (pkCity->HasCityBuildAI()) {
            AI::CityBuild::Fill(&pkCity->GetCityBuildAI(), entry.m_kCityAi.m_kValues);
            entry.m_kCityAi.m_eCommand = Command::UPDATE;
        }
        entry.m_kProperties.Copy(pkCity->GetDynamicProperties(), nullptr, false);
        return id;
    }
    return EventEntryVector::INVALID_KEY;
}

// Linux XP2 RVA 0x2716c10
void Manager::Process(uint uiID) {
    if (!ms_aEventInstances.is_element_valid(uiID)) return;
    const auto& entry = ms_aEventInstances[uiID].data;
    Context::EditPlayer(entry.m_kCommon.m_kValues.m_kVariants.m_eOwner).EditCities().Update(entry, true);
    Destroy(uiID);
}

// Linux XP2 RVA 0x2716c70
void Manager::Destroy(uint uiID) {
    EventStreamPolicy::FreeNode(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x2716990
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

// Linux XP2 RVA 0x2716c80
void Manager::Clear() {
    ms_aEventInstances.clear();
}

// Linux XP2 RVA 0x27169c0
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    System::EventStream::EntryStatus kStatus;
    kList.push_back(kStatus);
    kList.back().m_hType = static_cast<uint>(Type::STREAM_TYPE);
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x2717f10
Entry::Common::Common() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f20
Entry::Growth::Growth() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f30
Entry::Culture::Culture() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f40
Entry::Gold::Gold() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f50
Entry::Religion::Religion() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f60
Entry::Districts::Districts() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f70
Entry::Trade::Trade() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f80
Entry::CulturalIdentity::CulturalIdentity() : m_eCommand{} {}

// Linux XP2 RVA 0x2717f90
Entry::Power::Power() : m_eCommand{} {}

// Linux XP2 RVA 0x2717fa0
Entry::CityAi::CityAi() : m_eCommand{} {}

} // namespace GameCore::Cache::City::EventStream

// Linux XP2 RVA 0x27169a0
void GameCore::Cache::City::EventStream::Manager::UnregisterEvents() {
}

namespace GameCore::Cache::City::EventStream {

// Linux XP2 RVA 0x2717590
void Manager::PublishDestroy(uint event, const GameCore::Player::ComponentID& id) {
    const auto* city = GameCore::City::CManager::GetCity(id);
    const auto idInStream = Manager::Add(Command::DESTROY, city, false);
    GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
        event, GameCore::Events::CacheEventStreamID(0xe431107f, idInStream));
}

} // namespace GameCore::Cache::City::EventStream
