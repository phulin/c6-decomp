#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/InstanceValues.hpp"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Area_Builder.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/MapAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPositioner.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/InitializationParameters.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Area_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Landmass_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/MovementAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate5.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/Movement.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/LayeredPlotCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.parts/FeatureLayout.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Portal_Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.parts/PlotYieldData.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/Instance.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x2a46dd0
OStream& operator<<(OStream& stream, const GameCore::Map::Instance& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2a46ff0
IStream& operator>>(IStream& stream, GameCore::Map::Instance& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x2a47240
OStream& operator<<(OStream& stream, const GameCore::Map::PlotVector& plots) {
    stream << GameCore::Map::Plot::Instance::GetSerializationVersion();
    stream << plots.size();
    for (auto it = plots.begin(); it != plots.end(); ++it)
        it->Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2a472c0
IStream& operator>>(IStream& stream, GameCore::Map::PlotVector& plots) {
    int version;
    unsigned int count;
    stream >> version;
    stream >> count;
    plots.resize(count);
    for (unsigned int i = 0; i < count; ++i)
        plots[i].Read(stream, version);
    return stream;
}

} // namespace Serialization

namespace GameCore::Map {

// Linux XP2 RVA 0x2a47330
InstanceValues::InstanceValues(GameCore::Map::Instance * pkParent)
    : m_kAreas(pkParent),
      m_kAreaBuilder(pkParent),
      m_kLandmasses(pkParent),
      m_kLandmassBuilder(pkParent),
      m_kRegions(pkParent),
      m_kRegionBuilder(pkParent),
      m_kStartPositioner(pkParent),
      m_kContinents(),
      m_kCityPlots(pkParent),
      m_kFeaturePlots(pkParent),
      m_kCities(pkParent) {}

const int CurrentVersion = 4;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a47590
Instance::Instance(GameCore::Game::Instance * pkParent)
    : IInstance(pkParent),
      m_syncArchive(*this, AutoVariableString("Map"), AutoVariable::GetSyncManager()),
      m_iLandPlots(AutoVariableString("m_iLandPlots"), m_syncArchive, 0, false),
      m_iOwnedPlots(AutoVariableString("m_iOwnedPlots"), m_syncArchive, 0, false),
      m_iNaturalWonderCount(AutoVariableString("m_iNaturalWonderCount"), m_syncArchive, 0, false),
      m_aiResourceCount(AutoVariableString("m_aiResourceCount"), m_syncArchive),
      m_aiLandResourceCount(AutoVariableString("m_aiLandResourceCount"), m_syncArchive),
      m_aPlots(AutoVariableString("m_aPlots"), m_syncArchive),
      m_kUnits(AutoVariableString("m_kUnits"), m_syncArchive), m_pkValues(nullptr) {
    {
        GameCore::Player::ComponentID componentID(GameCore::PlayerTypes(-1), 0,
            GameCore::Player::ComponentID::MAP_INSTANCE);
        m_syncArchive.SetID(componentID.GetBits());
    }
    m_pkValues = new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Map_Instance.cpp"),
        225, 51, 0) InstanceValues(this);
}

// Linux XP2 RVA 0x2a47950
Instance::~Instance() {
    Uninitialize();
    delete m_pkValues;
}

// Linux XP2 RVA 0x2a46df0
bool Instance::Write(Serialization::OStream & saveTo) const {
    saveTo << CurrentVersion;
    saveTo << GetGridWidth();
    saveTo << GetGridHeight();
    saveTo << GetTopLatitude();
    saveTo << GetBottomLatitude();
    saveTo << IsWrapX();
    saveTo << IsWrapY();
    saveTo << GetMapSize();
    saveTo << m_iLandPlots;
    saveTo << m_iOwnedPlots;
    saveTo << m_iNaturalWonderCount;
    Serialization::WriteIndexHashArray(saveTo, &m_aiResourceCount.get().front(),
        Definitions::GetResourceDefinitions());
    Serialization::WriteIndexHashArray(saveTo, &m_aiLandResourceCount.get().front(),
        Definitions::GetResourceDefinitions());
    saveTo << GetPlayerVisibility();
    saveTo << GetAreas();
    saveTo << GetLandmasses();
    saveTo << GetRegions();
    saveTo << GetContinents();
    saveTo << GetFeaturePlots();
    saveTo << m_aPlots.get();
    saveTo << GetUnits();
    return WriteComponents(saveTo);
}

// Linux XP2 RVA 0x2a47010
bool Instance::Read(Serialization::IStream & loadFrom) {
    int version;
    loadFrom >> version;
    InitializationParameters params(0, 0, 90, -90, true, false, MapSizeTypes::NO_MAPSIZE);
    loadFrom >> params.m_iGridWidth;
    loadFrom >> params.m_iGridHeight;
    loadFrom >> params.m_iTopLatitude;
    loadFrom >> params.m_iBottomLatitude;
    loadFrom >> params.m_bWrapX;
    loadFrom >> params.m_bWrapY;
    Initialize(params);
    if (version == 1) {
        int ignored = 0;
        loadFrom >> ignored;
        loadFrom >> ignored;
    }
    loadFrom >> m_kConstants.m_eMapSizeType;
    loadFrom >> m_iLandPlots;
    loadFrom >> m_iOwnedPlots;
    loadFrom >> m_iNaturalWonderCount;
    Serialization::ReadIndexHashArray(loadFrom, &m_aiResourceCount.edit().front(),
        Definitions::GetResourceDefinitions());
    Serialization::ReadIndexHashArray(loadFrom, &m_aiLandResourceCount.edit().front(),
        Definitions::GetResourceDefinitions());
    loadFrom >> EditPlayerVisibility();
    loadFrom >> EditAreas();
    loadFrom >> EditLandmasses();
    loadFrom >> EditRegions();
    loadFrom >> EditContinents();
    if (version >= 3) loadFrom >> EditFeaturePlots();
    loadFrom >> m_aPlots.edit();
    loadFrom >> EditUnits();
    if (version >= 4) return ReadComponents(loadFrom);
    return true;
}

// Linux XP2 RVA 0x2a47c00
void Instance::Initialize(const InitializationParameters & kParams) {
    InitializeUtilities();
    Reset(kParams);
    InitPlots();
    const uint width = GetGridWidth();
    const uint height = GetGridHeight();
    EditUnits().Initialize(width, height);
    EditUnits().AddLayer(0);
    InitializeComponents();
    GameCore::Game::GetInstance().GetSignals().OnMapInitialized.Dispatch(this);
}

// Linux XP2 RVA 0x2a47ca0
void Instance::Reset(const InitializationParameters & kParams) {
    if (m_aPlots.get().size()) {
        GetCityPlots().Uninitialize();
        EditFeaturePlots().Uninitialize();
    }
    m_kConstants.m_iGridWidth = kParams.m_iGridWidth;
    m_kConstants.m_iGridHeight = kParams.m_iGridHeight;
    if (m_kConstants.m_iGridHeight * m_kConstants.m_iGridWidth != m_kConstants.m_iGridSize ||
        !m_aPlots.get().size()) {
        int gridSize = m_kConstants.m_iGridHeight;
        gridSize *= m_kConstants.m_iGridWidth;
        m_kConstants.m_iGridSize = gridSize;
        m_aPlots.edit().set_capacity(0);
        EditPlayerVisibility().Destroy();
    }
    m_iLandPlots = 0;
    m_iOwnedPlots = 0;
    m_iNaturalWonderCount = 0;
    m_kConstants.m_iTopLatitude = kParams.m_iTopLatitude;
    m_kConstants.m_iBottomLatitude = kParams.m_iBottomLatitude;
    m_kConstants.m_iTopLatitude = std::max(-90, (90 > m_kConstants.m_iTopLatitude ? m_kConstants.m_iTopLatitude : 90));
    m_kConstants.m_iBottomLatitude = std::max(-90, (90 > m_kConstants.m_iBottomLatitude ? m_kConstants.m_iBottomLatitude : 90));
    m_kConstants.m_eMapSizeType = kParams.m_eMapSize;
    m_kConstants.m_bWrapX = kParams.m_bWrapX;
    m_kConstants.m_bWrapY = kParams.m_bWrapY;
    const int resourceCount = Definitions::GetResourceDefinitions().GetCount();
    if (resourceCount) {
        m_aiResourceCount.edit().clear();
        m_aiResourceCount.edit().resize(resourceCount, 0);
        m_aiLandResourceCount.edit().clear();
        m_aiLandResourceCount.edit().resize(resourceCount, 0);
    }
    EditAreas().Clear();
    EditLandmasses().Clear();
    EditRegions().Clear();
    EditUnits().Clear();
    EditContinents().clear();
    GetAreaBuilder().Initialize();
    GetLandmassBuilder().Initialize();
    GetRegionBuilder().Uninitialize();
    GetRegionBuilder().Initialize();
    GetStartPositioner().Initialize();
    GameCore::Formation::Movement::GetInstance().Initialize(this);
    GameCore::Trade::Movement::GetInstance().Initialize(this);
}

// Linux XP2 RVA 0x2a480e0
void Instance::DoTurn() {
    for (uint index = 0; index < GetComponentCount(); ++index)
        EditComponentByIndex(index)->DoTurn();
}

// Linux XP2 RVA 0x2a48130
int Instance::GetResourceCount(GameCore::ResourceTypes eResource) const {
    const auto * resource = Definitions::GetResourceDefinitions().Find(static_cast<uint>(eResource));
    if (resource) return m_aiResourceCount.get()[resource->GetCollectionIndex()];
    return 0;
}

// Linux XP2 RVA 0x2a48180
void Instance::ChangeResourceCount(GameCore::ResourceTypes eIndex, int iChange) {
    const uint index = static_cast<uint>(eIndex);
    m_aiResourceCount.edit()[index] = (m_aiResourceCount.get()[index] + iChange);
}

// Linux XP2 RVA 0x2a481c0
int Instance::GetLandResourceCount(GameCore::ResourceTypes eResource) const {
    const auto * resource = Definitions::GetResourceDefinitions().Find(static_cast<uint>(eResource));
    if (resource) return m_aiLandResourceCount.get()[resource->GetCollectionIndex()];
    return 0;
}

// Linux XP2 RVA 0x2a48210
void Instance::ChangeLandResourceCount(GameCore::ResourceTypes eIndex, int iChange) {
    const uint index = static_cast<uint>(eIndex);
    m_aiLandResourceCount.edit()[index] = (m_aiLandResourceCount.get()[index] + iChange);
}

// Linux XP2 RVA 0x2a482b0
int Instance::GetFeatureCount(GameCore::FeatureTypes eFeature) const {
    const auto featureType = Types::GetIndex(eFeature);
    int count = 0;
    if (featureType != GameCore::FeatureTypes(-1)) {
        const int plotCount = GetPlotCount();
        if (plotCount <= 0) return count;
        for (int plotIndex = 0; plotIndex != plotCount; ++plotIndex) {
            const Feature::Instance feature = GetPlotUnchecked(plotIndex)->GetFeature();
            if (feature.GetType() != featureType) continue;
            if (!feature.GetLayout()) {
                ++count;
                continue;
            }
            count += plotIndex == feature.GetLayout()->GetLowestPlotIndex();
        }
        return count;
    }
    return count;
}

// Linux XP2 RVA 0x2a48520
bool Instance::RestoreVisibility(Player::Visibility::VisibilityMask ePlotUpdateMask) {
    auto & visibility = GetPlayerVisibility();
    const auto observer = Context::Globals::GetLocalObserver();
    const auto & observerVisibility = Context::Globals::GetPlayerVisibility(observer);
    const int plotCount = GetPlotCount();
    if (plotCount > 0) {
        ePlotUpdateMask = static_cast<Player::Visibility::VisibilityMask>(
            ePlotUpdateMask & ~Player::Visibility::VISIBILITY_MASK_RESOURCES);
        for (int plotIndex = 0; plotIndex < plotCount; ++plotIndex) {
            const auto revealedState = observerVisibility.GetRevealedState(plotIndex);
            if (revealedState != GameCore::RevealedState(0))
                visibility.RefreshVisibility(observer, plotIndex, revealedState, ePlotUpdateMask);
        }
    }
    bool restored = GetResourceBuilder().RestoreVisibility();
    restored &= GetImprovementBuilder().RestoreVisibility();
    restored &= GetRouteBuilder().RestoreVisibility();
    return restored;
}

// Linux XP2 RVA 0x2a48600
bool Instance::SwapVisibility(GameCore::PlayerTypes ePrevPlayer) {
    if (ePrevPlayer == GameCore::PlayerTypes(-1))
        return RestoreVisibility(Player::Visibility::VISIBILITY_MASK_ALL);
    auto & visibility = GetPlayerVisibility();
    const auto observer = Context::Globals::GetLocalObserver();
    if (observer != ePrevPlayer) {
        const auto & observerVisibility = Context::Globals::GetPlayerVisibility(observer);
        const auto & previousVisibility = Context::Globals::GetPlayerVisibility(ePrevPlayer);
        const int plotCount = GetPlotCount();
        for (int plotIndex = 0; plotIndex < plotCount; ++plotIndex) {
            const auto revealedState = observerVisibility.GetRevealedState(plotIndex);
            if (revealedState != previousVisibility.GetRevealedState(plotIndex))
                visibility.RefreshVisibility(observer, plotIndex, revealedState,
                    Player::Visibility::VISIBILITY_MASK_ALL);
        }
        bool swapped = GetResourceBuilder().SwapVisibility(ePrevPlayer);
        swapped &= GetImprovementBuilder().SwapVisibility(ePrevPlayer);
        swapped &= GetRouteBuilder().SwapVisibility(ePrevPlayer);
        return swapped;
    }
    return true;
}

// Linux XP2 RVA 0x2a488e0
void Instance::RegisterComponents() {
    Route::Manager::RegisterComponent("Route", Route::Manager::CreateComponent);
    EditParent().EditParent().RegisterComponents(0x9946ba81);
}

// Linux XP2 RVA 0x2a48070
GameCore::Map::CityPlots & Instance::GetCityPlots() { return m_pkValues->m_kCityPlots; }

// Linux XP2 RVA 0x2a48080
GameCore::Map::FeaturePlots & Instance::EditFeaturePlots() { return m_pkValues->m_kFeaturePlots; }

// Linux XP2 RVA 0x2a48090
GameCore::Map::Player::Visibility::Manager & Instance::EditPlayerVisibility() { return m_pkValues->m_kPlayerVisibility; }

// Linux XP2 RVA 0x2a480a0
GameCore::Map::Area::Builder & Instance::GetAreaBuilder() { return m_pkValues->m_kAreaBuilder; }

// Linux XP2 RVA 0x2a480c0
GameCore::Map::Region::Builder & Instance::GetRegionBuilder() { return m_pkValues->m_kRegionBuilder; }

// Linux XP2 RVA 0x2a480d0
GameCore::Map::StartPositioner & Instance::GetStartPositioner() { return m_pkValues->m_kStartPositioner; }

// Linux XP2 RVA 0x2a48370
GameCore::Map::Continent::Instance * Instance::GetContinentInUse(GameCore::ContinentTypes type) {
    if (type == static_cast<GameCore::ContinentTypes>(-1)) return nullptr;
    auto it = EditContinents().begin();
    while (it != EditContinents().end()) {
        if (it->GetContinentType() == type) return &*it;
        ++it;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a483e0
GameCore::Map::Continent::Instance * Instance::AddContinentInUse(GameCore::ContinentTypes type) {
    if (type == static_cast<GameCore::ContinentTypes>(-1)) return nullptr;
    if (auto* existing = GetContinentInUse(type)) return existing;
    Continent::Instance entry;
    entry.SetContinentType(type);
    EditContinents().push_back(entry);
    return &EditContinents()[EditContinents().size() - 1];
}

// Linux XP2 RVA 0x2a485f0
GameCore::Map::Player::Visibility::Manager & Instance::GetPlayerVisibility() { return m_pkValues->m_kPlayerVisibility; }

// Linux XP2 RVA 0x2a48730
const GameCore::Map::Player::Visibility::Manager & Instance::GetPlayerVisibility() const { return m_pkValues->m_kPlayerVisibility; }

// Linux XP2 RVA 0x2a48760
const GameCore::Map::CityContainer & Instance::GetCities() const { return m_pkValues->m_kCities; }

// Linux XP2 RVA 0x2a48770
GameCore::Map::CityContainer & Instance::EditCities() { return m_pkValues->m_kCities; }

// Linux XP2 RVA 0x2a48800
GameCore::Map::Terrain::Builder & Instance::GetTerrainBuilder() { return m_pkValues->m_kTerrainBuilder; }

// Linux XP2 RVA 0x2a48810
const GameCore::Map::Terrain::Builder & Instance::GetTerrainBuilder() const { return m_pkValues->m_kTerrainBuilder; }

// Linux XP2 RVA 0x2a48880
const GameCore::Map::StartPositioner & Instance::GetStartPositioner() const { return m_pkValues->m_kStartPositioner; }

// Linux XP2 RVA 0x2a48890
const GameCore::Map::CityPlots & Instance::GetCityPlots() const { return m_pkValues->m_kCityPlots; }

// Linux XP2 RVA 0x2a488c0
const GameCore::Map::FeaturePlots & Instance::GetFeaturePlots() const { return m_pkValues->m_kFeaturePlots; }

// Linux XP2 RVA 0x2a496d0
bool Instance::IsKindOf(uint uiType) const { return uiType == 0; }

// Linux XP2 RVA 0x2a496e0
bool Instance::IsFinalKindOf(uint uiType) const { return uiType == 0; }

// Linux XP2 RVA 0x2a48740
const GameCore::Map::Player::Visibility::Instance & Instance::GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const {
    return m_pkValues->m_kPlayerVisibility.GetVisibility(ePlayer);
}

// Linux XP2 RVA 0x2a48750
const GameCore::Map::UnitContainer & Instance::GetUnits() const {
    return m_kUnits.get();
}

// Linux XP2 RVA 0x2a488d0
GameCore::Map::UnitContainer & Instance::EditUnits() {
    return m_kUnits.edit();
}

// Linux XP2 RVA 0x2a48780
const GameCore::Map::Area::Container & Instance::GetAreas() const {
    return m_pkValues->m_kAreas;
}

// Linux XP2 RVA 0x2a48790
GameCore::Map::Area::Container & Instance::EditAreas() {
    return m_pkValues->m_kAreas;
}

// Linux XP2 RVA 0x2a487a0
const GameCore::Map::Continent::ContVector & Instance::GetContinents() const {
    return m_pkValues->m_kContinents;
}

// Linux XP2 RVA 0x2a487b0
GameCore::Map::Continent::ContVector & Instance::EditContinents() {
    return m_pkValues->m_kContinents;
}

// Linux XP2 RVA 0x2a487c0
const GameCore::Map::Landmass::Container & Instance::GetLandmasses() const {
    return m_pkValues->m_kLandmasses;
}

// Linux XP2 RVA 0x2a487d0
GameCore::Map::Landmass::Container & Instance::EditLandmasses() {
    return m_pkValues->m_kLandmasses;
}

// Linux XP2 RVA 0x2a487e0
const GameCore::Map::Region::Container & Instance::GetRegions() const {
    return m_pkValues->m_kRegions;
}

// Linux XP2 RVA 0x2a487f0
GameCore::Map::Region::Container & Instance::EditRegions() {
    return m_pkValues->m_kRegions;
}

// Linux XP2 RVA 0x2a497b0
int Instance::GetNaturalWonderCount() const {
    return m_iNaturalWonderCount.get();
}

// Linux XP2 RVA 0x2a48500
GameCore::Map::Improvement::Builder & Instance::GetImprovementBuilder() {
    return m_pkValues->m_kImprovementBuilder;
}

// Linux XP2 RVA 0x2a48820
const GameCore::Map::Improvement::Builder & Instance::GetImprovementBuilder() const {
    return m_pkValues->m_kImprovementBuilder;
}

// Linux XP2 RVA 0x2a484f0
GameCore::Map::Resource::Builder & Instance::GetResourceBuilder() {
    return m_pkValues->m_kResourceBuilder;
}

// Linux XP2 RVA 0x2a48830
const GameCore::Map::Resource::Builder & Instance::GetResourceBuilder() const {
    return m_pkValues->m_kResourceBuilder;
}

// Linux XP2 RVA 0x2a48510
GameCore::Map::Route::Builder & Instance::GetRouteBuilder() {
    return m_pkValues->m_kRouteBuilder;
}

// Linux XP2 RVA 0x2a48840
const GameCore::Map::Route::Builder & Instance::GetRouteBuilder() const {
    return m_pkValues->m_kRouteBuilder;
}

// Linux XP2 RVA 0x2a480b0
GameCore::Map::Landmass::Builder & Instance::GetLandmassBuilder() {
    return m_pkValues->m_kLandmassBuilder;
}

// Linux XP2 RVA 0x2a488a0
GameCore::Map::Improvement::Yields & Instance::GetImprovementYields() {
    return m_pkValues->m_kImprovementYields;
}

// Linux XP2 RVA 0x2a488b0
const GameCore::Map::Improvement::Yields & Instance::GetImprovementYields() const {
    return m_pkValues->m_kImprovementYields;
}

// Linux XP2 RVA 0x2a48980
GameCore::Map::Plot::Instance * Instance::EditPlot(int iX, int iY) {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(iX, GetGridWidth(), IsWrapX());
    const int y = CoordRange(iY, GetGridHeight(), IsWrapY());
    if (IsPlot(x, y) == true) return &m_aPlots.edit()[GetPlotIndex(x, y)];
    return nullptr;
}

// Linux XP2 RVA 0x2a48a30
const GameCore::Map::Plot::Instance * Instance::GetPlot(int iX, int iY) const {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(iX, GetGridWidth(), IsWrapX());
    const int y = CoordRange(iY, GetGridHeight(), IsWrapY());
    if (!IsPlot(x, y)) return nullptr;
    return &m_aPlots.get()[GetPlotIndex(x, y)];
}

// Linux XP2 RVA 0x2a48ba0
const GameCore::Map::Plot::Instance * Instance::GetPlot(const GameCore::PlotCoord & kLocation) const {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(kLocation.x, GetGridWidth(), IsWrapX());
    const int y = CoordRange(kLocation.y, GetGridHeight(), IsWrapY());
    if (!IsPlot(x, y)) return nullptr;
    return &m_aPlots.get()[GetPlotIndex(x, y)];
}

// Linux XP2 RVA 0x2a48c50
GameCore::Map::Plot::Instance * Instance::EditPlotCheckInvalid(int iX, int iY) {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    return &m_aPlots.edit()[GetPlotIndex(iX, iY)];
}

// Linux XP2 RVA 0x2a48ca0
const GameCore::Map::Plot::Instance * Instance::GetPlotCheckInvalid(int iX, int iY) const {
    if (iX == PlotCoord::INVALID_COORD) return nullptr;
    if (iY == PlotCoord::INVALID_COORD) return nullptr;
    return &m_aPlots.get()[GetPlotIndex(iX, iY)];
}

// Linux XP2 RVA 0x2a48cd0
GameCore::Map::Plot::Instance * Instance::EditPlotCheckInvalid(const GameCore::PlotCoord & kLocation) {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    return &m_aPlots.edit()[GetPlotIndex(kLocation.x, kLocation.y)];
}

// Linux XP2 RVA 0x2a48d20
const GameCore::Map::Plot::Instance * Instance::GetPlotCheckInvalid(const GameCore::PlotCoord & kLocation) const {
    if (kLocation.x == PlotCoord::INVALID_COORD) return nullptr;
    if (kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    return &m_aPlots.get()[GetPlotIndex(kLocation.x, kLocation.y)];
}

// Linux XP2 RVA 0x2a48d60
GameCore::Map::Plot::Instance * Instance::EditPlotUnchecked(int iX, int iY) {
    return &m_aPlots.edit()[GetPlotIndex(iX, iY)];
}

// Linux XP2 RVA 0x2a48db0
const GameCore::Map::Plot::Instance * Instance::GetPlotUnchecked(int iX, int iY) const {
    return &m_aPlots.get()[GetPlotIndex(iX, iY)];
}

// Linux XP2 RVA 0x2a48dd0
GameCore::Map::Plot::Instance * Instance::EditPlotUnchecked(const GameCore::PlotCoord & kLocation) {
    return &m_aPlots.edit()[GetPlotIndex(kLocation.x, kLocation.y)];
}

// Linux XP2 RVA 0x2a48e10
const GameCore::Map::Plot::Instance * Instance::GetPlotUnchecked(const GameCore::PlotCoord & kLocation) const {
    return &m_aPlots.get()[GetPlotIndex(kLocation.x, kLocation.y)];
}

// Linux XP2 RVA 0x2a48250
void Instance::ChangeLandPlotCount(int iChange) {
    m_iLandPlots += iChange;
}

// Linux XP2 RVA 0x2a48290
void Instance::ChangeNaturalWonderCount(int iChange) {
    m_iNaturalWonderCount += iChange;
}

// Linux XP2 RVA 0x2a48ae0
GameCore::Map::Plot::Instance * Instance::EditPlot(const GameCore::PlotCoord & kLocation) {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(kLocation.x, GetGridWidth(), IsWrapX());
    const int y = CoordRange(kLocation.y, GetGridHeight(), IsWrapY());
    if (IsPlot(x, y) == false) return nullptr;
    return &m_aPlots.edit()[GetPlotIndex(x, y)];
}

// Linux XP2 RVA 0x2a47a70
void Instance::Uninitialize() {
    UninitializeComponents();
    if (m_aPlots.get().size()) {
        GetCityPlots().Uninitialize();
        EditFeaturePlots().Uninitialize();
    }
    m_aPlots.edit().set_capacity(0);
    GetRegionBuilder().Uninitialize();
    EditRegions().Uninitialize();
    GetStartPositioner().Uninitialize();
    EditPlayerVisibility().Destroy();
}

// Linux XP2 RVA 0x2a47b40
void Instance::Initialize() {
    GetPropertyValueManager()->RegisterKey("Feature");
    InitializationParameters params(0, 0, 90, -90, true, false, MapSizeTypes::NO_MAPSIZE);
    params.m_iGridWidth = GetGridWidth();
    params.m_iGridHeight = GetGridHeight();
    params.m_iTopLatitude = GetTopLatitude();
    params.m_iBottomLatitude = GetBottomLatitude();
    params.m_bWrapX = IsWrapX();
    params.m_bWrapY = IsWrapY();
    params.m_eMapSize = GetMapSize();
    Initialize(params);
}

// Linux XP2 RVA 0x2a47f40
void Instance::InitPlots() {
    if (!m_aPlots.get().size()) {
        if (const int count = GetPlotCount()) m_aPlots.edit().resize(count);
    }
    auto& visibility = EditPlayerVisibility();
    const int width = GetGridWidth();
    const int height = GetGridHeight();
    const bool wrapX = IsWrapX();
    visibility.Initialize(width, height, wrapX, IsWrapY());
    if (!m_aPlots.get().size()) return;
    for (int y = 0; y < GetGridHeight(); ++y)
        for (int x = 0; x < GetGridWidth(); ++x)
            EditPlot(x, y)->Initialize(x, y);
    GetCityPlots().Initialize();
    EditFeaturePlots().Initialize();
}

// Linux XP2 RVA 0x2a48490
bool Instance::RestoreVisualState() {
    bool bResult = GetResourceBuilder().RestoreVisualState();
    bResult &= GetImprovementBuilder().RestoreVisualState();
    bResult &= GetRouteBuilder().RestoreVisualState();
    bResult &= GetStartPositioner().RestoreVisualState();
    return bResult;
}

} // namespace GameCore::Map

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2a474d0
const GameCore::Map::Instance & GetInstance() {
    return *Context::Globals::GetMap();
}

// Linux XP2 RVA 0x2a474e0
const GameCore::Map::Instance & Get() {
    return *Context::Globals::GetMap();
}

// Linux XP2 RVA 0x2a47570
GameCore::Map::Instance & EditInstance() {
    return *Context::Globals::EditMap();
}

// Linux XP2 RVA 0x2a47580
GameCore::Map::Instance & Edit() {
    return *Context::Globals::EditMap();
}

// Linux XP2 RVA 0x2a47510
const GameCore::Map::IInstance& Get(const GameCore::Interfaces::ICore* pkParent) {
    if (pkParent->IsFinalKindOf(0)) return Get();
    return Cache::Map::GetInstance();
}

// Linux XP2 RVA 0x2a47550
const GameCore::Map::IInstance& Get(const GameCore::Interfaces::ICore& kParent) {
    if (kParent.IsFinalKindOf(0)) return Get();
    return Cache::Map::GetInstance();
}

// Linux XP2 RVA 0x2a474f0
const GameCore::Map::IInstance& GetInstance(const GameCore::Interfaces::ICore* pkParent) {
    if (pkParent->IsFinalKindOf(0)) return GetInstance();
    return Cache::Map::GetInstance();
}

// Linux XP2 RVA 0x2a47530
const GameCore::Map::IInstance& GetInstance(const GameCore::Interfaces::ICore& kParent) {
    if (kParent.IsFinalKindOf(0)) return GetInstance();
    return Cache::Map::GetInstance();
}

} // namespace GameCore::Map

// Linux XP2 RVA 0x2a47f30
void GameCore::Map::Instance::Setup() {
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a48950
GameCore::Game::Instance & Instance::EditParent() {
    return *static_cast<GameCore::Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2a48960
GameCore::Game::Instance * Instance::GetGame() const {
    return static_cast<GameCore::Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2a48970
const GameCore::Game::Instance & Instance::GetParent() const {
    return *static_cast<GameCore::Game::Instance*>(m_pkParent);
}

} // namespace GameCore::Map
