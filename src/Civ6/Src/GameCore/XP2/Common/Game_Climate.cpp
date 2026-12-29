#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/AtmosphereModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/DroughtModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOffModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/SeaLevelModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/StormModel.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/src/GameCore/Game/Climate/Footprint.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"
#include "Reconstruction/inc/GameCore/Configuration/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MapTemperature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventIndex.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_Consumption.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/ResourcePower.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/NotificationData.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.parts/GameSpeed.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.parts/Map.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.parts/RealismSetting.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_Consumption.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/RandomEvents.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/CarbonSequestered.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceConsumed.auto.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PrevailingWind.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.parts/RandomEvent_Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_ImprovementPlacement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationLevel.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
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
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CityIdentityPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/CityReligiousPressure.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/GreatWorkBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.parts/CoastalLowland.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.parts/Continent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.parts/RandomEvent_Damage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.parts/RandomEvent_Yield.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/EmergencySignal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/ArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/PlayerAllowances.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/MessageData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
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
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

namespace Serialization {

static const int CurrentVersion = 28;

// Linux XP2 RVA 0x2966b00
OStream& operator<<(OStream& stream, const GameCore::Game::Climate::Storm& value) {
    stream << CurrentVersion;
    stream << value.m_eStormType;
    EnumToStream(stream, value.m_eSeverity);
    stream << value.m_bActive;
    stream << value.m_iStartTurn;
    stream << value.m_iStartPlot;
    stream << value.m_iCurrentPlot;
    stream << value.m_eCurrentDirection;
    stream << value.m_aTurnEndPlots;
    stream << value.m_aPlotsAffected;
    stream << value.m_szName;
    return stream;
}

// Linux XP2 RVA 0x2966ba0
IStream& operator>>(IStream& stream, GameCore::Game::Climate::Storm& value) {
    int version;
    stream >> version;
    if (version >= 16) stream >> value.m_eStormType;
    else EnumFromStream(stream, value.m_eStormType);
    EnumFromStream(stream, value.m_eSeverity);
    stream >> value.m_bActive;
    stream >> value.m_iStartTurn;
    ReadVersioned(stream, value.m_iStartPlot, version, 26, -1);
    ReadVersioned(stream, value.m_iCurrentPlot, version, 7, -1);
    ReadVersioned(stream, value.m_eCurrentDirection, version, 14, static_cast<GameCore::DirectionTypes>(-1));
    stream >> value.m_aTurnEndPlots;
    ReadVersioned(stream, value.m_aPlotsAffected, version, 6, value.m_aPlotsAffected);
    ReadVersioned(stream, value.m_szName, version, 10, "");
    return stream;
}

// Linux XP2 RVA 0x2966ce0
OStream& operator<<(OStream& stream, const GameCore::Game::Climate::Drought& value) {
    stream << CurrentVersion;
    stream << value.m_eDroughtType;
    EnumToStream(stream, value.m_eSeverity);
    stream << value.m_bActive;
    stream << value.m_iStartTurn;
    stream << value.m_iStartPlot;
    stream << value.m_iEndTurn;
    stream << value.m_iCurrentPlot;
    stream << value.m_aTurnEndPlots;
    stream << value.m_szName;
    return stream;
}

// Linux XP2 RVA 0x2966e70
IStream& operator>>(IStream& stream, GameCore::Game::Climate::Drought& value) {
    int version;
    stream >> version;
    if (version >= 16) stream >> value.m_eDroughtType;
    else EnumFromStream(stream, value.m_eDroughtType);
    EnumFromStream(stream, value.m_eSeverity);
    stream >> value.m_bActive;
    stream >> value.m_iStartTurn;
    ReadVersioned(stream, value.m_iStartPlot, version, 26, -1);
    stream >> value.m_iEndTurn;
    stream >> value.m_iCurrentPlot;
    stream >> value.m_aTurnEndPlots;
    stream >> value.m_szName;
    return stream;
}

// Linux XP2 RVA 0x2966e00
OStream& operator<<(OStream& stream, const GameCore::Game::Climate::OneOff& value) {
    stream << CurrentVersion;
    stream << value.m_eEventType;
    EnumToStream(stream, value.m_eSeverity);
    stream << value.m_iStartTurn;
    stream << value.m_iStartPlot;
    stream << value.m_szName;
    stream << value.m_vPlots;
    return stream;
}

// Linux XP2 RVA 0x2966d70
IStream& operator>>(IStream& stream, GameCore::Game::Climate::OneOff& value) {
    int version;
    stream >> version;
    stream >> value.m_eEventType;
    EnumFromStream(stream, value.m_eSeverity);
    stream >> value.m_iStartTurn;
    ReadVersioned(stream, value.m_iStartPlot, version, 26, -1);
    stream >> value.m_szName;
    stream >> value.m_vPlots;
    return stream;
}

// Linux XP2 RVA 0x2966f40
OStream& operator<<(OStream& stream, const GameCore::Game::Climate::ResourceConsumed& value) {
    stream << CurrentVersion;
    EnumToStream(stream, value.m_ePlayer);
    stream << value.m_eResource;
    stream << value.m_xAmount;
    stream << value.m_xLastTurnAmount;
    stream << value.m_xRawAmount;
    stream << value.m_xRawLastTurnAmount;
    return stream;
}

// Linux XP2 RVA 0x2966fb0
IStream& operator>>(IStream& stream, GameCore::Game::Climate::ResourceConsumed& value) {
    int version;
    stream >> version;
    EnumFromStream(stream, value.m_ePlayer);
    if (version >= 16) stream >> value.m_eResource;
    else EnumFromStream(stream, value.m_eResource);
    if (version >= 23) {
        stream >> value.m_xAmount;
    } else {
        int amount;
        stream >> amount;
        value.m_xAmount = amount;
    }
    if (version >= 23) {
        stream >> value.m_xLastTurnAmount;
    } else if (version < 19) {
        value.m_xLastTurnAmount = 0;
    } else {
        int lastAmount;
        stream >> lastAmount;
        value.m_xLastTurnAmount = lastAmount;
    }
    if (version >= 28) {
        stream >> value.m_xRawAmount;
        stream >> value.m_xRawLastTurnAmount;
    } else {
        value.m_xRawAmount = value.m_xAmount;
        value.m_xRawLastTurnAmount = value.m_xLastTurnAmount;
    }
    return stream;
}

// Linux XP2 RVA 0x29670c0
OStream& operator<<(OStream& stream, const GameCore::Game::Climate::CarbonSequestered& value) {
    stream << CurrentVersion;
    EnumToStream(stream, value.m_ePlayer);
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2967100
IStream& operator>>(IStream& stream, GameCore::Game::Climate::CarbonSequestered& value) {
    int version;
    stream >> version;
    EnumFromStream(stream, value.m_ePlayer);
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2967140
OStream& operator<<(OStream& saveTo, const GameCore::Game::Climate::Manager& readFrom) {
    saveTo << CurrentVersion;
    saveTo << readFrom.GetValues().m_aResourcesExpended;
    saveTo << readFrom.GetValues().m_aCO2ByUsageType;
    saveTo << readFrom.GetValues().m_aCarbonSequestered;
    saveTo << readFrom.GetValues().m_iClimateChangeForLastSeaLevelEvent;
    saveTo << readFrom.GetValues().m_iSeverityForLastSeaLevelEvent;
    saveTo << readFrom.GetValues().m_iTilesFlooded;
    saveTo << readFrom.GetValues().m_iTilesSubmerged;
    saveTo << readFrom.GetValues().m_iTotalForestedTiles;
    saveTo << readFrom.GetValues().m_iTurnFirstResourceConsumed;
    saveTo << readFrom.GetValues().m_iCumulativeDeforestationPoints;
    saveTo << readFrom.GetValues().m_iCO2FootprintModifier;
    saveTo << readFrom.GetValues().m_eDeforestationType;
    saveTo << readFrom.GetValues().m_iNextIceLossTurns;
    saveTo << readFrom.GetValues().m_iNextSeaLevelRiseTurns;
    saveTo << readFrom.GetValues().m_bHaltFloodFertility;
    saveTo << readFrom.GetValues().m_bHaltStormFertility;
    saveTo << readFrom.GetValues().m_iFertilityRemovalChance;
    saveTo << readFrom.GetValues().m_aThisTurnCO2Footprint;
    saveTo << readFrom.GetValues().m_aLastTurnCO2Footprint;
    saveTo << readFrom.GetValues().m_iLastTurnWorstCO2Footprint;
    saveTo << readFrom.GetValues().m_iLastTurnAverageCO2Footprint;
    saveTo << readFrom.GetValues().m_aStorms;
    saveTo << readFrom.GetValues().m_aDroughts;
    saveTo << readFrom.GetValues().m_aOneOffs;
    return saveTo;
}

// Linux XP2 RVA 0x2967380
IStream& operator>>(IStream& loadFrom, GameCore::Game::Climate::Manager& writeTo) {
    int iVersion;
    loadFrom >> iVersion;
    ReadVersioned(loadFrom, writeTo.EditValues().m_aResourcesExpended, iVersion, 2,
                  writeTo.EditValues().m_aResourcesExpended);
    ReadVersioned(loadFrom, writeTo.EditValues().m_aCO2ByUsageType, iVersion, 22,
                  writeTo.EditValues().m_aCO2ByUsageType);
    ReadVersioned(loadFrom, writeTo.EditValues().m_aCarbonSequestered, iVersion, 8,
                  writeTo.EditValues().m_aCarbonSequestered);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iClimateChangeForLastSeaLevelEvent, iVersion,
                  3, -1);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iSeverityForLastSeaLevelEvent, iVersion, 4, 0);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iTilesFlooded, iVersion, 9, 0);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iTilesSubmerged, iVersion, 9, 0);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iTotalForestedTiles, iVersion, 11, -1);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iTurnFirstResourceConsumed, iVersion, 11, -1);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iCumulativeDeforestationPoints, iVersion, 11, 0);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iCO2FootprintModifier, iVersion, 11, 0);
    if (iVersion >= 12) {
        loadFrom >> writeTo.EditValues().m_eDeforestationType;
    } else {
        writeTo.EditValues().m_eDeforestationType =
            static_cast<GameCore::DeforestationTypes>(-1);
    }
    ReadVersioned(loadFrom, writeTo.EditValues().m_iNextIceLossTurns, iVersion, 17, -1);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iNextSeaLevelRiseTurns, iVersion, 17, -1);
    ReadVersioned(loadFrom, writeTo.EditValues().m_bHaltFloodFertility, iVersion, 20, false);
    ReadVersioned(loadFrom, writeTo.EditValues().m_bHaltStormFertility, iVersion, 20, false);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iFertilityRemovalChance, iVersion, 21, 0);
    ReadVersioned(loadFrom, writeTo.EditValues().m_aThisTurnCO2Footprint, iVersion, 13,
                  writeTo.EditValues().m_aThisTurnCO2Footprint);
    ReadVersioned(loadFrom, writeTo.EditValues().m_aLastTurnCO2Footprint, iVersion, 13,
                  writeTo.EditValues().m_aLastTurnCO2Footprint);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iLastTurnWorstCO2Footprint, iVersion, 18, 0);
    ReadVersioned(loadFrom, writeTo.EditValues().m_iLastTurnAverageCO2Footprint, iVersion, 24, 0);
    ReadVersioned(loadFrom, writeTo.EditValues().m_aStorms, iVersion, 5,
                  writeTo.EditValues().m_aStorms);
    ReadVersioned(loadFrom, writeTo.EditValues().m_aDroughts, iVersion, 15,
                  writeTo.EditValues().m_aDroughts);
    if (iVersion == 25 || iVersion == 26) {
        ReadVersioned(loadFrom, writeTo.EditValues().m_aOneOffs, iVersion, 25,
                      writeTo.EditValues().m_aOneOffs);
    }
    ReadVersioned(loadFrom, writeTo.EditValues().m_aOneOffs, iVersion, 25,
                  writeTo.EditValues().m_aOneOffs);
    writeTo.PostUnserialize();
    return loadFrom;
}

} // namespace Serialization

namespace GameCore::Configuration::Map {
extern Data::VariantKey Key_StartingTemperatureAverageValue;
extern Data::VariantKey Key_MapTemperatureType;
}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2967d70
ClimateData::ClimateData(FAutoArchive & kParentArchive)
    : m_aResourcesExpended(AutoVariableString("m_aResourcesExpended"), kParentArchive),
      m_aCO2ByUsageType(AutoVariableString("m_aCO2ByUsageType"), kParentArchive),
      m_aCarbonSequestered(AutoVariableString("m_aCarbonSequestered"), kParentArchive),
      m_iClimateChangeForLastSeaLevelEvent(AutoVariableString("m_iClimateChangeForLastSeaLevelEvent"), kParentArchive),
      m_iSeverityForLastSeaLevelEvent(AutoVariableString("m_iSeverityForLastSeaLevelEvent"), kParentArchive),
      m_iTilesFlooded(AutoVariableString("m_iTilesFlooded"), kParentArchive),
      m_iTilesSubmerged(AutoVariableString("m_iTilesSubmerged"), kParentArchive),
      m_iTotalForestedTiles(AutoVariableString("m_iTotalForestedTiles"), kParentArchive),
      m_iTurnFirstResourceConsumed(AutoVariableString("m_iTurnFirstResourceConsumed"), kParentArchive),
      m_iCumulativeDeforestationPoints(AutoVariableString("m_iCumulativeDeforestationPoints"), kParentArchive),
      m_iCO2FootprintModifier(AutoVariableString("m_iCO2FootprintModifier"), kParentArchive),
      m_eDeforestationType(AutoVariableString("m_eDeforestationType"), kParentArchive),
      m_iNextIceLossTurns(AutoVariableString("m_iNextIceLossTurns"), kParentArchive),
      m_iNextSeaLevelRiseTurns(AutoVariableString("m_iNextSeaLevelRiseTurns"), kParentArchive),
      m_bHaltFloodFertility(AutoVariableString("m_bHaltFloodFertility"), kParentArchive),
      m_bHaltStormFertility(AutoVariableString("m_bHaltStormFertility"), kParentArchive),
      m_iFertilityRemovalChance(AutoVariableString("m_iFertilityRemovalChance"), kParentArchive),
      m_aThisTurnCO2Footprint(AutoVariableString("m_aThisTurnCO2Footprint"), kParentArchive),
      m_aLastTurnCO2Footprint(AutoVariableString("m_aLastTurnCO2Footprint"), kParentArchive),
      m_iLastTurnWorstCO2Footprint(AutoVariableString("m_iLastTurnWorstCO2Footprint"), kParentArchive),
      m_iLastTurnAverageCO2Footprint(AutoVariableString("m_iLastTurnAverageCO2Footprint"), kParentArchive),
      m_aStorms(AutoVariableString("m_aStorms"), kParentArchive),
      m_aDroughts(AutoVariableString("m_aDroughts"), kParentArchive),
      m_aOneOffs(AutoVariableString("m_aOneOffs"), kParentArchive) {}

// Linux XP2 RVA 0x29686e0
void ClimateData::Initialize() {
    m_aResourcesExpended.edit().clear();
    m_aCarbonSequestered.edit().clear();
    m_iClimateChangeForLastSeaLevelEvent = -1;
    m_iSeverityForLastSeaLevelEvent = 0;
    m_iTilesFlooded = 0;
    m_iTilesSubmerged = 0;
    m_iTotalForestedTiles = -1;
    m_iTurnFirstResourceConsumed = -1;
    m_iCumulativeDeforestationPoints = 0;
    m_iCO2FootprintModifier = 0;
    m_eDeforestationType = static_cast<GameCore::DeforestationTypes>(-1);
    m_iNextIceLossTurns = -1;
    m_iNextSeaLevelRiseTurns = -1;
    m_bHaltFloodFertility = false;
    m_bHaltStormFertility = false;
    m_iFertilityRemovalChance = 0;
    m_aThisTurnCO2Footprint.edit().clear();
    m_aThisTurnCO2Footprint.edit().resize(64, 0);
    auto&& r_ = m_aLastTurnCO2Footprint.edit();
    r_.clear();
    r_.resize(64, 0);
    m_iLastTurnWorstCO2Footprint = 0;
    m_iLastTurnAverageCO2Footprint = 0;
    m_aStorms.edit().clear();
    m_aDroughts.edit().clear();
    m_aOneOffs.edit().clear();
    InitializeLists();
}

// Linux XP2 RVA 0x2968950
void ClimateData::InitializeLists() {
    m_aActiveStorms.clear();
    uint uiID = 0;
    for (const GameCore::Game::Climate::Storm & kStorm : m_aStorms.get()) {
        if (kStorm.m_bActive) m_aActiveStorms.push_back(GameCore::StormID(uiID));
        ++uiID;
    }

    m_aActiveDroughts.clear();
    uiID = 0;
    for (const GameCore::Game::Climate::Drought & kDrought : m_aDroughts.get()) {
        if (kDrought.m_bActive) m_aActiveDroughts.push_back(GameCore::DroughtID(uiID));
        ++uiID;
    }

    m_aActiveOneOffs.clear();
    uiID = 0;
    for (const GameCore::Game::Climate::OneOff & kEvent : m_aOneOffs.get()) {
        const auto * pEventDef = GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(kEvent.m_eEventType));
        if (pEventDef && pEventDef->GetDuration() + kEvent.m_iStartTurn > (GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() + 1))
            m_aActiveOneOffs.push_back(GameCore::OneOffID(uiID));
        ++uiID;
    }
    auto & aCO2ByUsageType = m_aCO2ByUsageType.edit();
    const int iZero = 0;
    aCO2ByUsageType.assign(static_cast<uint>(4), iZero);
}

// Linux XP2 RVA 0x2968d10
GameCore::FixedPoint ClimateData::GetCurrentAverageTemperature() const {
    GameCore::FixedPoint xStartingTemperatureAverage(8.5f);
    const auto & kConfiguration = GameCore::Configuration::Game::GetInstance();
    const Data::TypedVariantMap & kMapConfigValues = kConfiguration.GetMapConfiguration().GetValues();
    const Data::TypedVariant * pkValue = kMapConfigValues.FindVariant(GameCore::Configuration::Map::Key_StartingTemperatureAverageValue);
    if (pkValue) {
        xStartingTemperatureAverage = static_cast<float>(*pkValue);
    } else {
        pkValue = kMapConfigValues.FindVariant(GameCore::Configuration::Map::Key_MapTemperatureType);
        if (pkValue) {
            const uint uiMapTemperatureType = static_cast<uint>(*pkValue);
            const auto & pMapTemperatures = GameCore::Definitions::GetMapTemperatureDefinitions();
            const auto * pTemperature = pMapTemperatures.Find(uiMapTemperatureType);
            if (pTemperature && pTemperature->GetAverageStartingTemperature().IsValid())
                xStartingTemperatureAverage = pTemperature->GetAverageStartingTemperature().Get();
        }
    }
    GameCore::FixedPoint xCurrentAverageTemperature = xStartingTemperatureAverage + GameCore::FixedPoint(GetTemperatureChange());
    return xCurrentAverageTemperature;
}

// Linux XP2 RVA 0x2968e30
int ClimateData::GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const {
    int64 iPlayerCO2Footprint = 0;
    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
    for (GameCore::Definition::Resource * const & resource : kResources) {
        const auto & kResourceConsumptions = GameCore::Definitions::GetResource_ConsumptionDefinitions();
        const auto * const & resourceConsumption = kResourceConsumptions.Find(resource->GetTypeHash());
        if (resourceConsumption) {
            const int64 iConsumption = GetPlayerResourceConsumption(ePlayer, static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), bLastTurn);
            const int64 iPowerCreated = static_cast<int64>(resourceConsumption->GetPowerProvided()) * iConsumption;
            if (iPowerCreated > 0)
                iPlayerCO2Footprint += iPowerCreated * resourceConsumption->GetCO2perkWh();
        }
    }
    const auto & kConfiguration = *GameCore::Context::Globals::GetConfiguration();
    const GameCore::GameSpeedTypes eCurrentSpeed = kConfiguration.GetGameSpeedType();
    const uint uiIndex = static_cast<uint>(GameCore::Types::GetIndex(eCurrentSpeed));
    const auto & kSpeeds = GameCore::Definitions::GetGameSpeedDefinitions();
    const int64 iMultiplier = kSpeeds.At(uiIndex)->GetCostMultiplier();
    if (0 < iMultiplier) iPlayerCO2Footprint = (iPlayerCO2Footprint / iMultiplier) * 100;
    iPlayerCO2Footprint -= GetPlayerCarbonSequestered(ePlayer);
    if (iPlayerCO2Footprint <= INT64_C(2147483647999)) return static_cast<int>(iPlayerCO2Footprint / 1000);
    return 2147483647;
}

// Linux XP2 RVA 0x29690e0
int ClimateData::GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    int64 iPlayerCO2Footprint = 0;
    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
    const auto & kResourceConsumptions = GameCore::Definitions::GetResource_ConsumptionDefinitions();
    const auto * pResource = kResources.Find(static_cast<uint>(eResource));
    if (pResource) {
        const auto * pResourceConsumption = kResourceConsumptions.Find(pResource->GetResourceTypeHash());
        if (pResourceConsumption) {
            const int64 iConsumption = GetPlayerResourceConsumption(ePlayer, eResource, bLastTurn);
            const int64 iPowerCreated = static_cast<int64>(pResourceConsumption->GetPowerProvided()) * iConsumption;
            if (iPowerCreated > 0)
                iPlayerCO2Footprint = iPowerCreated * pResourceConsumption->GetCO2perkWh();
        }
    }
    const auto & kConfiguration = *GameCore::Context::Globals::GetConfiguration();
    const GameCore::GameSpeedTypes eCurrentSpeed = kConfiguration.GetGameSpeedType();
    const uint uiIndex = static_cast<uint>(GameCore::Types::GetIndex(eCurrentSpeed));
    const auto & kSpeeds = GameCore::Definitions::GetGameSpeedDefinitions();
    const int64 iMultiplier = kSpeeds.At(uiIndex)->GetCostMultiplier();
    if (iMultiplier > 0) iPlayerCO2Footprint = (iPlayerCO2Footprint / iMultiplier) * 100;
    if (iPlayerCO2Footprint <= INT64_C(2147483647999)) {
        return static_cast<int>(iPlayerCO2Footprint / 1000);
    }
    return 2147483647;
}

// Linux XP2 RVA 0x29692e0
GameCore::RandomEventTypes ClimateData::GetActiveStormTypeAtPlot(int iPlotIndex) const {
    GameCore::Game::Climate::PlotIndexVector kPlots;
    for (const GameCore::StormID kStormID : m_aActiveStorms) {
        const GameCore::Game::Climate::Storm * pkStorm = GetStormByID(kStormID);
        if (pkStorm) {
            GetStormPlots(*pkStorm, kPlots);
            if (eastl::find(kPlots.begin(), kPlots.end(), iPlotIndex) != kPlots.end())
                return pkStorm->m_eStormType;
        }
    }
    return static_cast<GameCore::RandomEventTypes>(-1);
}

// Linux XP2 RVA 0x2969640
const GameCore::Game::Climate::Storm * ClimateData::GetActiveStormAtPlot(int iPlotIndex) const {
    GameCore::Game::Climate::PlotIndexVector kPlots;
    for (const GameCore::StormID kStormID : m_aActiveStorms) {
        const GameCore::Game::Climate::Storm * pkStorm = GetStormByID(kStormID);
        if (pkStorm) {
            GetStormPlots(*pkStorm, kPlots);
            if (eastl::find(kPlots.begin(), kPlots.end(), iPlotIndex) != kPlots.end())
                return pkStorm;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2969760
GameCore::StormID ClimateData::GetActiveStormIDAtPlot(int iPlotIndex) const {
    GameCore::Game::Climate::PlotIndexVector kPlots;
    for (const GameCore::StormID kStormID : m_aActiveStorms) {
        const GameCore::Game::Climate::Storm * pkStorm = GetStormByID(kStormID);
        if (pkStorm) {
            GetStormPlots(*pkStorm, kPlots);
            if (eastl::find(kPlots.begin(), kPlots.end(), iPlotIndex) != kPlots.end())
                return kStormID;
        }
    }
    return GameCore::StormID();
}

// Linux XP2 RVA 0x2969a50
int ClimateData::GetPreviousStormDistanceFromPlot(int iPlotIndex) const {
    int iReturnValue = INT_MAX;
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    for (const GameCore::Game::Climate::Storm & kStorm : m_aStorms.get()) {
        const int iCurrentIndex = kStorm.GetTurnEndPlot();
        if (iCurrentIndex >= 0) {
            const int iDistance = pkMap->GetPlotDistance(iPlotIndex, iCurrentIndex);
            if (iDistance < iReturnValue) iReturnValue = iDistance;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2969450
uint ClimateData::GetStormPlots(const GameCore::Game::Climate::Storm & kStorm, GameCore::Game::Climate::PlotIndexVector & aReturnValue) const {
    aReturnValue.clear();
    const auto & kRandomEventDefinitions = GameCore::Definitions::GetRandomEventDefinitions();
    if (kStorm.m_bActive) {
        const int iCurrentPlot = kStorm.m_iCurrentPlot;
        if (iCurrentPlot >= 0) {
            const auto * pCurrentPlot = GameCore::Context::Globals::GetMap()->GetPlot(iCurrentPlot);
            const GameCore::PlotCoord kLocation = pCurrentPlot->GetLocation();
            aReturnValue.push_back(iCurrentPlot);

            const auto * pRandomEvent = kRandomEventDefinitions.Find(static_cast<uint32>(kStorm.m_eStormType));
            if (pRandomEvent) {
                const int iHexes = pRandomEvent->GetHexes();
                if (iHexes > 1) {
                    if (iHexes == 3) {
                        const auto * pPlot = GameCore::Context::Globals::GetMap()->GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(0));
                        if (pPlot) aReturnValue.push_back(pPlot->GetIndex());

                        pPlot = GameCore::Context::Globals::GetMap()->GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(5));
                        if (pPlot) aReturnValue.push_back(pPlot->GetIndex());
                    } else if (iHexes == 7) {
                        for (int iDirection = 0; iDirection < 6; ++iDirection) {
                            const auto * pPlot = GameCore::Context::Globals::GetMap()->GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(iDirection));
                            if (pPlot) aReturnValue.push_back(pPlot->GetIndex());
                        }
                    } else if (iHexes == 19) {
                        for (uint iDX = -2; iDX < 3; ++iDX) {
                            for (int iDY = -2; iDY < 3; ++iDY) {
                                const auto * pPlot = GameCore::Context::Globals::GetMap()->GetPlotFromDeltaWithRangeCheck(kLocation, iDX, iDY, 2);
                                if (pPlot) aReturnValue.push_back(pPlot->GetIndex());
                            }
                        }
                    }
                }
            }
        }
    }
    return aReturnValue.size();
}

// Linux XP2 RVA 0x2969b20
bool ClimateData::IsStormRevealed(const GameCore::Game::Climate::Storm & kStorm, GameCore::PlayerTypes ePlayer) const {
    const auto & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    GameCore::Game::Climate::PlotIndexVector aPlots;
    GetStormPlots(kStorm, aPlots);
    bool bRevealed = false;
    auto it = aPlots.begin();
    const auto end = aPlots.end();
    if (it != end) {
        do {
            const int iPlot = *it;
            bRevealed = kPlayer.GetVisibility().IsRevealed(static_cast<uint>(iPlot));
            ++it;
        } while (it != end && !bRevealed);
    }
    return bRevealed;
}

// Linux XP2 RVA 0x2969ad0
uint ClimateData::GetStormPlots(const GameCore::StormID kID, GameCore::Game::Climate::PlotIndexVector & aReturnValue) const {
    const GameCore::Game::Climate::Storm * pkStorm = GetStormByID(kID);
    if (pkStorm) return GetStormPlots(*pkStorm, aReturnValue);
    aReturnValue.clear();
    return 0;
}

// Linux XP2 RVA 0x2969be0
bool ClimateData::IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const {
    bool bReturnValue = false;
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    GameCore::Game::Climate::PlotIndexVector kPlots;
    GetStormPlots(kID, kPlots);
    auto it = kPlots.begin();
    const auto end = kPlots.end();
    if (it != end) {
        do {
            const int iPlotIndex = *it;
            bReturnValue = kPlayer.GetVisibility().IsRevealed(static_cast<uint>(iPlotIndex));
            ++it;
        } while (it != end && !bReturnValue);
    }
    return bReturnValue;
}

// Linux XP2 RVA 0x2969cb0
bool ClimateData::HasHexSufferedStorm(int iPlotIndex) const {
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    (void)pkMap;
    for (const GameCore::Game::Climate::Storm & kStorm : m_aStorms.get()) {
        if (eastl::find(kStorm.m_aPlotsAffected.begin(), kStorm.m_aPlotsAffected.end(), iPlotIndex) != kStorm.m_aPlotsAffected.end())
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2969e40
GameCore::RandomEventTypes ClimateData::GetActiveDroughtTypeAtPlot(int iPlotIndex) const {
    GameCore::Game::Climate::PlotIndexVector kPlots;
    for (const GameCore::DroughtID kDroughtID : m_aActiveDroughts) {
        const GameCore::Game::Climate::Drought * pkDrought = GetDroughtByID(kDroughtID);
        if (pkDrought && pkDrought->IsActive()) {
            GetDroughtPlots(*pkDrought, kPlots);
            if (eastl::find(kPlots.begin(), kPlots.end(), iPlotIndex) != kPlots.end())
                return pkDrought->m_eDroughtType;
        }
    }
    return static_cast<GameCore::RandomEventTypes>(-1);
}

// Linux XP2 RVA 0x2969fc0
uint ClimateData::GetDroughtPlots(const GameCore::Game::Climate::Drought & kDrought, GameCore::Game::Climate::PlotIndexVector & aReturnValue) const {
    aReturnValue.clear();
    aReturnValue = kDrought.m_aTurnEndPlots;
    return aReturnValue.size();
}

// Linux XP2 RVA 0x2969ff0
const GameCore::Game::Climate::Drought * ClimateData::GetActiveDroughtAtPlot(int iPlotIndex) const {
    GameCore::Game::Climate::PlotIndexVector kPlots;
    for (const GameCore::DroughtID kDroughtID : m_aActiveDroughts) {
        const GameCore::Game::Climate::Drought * pkDrought = GetDroughtByID(kDroughtID);
        if (pkDrought && pkDrought->IsActive()) {
            GetDroughtPlots(*pkDrought, kPlots);
            if (eastl::find(kPlots.begin(), kPlots.end(), iPlotIndex) != kPlots.end()) return pkDrought;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x296a120
GameCore::DroughtID ClimateData::GetActiveDroughtIDAtPlot(int iPlotIndex) const {
    GameCore::Game::Climate::PlotIndexVector kPlots;
    for (const GameCore::DroughtID kDroughtID : m_aActiveDroughts) {
        const GameCore::Game::Climate::Drought * pkDrought = GetDroughtByID(kDroughtID);
        if (pkDrought && pkDrought->IsActive()) {
            GetDroughtPlots(*pkDrought, kPlots);
            if (eastl::find(kPlots.begin(), kPlots.end(), iPlotIndex) != kPlots.end()) return kDroughtID;
        }
    }
    return GameCore::DroughtID();
}

// Linux XP2 RVA 0x296a420
int ClimateData::GetPreviousDroughtDistanceFromPlot(int iPlotIndex) const {
    int iReturnValue = INT_MAX;
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    for (const GameCore::Game::Climate::Drought & kDrought : m_aDroughts.get()) {
        const int iCurrentIndex = kDrought.GetTurnEndPlot();
        if (iCurrentIndex >= 0) {
            const int iDistance = pkMap->GetPlotDistance(iPlotIndex, iCurrentIndex);
            if (iDistance < iReturnValue) iReturnValue = iDistance;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x296a530
bool ClimateData::IsDroughtRevealed(const GameCore::Game::Climate::Drought & kDrought, GameCore::PlayerTypes ePlayer) const {
    if (kDrought.IsActive()) {
        const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
        GameCore::Game::Climate::PlotIndexVector kPlots;
        GetDroughtPlots(kDrought, kPlots);
        for (int iPlotIndex : kPlots)
            if (kPlayer.GetVisibility().IsRevealed(static_cast<uint>(iPlotIndex))) return true;
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x296a810
uint ClimateData::GetOneOffPlots(const GameCore::OneOffID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    const GameCore::Game::Climate::OneOff * pOneOff = GetOneOffByID(kID);
    if (pOneOff) return GetOneOffPlots(*pOneOff, kPlots);
    kPlots.clear();
    return 0;
}

// Linux XP2 RVA 0x296a860
uint ClimateData::GetOneOffPlots(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    kPlots.clear();
    kPlots = kOneOff.GetPlots();
    return kPlots.size();
}

// Linux XP2 RVA 0x2968b20
int ClimateData::GetClimateChangeFromRealism() const {
    const auto realism = RandomEvents::Get().GetRealism();
    const auto* row = Definitions::GetRealismSettingDefinitions().At(static_cast<unsigned>(realism));
    return row ? row->GetClimateChangePoints() : 0;
}

// Linux XP2 RVA 0x2968b60
int ClimateData::GetClimateChangeFromTemperature() const {
    return FixedPointT<8>(GetTemperatureChange() * 2.0f).AsInt();
}

// Linux XP2 RVA 0x2968b90
float ClimateData::GetTemperatureChange() const {
    const auto* map = Context::Globals::GetMap();
    if (!map) return 0.0f;
    const auto* size = Definitions::GetMapDefinitions().At(static_cast<unsigned>(map->GetMapSize()));
    if (!size) return 0.0f;
    const auto* row = Definitions::GetMap_XP2Definitions().Find(size->GetMapSizeTypeHash());
    if (!row) return 0.0f;
    const int perDegree = row->GetCO2For1DegreeTempRise();
    if (perDegree < 1000) return 0.0f;
    const float divisor = static_cast<float>(perDegree / 1000);
    const float footprint = static_cast<float>(GetTotalCO2Footprint());
    return footprint / divisor;
}

// Linux XP2 RVA 0x2968c50
int ClimateData::GetTotalCO2Footprint() const {
    std::int64_t total = 0;
    for (const auto* player : Player::Manager::GetInstance().GetWasEverAliveMajors())
        total += GetPlayerCO2Footprint(player->GetID(), false);
    const int percent = static_cast<int>(GetCO2FootprintModifier() + 100u);
    const auto product = static_cast<std::int64_t>(static_cast<std::uint64_t>(total) * percent);
    constexpr int maximum = std::numeric_limits<int>::max();
    if (product <= static_cast<std::int64_t>(maximum) * 100 + 99) return static_cast<int>(product / 100);
    return maximum;
}

// Linux XP2 RVA 0x296a6e0
bool ClimateData::IsDroughtRelatedImprovement(RandomEventTypes event, ImprovementTypes improvement) const {
    auto&& v_ = Definitions::GetRandomEventDefinitions();
    const auto* row = v_.Find(static_cast<unsigned>(event));
    if (row) {
        for (const auto* entry : row->GetPillagedImprovementCollection()) {
            const auto* definition = Definitions::GetImprovementDefinitions().Find(entry->GetImprovementType());
            if (definition->GetCollectionIndex() == static_cast<unsigned>(improvement)) return true;
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2968b00
int ClimateData::GetClimateChangeLevel() const {
    return GetClimateChangeFromRealism() + GetClimateChangeFromTemperature();
}

// Linux XP2 RVA 0x2968f90
int ClimateData::GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    for (const auto& item : m_aResourcesExpended.get()) {
        if (item.m_ePlayer == ePlayer && item.m_eResource == eResource) {
            if (!bLastTurn) return item.m_xAmount.AsInt();
            else return item.m_xLastTurnAmount.AsInt();
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2969060
int ClimateData::GetPlayerRawResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    for (const auto& item : m_aResourcesExpended.get()) {
        if (item.m_ePlayer == ePlayer && item.m_eResource == eResource) {
            if (!bLastTurn) return item.m_xRawAmount.AsInt();
            else return item.m_xRawLastTurnAmount.AsInt();
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2969010
int ClimateData::GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const {
    for (const auto& item : m_aCarbonSequestered.get())
        if (item.m_ePlayer == ePlayer) return item.m_iAmount;
    return 0;
}

// Linux XP2 RVA 0x2969880
int ClimateData::GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (const auto& site : m_aStorms.get())
        if (site.m_eStormType == eEvent && site.m_eSeverity == eSeverity) ++count;
    return count;
}

// Linux XP2 RVA 0x29698e0
int ClimateData::GetNumStorms() const {
    return static_cast<int>(m_aStorms.get().size());
}

// Linux XP2 RVA 0x29698f0
int ClimateData::GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (auto id : m_aActiveStorms) {
        const auto* site = GetStormByID(id);
        if (site && site->m_eStormType == eEvent && site->m_eSeverity == eSeverity) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x29699a0
int ClimateData::GetNumActiveStorms() const {
    return static_cast<int>(m_aActiveStorms.size());
}

// Linux XP2 RVA 0x29699b0
const GameCore::Game::Climate::Storm * ClimateData::GetStormByIndex(int iStormIndex) const {
    if (iStormIndex < 0 || iStormIndex >= static_cast<int>(m_aStorms.get().size())) return nullptr;
    return &m_aStorms.get()[iStormIndex];
}

// Linux XP2 RVA 0x29699f0
const GameCore::Game::Climate::Storm * ClimateData::GetActiveStormByIndex(int iStormIndex) const {
    if (static_cast<uint>(iStormIndex) < m_aActiveStorms.size()) return GetStormByID(m_aActiveStorms[iStormIndex]);
    return nullptr;
}

// Linux XP2 RVA 0x2969400
const GameCore::Game::Climate::Storm * ClimateData::GetStormByID(const GameCore::StormID kID) const {
    // XP2 calls GetID() once before the bounds check.
    static_cast<void>(kID.GetID());
    if (kID.GetID() < m_aStorms.get().size()) return &m_aStorms.get()[kID.GetID()];
    return nullptr;
}

// Linux XP2 RVA 0x29691f0
bool ClimateData::HaveActiveStorm() const {
    return m_aActiveStorms.size() != 0;
}

// Linux XP2 RVA 0x2969210
GameCore::StormID ClimateData::GetFirstActiveStorm() const {
    if (HaveActiveStorm()) return m_aActiveStorms[0];
    return StormID();
}

// Linux XP2 RVA 0x2969260
GameCore::StormID ClimateData::GetNextActiveStorm(const GameCore::StormID kID) const {
    for (auto it = m_aActiveStorms.begin(); it != m_aActiveStorms.end(); ++it) {
        if (*it == kID) {
            if (++it != m_aActiveStorms.end()) return *it;
            break;
        }
    }
    return StormID();
}

// Linux XP2 RVA 0x296a250
int ClimateData::GetNumDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (const auto& site : m_aDroughts.get())
        if (site.m_eDroughtType == eEvent && site.m_eSeverity == eSeverity) ++count;
    return count;
}

// Linux XP2 RVA 0x296a2b0
int ClimateData::GetNumDroughts() const {
    return static_cast<int>(m_aDroughts.get().size());
}

// Linux XP2 RVA 0x296a2c0
int ClimateData::GetNumActiveDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (auto id : m_aActiveDroughts) {
        const auto* site = GetDroughtByID(id);
        if (site && site->m_eDroughtType == eEvent && site->m_eSeverity == eSeverity) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x296a370
int ClimateData::GetNumActiveDroughts() const {
    return static_cast<int>(m_aActiveDroughts.size());
}

// Linux XP2 RVA 0x296a3c0
const GameCore::Game::Climate::Drought * ClimateData::GetActiveDroughtByIndex(int iDroughtIndex) const {
    if (static_cast<uint>(iDroughtIndex) < m_aActiveDroughts.size()) return GetDroughtByID(m_aActiveDroughts[iDroughtIndex]);
    return nullptr;
}

// Linux XP2 RVA 0x2969f70
const GameCore::Game::Climate::Drought * ClimateData::GetDroughtByID(const GameCore::DroughtID kID) const {
    // XP2 calls GetID() once before the bounds check.
    static_cast<void>(kID.GetID());
    if (kID.GetID() < m_aDroughts.get().size()) return &m_aDroughts.get()[kID.GetID()];
    return nullptr;
}

// Linux XP2 RVA 0x296a4a0
uint ClimateData::GetDroughtPlots(const GameCore::DroughtID kID, GameCore::Game::Climate::PlotIndexVector & aReturnValue) const {
    if (const auto* drought = GetDroughtByID(kID)) return GetDroughtPlots(*drought, aReturnValue);
    aReturnValue.clear();
    return 0;
}

// Linux XP2 RVA 0x296a7c0
const GameCore::Game::Climate::OneOff * ClimateData::GetOneOffByID(const GameCore::OneOffID kID) const {
    // XP2 calls GetID() once before the bounds check.
    static_cast<void>(kID.GetID());
    if (kID.GetID() < m_aOneOffs.get().size()) return &m_aOneOffs.get()[kID.GetID()];
    return nullptr;
}

} // namespace GameCore::Game::Climate

// Linux XP2 RVA 0x29729a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::ResourceConsumed & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x29729f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::CarbonSequestered & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game::Climate {
ClimateData::ClimateData() {}
}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x296aad0
void ClimateDataHandler::SetStormInactive(const GameCore::StormID kID) {
    if (GameCore::Game::Climate::Storm * pStorm = EditStormByID(kID))
        pStorm->m_bActive = false;

    for (auto it = m_aActiveStorms.begin(); it != m_aActiveStorms.end(); ++it) {
        if (*it == kID) {
            m_aActiveStorms.erase(it);
            break;
        }
    }
}

// Linux XP2 RVA 0x296acb0
void ClimateDataHandler::SetDroughtInactive(const GameCore::DroughtID kID) {
    if (GameCore::Game::Climate::Drought * pDrought = EditDroughtByID(kID))
        pDrought->m_bActive = false;

    for (auto it = m_aActiveDroughts.begin(); it != m_aActiveDroughts.end(); ++it) {
        if (*it == kID) {
            m_aActiveDroughts.erase(it);
            break;
        }
    }
}

// Linux XP2 RVA 0x296add0
void ClimateDataHandler::SetOneOffInactive(const GameCore::OneOffID kID) {
    if (EditOneOffByID(kID)) {
        for (auto it = m_aActiveOneOffs.begin(); it != m_aActiveOneOffs.end(); ++it) {
            if (*it == kID) {
                m_aActiveOneOffs.erase(it);
                break;
            }
        }
    }
}

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x296af40
Manager * Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Game_Climate.cpp"),
        1571, 51, 0) Manager();
}

// Linux XP2 RVA 0x296afb0
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("Game::Climate"), AutoVariable::GetSyncManager()),
      m_kValues(m_syncArchive) {
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes::NO_PLAYER, 0, Player::ComponentID::GAME_CLIMATE).GetBits());
}

// Linux XP2 RVA 0x296c310
void Manager::ResetPlayerTurnResourceConsumption(GameCore::PlayerTypes ePlayer) {
    auto & resources = EditValues().m_aResourcesExpended.edit();
    for (GameCore::Game::Climate::ResourceConsumed & record : resources) {
        if (record.m_ePlayer == ePlayer) {
            record.m_xLastTurnAmount = 0;
            record.m_xRawLastTurnAmount = 0;
        }
    }
}

// Linux XP2 RVA 0x296be00
void Manager::ConsumeResource(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, int iAmount, GameCore::ResourceUsageType eUsageType) {
    if (iAmount < 0) {
        return;
    }
    const GameCore::Definition::Resource * const pkResourceInfo =
        GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(eResource));
    if (pkResourceInfo == nullptr) {
        return;
    }
    const GameCore::Definition::Resource_Consumption * const pkResourceConsumptionInfo =
        GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetResourceTypeHash());
    if (iAmount == 0 || pkResourceConsumptionInfo == nullptr || pkResourceConsumptionInfo->GetCO2perkWh() <= 0) {
        return;
    }
    if (!GameCore::Context::Globals::GetPlayer(ePlayer).IsMajor()) {
        return;
    }
    GameCore::FixedPoint xAmount(iAmount);
    GameCore::FixedPoint xRawAmount(iAmount);
    if (eUsageType == static_cast<GameCore::ResourceUsageType>(3)) {
        xAmount = (xAmount * GameCore::FixedPoint(
            GameCore::Context::Globals::GetParameters()->CLIMATE_CO2_PERCENT_FROM_UNITS())) / GameCore::FixedPoint(100);
    }
    int iDiscount = GameCore::Context::Globals::GetPlayer(ePlayer).GetCO2GenerationReduction(eUsageType);
    if (iDiscount > 0) {
        xAmount = (xAmount * GameCore::FixedPoint(100 - iDiscount)) / GameCore::FixedPoint(100);
        xRawAmount = (xRawAmount * GameCore::FixedPoint(100 - iDiscount)) / GameCore::FixedPoint(100);
    }
    bool bFoundExisting = false;
    for (GameCore::Game::Climate::ResourceConsumed & kExistingRecord :
         EditValues().m_aResourcesExpended.edit()) {
        if (kExistingRecord.m_ePlayer == ePlayer && kExistingRecord.m_eResource == eResource) {
            kExistingRecord.m_xAmount += xAmount;
            kExistingRecord.m_xRawAmount += xRawAmount;
            kExistingRecord.m_xLastTurnAmount += xAmount;
            kExistingRecord.m_xRawLastTurnAmount += xRawAmount;
            bFoundExisting = true;
            break;
        }
    }
    if (!bFoundExisting) {
        GameCore::Game::Climate::ResourceConsumed kResource;
        kResource.m_ePlayer = ePlayer;
        kResource.m_eResource = eResource;
        kResource.m_xAmount = xAmount;
        kResource.m_xRawAmount = xRawAmount;
        kResource.m_xLastTurnAmount = xAmount;
        kResource.m_xRawLastTurnAmount = xRawAmount;
        m_kValues.EditValues().m_aResourcesExpended.edit().push_back(kResource);
    }
    if (!GameCore::Context::Globals::IsGenerating()) {
        GameCore::Reporting::Event::Send(0x0d7c38a3,
            GameCore::Reporting::Value(0xf06a2af2, static_cast<int>(ePlayer)),
            GameCore::Reporting::Value(0x74c62f28, static_cast<int>(eResource)),
            GameCore::Reporting::Value(0x55762793, iAmount));
    }
    if (static_cast<uint>(eUsageType) > 3) {
        return;
    }
    GameCore::FixedPoint xCO2Footprint(0);
    GameCore::FixedPoint xPowerCreated = xAmount * GameCore::FixedPoint(pkResourceConsumptionInfo->GetPowerProvided());
    if (xPowerCreated > GameCore::FixedPoint(0)) {
        xCO2Footprint = xPowerCreated * GameCore::FixedPoint(pkResourceConsumptionInfo->GetCO2perkWh());
        xCO2Footprint = GameCore::Rules::Economic::Get().AdjustForGameSpeedInverted(xCO2Footprint);
        auto & co2ByUsage = m_kValues.EditValues().m_aCO2ByUsageType.edit();
        co2ByUsage[static_cast<uint>(eUsageType)] += xCO2Footprint.AsInt();
    }
}

// Linux XP2 RVA 0x296c380
void Manager::SequesterCarbon(GameCore::PlayerTypes ePlayer, int iAmount) {
    if (!GameCore::Context::Globals::GetPlayer(ePlayer).IsMajor()) {
        return;
    }
    bool bFoundExisting = false;
    auto & carbonSequestered = EditValues().m_aCarbonSequestered.edit();
    for (GameCore::Game::Climate::CarbonSequestered & kExistingRecord : carbonSequestered) {
        if (kExistingRecord.m_ePlayer == ePlayer) {
            kExistingRecord.m_iAmount += iAmount;
            bFoundExisting = true;
            break;
        }
    }
    if (!bFoundExisting) {
        GameCore::Game::Climate::CarbonSequestered kCarbon;
        kCarbon.m_ePlayer = ePlayer;
        kCarbon.m_iAmount = iAmount;
        m_kValues.EditValues().m_aCarbonSequestered.edit().push_back(kCarbon);
    }
    if (!GameCore::Context::Globals::IsGenerating()) {
        GameCore::Reporting::Value kPlayer(0xf06a2af2, static_cast<int>(ePlayer));
        GameCore::Reporting::Value kAmount(0x55762793, iAmount);
        GameCore::Reporting::Event::Send(0xaef5f54f, kPlayer, kAmount);
    }
}

// Linux XP2 RVA 0x296bc30
int Manager::GetCurrentTurnDeforestationPoints() {
    if (m_kValues.GetValues().m_iTotalForestedTiles.get() <= 0) return 0;
    int iReturnValue = 0;
    int iTotalChoppedTiles = 0;
    int iTotalWoodsPlanted = 0;
    for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetWasEverAlive()) {
        for (GameCore::Player::Instance * pkBarbarianPlayer : GameCore::Player::Manager::GetInstance().GetAliveBarbarians()) {
            if (pkBarbarianPlayer != nullptr) {
                iTotalChoppedTiles += pkBarbarianPlayer->GetStats().GetMetOtherPlayerPlotFeatureRemovedCount(pkPlayer->GetID());
                iTotalWoodsPlanted += pkBarbarianPlayer->GetStats().GetMetOtherPlayerPlacedForestCount(pkPlayer->GetID());
                break;
            }
        }
    }
    int iPercentDeforested = (iTotalChoppedTiles - iTotalWoodsPlanted) * 100 /
        m_kValues.GetValues().m_iTotalForestedTiles.get();
    const auto & kDeforestDefs = GameCore::Definitions::GetDeforestationLevelDefinitions();
    for (const auto& deforestDef : kDeforestDefs) {
        if (iPercentDeforested < deforestDef->GetMaxDeforestationPercent()) {
            m_kValues.EditValues().m_eDeforestationType =
                static_cast<GameCore::DeforestationTypes>(deforestDef->GetCollectionIndex());
            iReturnValue = deforestDef->GetDeforestationPointsPerTurn();
            return iReturnValue;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x29709d0
int Manager::GetScaledWeightForMap(int iInitialWeight) const {
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    int iGridWidth = pkMap->GetGridWidth();
    int iGridHeight = pkMap->GetGridHeight();
    const GameCore::Definition::Map * pMapSizeInfo = GameCore::Definitions::GetMapDefinitions().Find("MAPSIZE_STANDARD");
    if (pMapSizeInfo != nullptr) {
        int iStandardWidth = pMapSizeInfo->GetGridWidth();
        int iStandardHeight = pMapSizeInfo->GetGridHeight();
        int iHexesStandard = iStandardHeight * iStandardWidth;
        int iHexesThisSize = iGridWidth * iInitialWeight * iGridHeight;
        iInitialWeight = iHexesThisSize / iHexesStandard;
    }
    return iInitialWeight;
}

// Linux XP2 RVA 0x296c600
void Manager::TriggerEvent(GameCore::Game::PossibleEvent & kEvent,
                           GameCore::Game::HistoricalEvent & kThisTurnEvent) {
    GameCore::Game::RandomEvents & kRandEvts = GameCore::Game::RandomEvents::Edit();
    const GameCore::Definition::RandomEvent * const pkEvent =
        GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(kEvent.m_eRandomEvent));

    const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * const pkPlot = pkMap->GetPlot(kEvent.m_iLocationPlotIndex);
    const auto eOperator = static_cast<GameCore::RandomEventEffectOperatorTypes::TypeHash>(
        pkEvent->GetEffectOperatorTypeHash());
    if (eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::SEA_LEVEL) {
        const uint32 uiEventTypeHash = pkEvent->GetTypeHash();
        for (const GameCore::Definition::CoastalLowland * const pkLowland :
             GameCore::Definitions::GetCoastalLowlandDefinitions()) {
            const GameCore::CoastalLowlandTypes eLowland =
                static_cast<GameCore::CoastalLowlandTypes>(pkLowland->GetCollectionIndex());
            if (pkLowland->GetFloodedEventHash() == uiEventTypeHash) {
                GameCore::Map::Terrain::Manager::Edit().FloodCoast(eLowland, kEvent.m_eRandomEvent);
            }
            if (pkLowland->GetSubmergedEventHash() == uiEventTypeHash) {
                GameCore::Map::Terrain::Manager::Edit().SubmergeCoast(eLowland, kEvent.m_eRandomEvent);
            }
        }

        SetClimateChangeForLastSeaLevelEvent(pkEvent->GetClimateChangePoints());
        SetSeverityForLastSeaLevelEvent(pkEvent->GetSeverity());
        m_kValues.EditValues().m_bHaltFloodFertility = pkEvent->IsHaltsFloodFertility();
        m_kValues.EditValues().m_bHaltStormFertility = pkEvent->IsHaltsStormFertility();
        m_kValues.EditValues().m_iFertilityRemovalChance = pkEvent->GetFertilityRemovalChance();
        GameCore::Map::Feature::Manager::Edit().MeltIce(
            static_cast<GameCore::RandomEventTypes>(pkEvent->GetCollectionIndex()));
        GameCore::Game::Instance * const pkGame = GameCore::Context::Globals::GetGame();
        if (pkGame != nullptr) {
            pkGame->GetSignals().OnRandomEventSeaLevel.Dispatch(kEvent.m_eRandomEvent);
        }
        GameCore::Reporting::Event::Send(0x2bea7bcb,
            GameCore::Reporting::Value(0x0b7da8da, pkEvent->GetRandomEventType()),
            GameCore::Reporting::Value(0xa1e5a149, pkEvent->GetRandomEventTypeHash()));
        return;
    }

    if (eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::STORM) {
        int iPlotIndex = kEvent.m_iLocationPlotIndex;
        if (pkPlot == nullptr || !IsTerrainValid(kEvent.m_eRandomEvent, pkPlot->GetTerrainType())) {
            iPlotIndex = ChooseStormStartPlot(kEvent);
        }
        if (iPlotIndex < 0) {
            return;
        }

        GameCore::Game::Climate::Storm kStorm;
        kStorm.m_bActive = true;
        kStorm.m_eStormType = kEvent.m_eRandomEvent;
        kStorm.m_eSeverity = kEvent.m_eSeverity;
        kStorm.m_iStartTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        kStorm.m_iStartPlot = iPlotIndex;
        kStorm.m_iCurrentPlot = iPlotIndex;
        kStorm.m_eCurrentDirection = GetStormDirection(iPlotIndex);
        kStorm.m_aTurnEndPlots.push_back(iPlotIndex);
        kStorm.m_aPlotsAffected.clear();
        kStorm.m_szName = GetStormName(iPlotIndex);

        const uint uiStormID = static_cast<uint>(GetValues().m_aStorms.get().size());
        EditValues().m_aStorms.edit().push_back(kStorm);
        EditValues().m_aActiveStorms.push_back(GameCore::StormID(uiStormID));
        int iTilesDamaged = 0;
        int iPopLost = 0;
        int iFertilityAdded = 0;
        int iUnitsLost = 0;
        ApplyStormEffects(kStorm, 100, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
        SendNotification(kStorm, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);

        kThisTurnEvent.m_iStartPlot = iPlotIndex;
        kThisTurnEvent.m_iCurrentPlot = iPlotIndex;
        kThisTurnEvent.m_eCurrentDirection = kStorm.m_eCurrentDirection;
        kThisTurnEvent.m_iTilesDamaged += iTilesDamaged;
        kThisTurnEvent.m_iPopLost += iPopLost;
        kThisTurnEvent.m_iUnitsLost += iUnitsLost;
        kThisTurnEvent.m_iFertilityAdded += iFertilityAdded;
        kThisTurnEvent.m_szName = kStorm.m_szName;

        if (!GameCore::Context::Globals::IsGenerating()) {
            GameCore::Reporting::Event::Send(0x13b135e4,
                GameCore::Reporting::Value(0x57c6ed, uiStormID),
                GameCore::Reporting::Value(0x8c468e3c, GameCore::Map::GetInstance().GetPlotXY(kStorm.m_iCurrentPlot)),
                GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(
                    GameCore::Context::Globals::GetMap()->GetPlayerVisibility().GetVisibility(
                        GameCore::Context::Globals::GetLocalObserver()).GetRevealedState(kStorm.m_iCurrentPlot))));
            const GameCore::PlotCoord kLocation = pkMap->GetPlot(iPlotIndex)->GetLocation();
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xe869c8ff, static_cast<uint>(kEvent.m_eRandomEvent)),
                GameCore::Reporting::Value(0x8c468e3c, kLocation),
                GameCore::Reporting::Value(0x5a38d38c, pkEvent->GetSeverity()));
        }
        return;
    }

    if (eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::DROUGHT) {
        int iPlotIndex = kEvent.m_iLocationPlotIndex;
        if (pkPlot == nullptr || !IsValidDroughtTile(kEvent.m_eRandomEvent, pkPlot)) {
            iPlotIndex = ChooseDroughtStartPlot(kEvent);
        }
        if (iPlotIndex < 0) {
            return;
        }

        GameCore::Game::Climate::Drought kDrought;
        kDrought.m_bActive = true;
        kDrought.m_eDroughtType = kEvent.m_eRandomEvent;
        kDrought.m_eSeverity = kEvent.m_eSeverity;
        kDrought.m_iStartTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        kDrought.m_iEndTurn = kDrought.m_iStartTurn +
                              GameCore::Rules::Economic::Get().AdjustForGameSpeed(pkEvent->GetDuration());
        kDrought.m_iStartPlot = iPlotIndex;
        kDrought.m_iCurrentPlot = iPlotIndex;
        kDrought.m_szName = GetDroughtName(iPlotIndex);
        kDrought.m_aTurnEndPlots = ComputeDroughtPlots(kDrought);

        const uint uiDroughtID = static_cast<uint>(GetValues().m_aDroughts.get().size());
        EditValues().m_aDroughts.edit().push_back(kDrought);
        EditValues().m_aActiveDroughts.push_back(GameCore::DroughtID(uiDroughtID));
        int iTilesDamaged = 0;
        int iPopLost = 0;
        int iFertilityAdded = 0;
        int iUnitsLost = 0;
        ApplyDroughtEffects(kDrought, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
        SendNotification(kDrought, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);

        kThisTurnEvent.m_iStartPlot = iPlotIndex;
        kThisTurnEvent.m_iCurrentPlot = iPlotIndex;
        kThisTurnEvent.m_eCurrentDirection = static_cast<GameCore::DirectionTypes>(-1);
        kThisTurnEvent.m_iTilesDamaged += iTilesDamaged;
        kThisTurnEvent.m_iPopLost += iPopLost;
        kThisTurnEvent.m_iUnitsLost += iUnitsLost;
        kThisTurnEvent.m_iFertilityAdded += iFertilityAdded;
        kThisTurnEvent.m_szName = kDrought.m_szName;

        if (!GameCore::Context::Globals::IsGenerating()) {
            GameCore::Reporting::Event::Send(0x07f2abd3,
                GameCore::Reporting::Value(0x57c6ed, uiDroughtID),
                GameCore::Reporting::Value(0x8c468e3c, GameCore::Map::GetInstance().GetPlotXY(kDrought.m_iCurrentPlot)),
                GameCore::Reporting::Value(0xd6fcf3e4, static_cast<int>(
                    GameCore::Context::Globals::GetMap()->GetPlayerVisibility().GetVisibility(
                        GameCore::Context::Globals::GetLocalObserver()).GetRevealedState(kDrought.m_iCurrentPlot))));
            const GameCore::PlotCoord kLocation = pkMap->GetPlot(iPlotIndex)->GetLocation();
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xe869c8ff, static_cast<uint>(kEvent.m_eRandomEvent)),
                GameCore::Reporting::Value(0x8c468e3c, kLocation),
                GameCore::Reporting::Value(0x5a38d38c, pkEvent->GetSeverity()));
        }
        return;
    }

    const bool bOneOff =
        eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::ONE_OFF ||
        eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::FIRE ||
        eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::METEOR_SHOWER ||
        eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::COMET_STRIKE ||
        eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::SOLAR_FLARE;
    if (bOneOff) {
        int iPlotIndex = kEvent.m_iLocationPlotIndex;
        if (pkPlot == nullptr || !IsValidOneOffTile(kEvent.m_eRandomEvent, pkPlot)) {
            iPlotIndex = ChooseOneOffStartPlot(kEvent);
        }
        if (iPlotIndex < 0 && !pkEvent->IsGlobal()) {
            return;
        }

        GameCore::Game::Climate::OneOff kOneOff;
        kOneOff.m_eEventType = kEvent.m_eRandomEvent;
        kOneOff.m_eSeverity = kEvent.m_eSeverity;
        kOneOff.m_iStartTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        kOneOff.m_iStartPlot = iPlotIndex;
        kOneOff.m_vPlots = ComputeOneOffPlots(kOneOff, iPlotIndex);
        kOneOff.m_szName = GetOneOffName(iPlotIndex);
        EditValues().m_aOneOffs.edit().push_back(kOneOff);
        const uint uiEventID = static_cast<uint>(GetValues().m_aOneOffs.get().size() - 1);
        if (!GameCore::Context::Globals::IsGenerating()) {
            const GameCore::PlotCoord kLocation = pkMap->GetPlot(iPlotIndex)->GetLocation();
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xec289c5b, static_cast<uint>(kEvent.m_eRandomEvent)),
                GameCore::Reporting::Value(0x57c6ed, static_cast<int>(uiEventID)),
                GameCore::Reporting::Value(0x8c468e3c, kLocation),
                GameCore::Reporting::Value(0x5a38d38c, pkEvent->GetSeverity()));
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xd109a8fc, static_cast<uint>(kEvent.m_eRandomEvent)),
                GameCore::Reporting::Value(0x8c468e3c, kLocation),
                GameCore::Reporting::Value(0x5a38d38c, pkEvent->GetSeverity()),
                GameCore::Reporting::Value(0x57c6ed, static_cast<int>(uiEventID)));
        }

        int iTilesDamaged = 0;
        int iPopLost = 0;
        int iFertilityAdded = 0;
        int iUnitsLost = 0;
        ApplyOneOffEffects(kOneOff, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
        const auto* pkEventDef =
            GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(kEvent.m_eRandomEvent));
        if (pkEventDef && pkEventDef->GetDuration() >= 2) {
            EditValues().m_aActiveOneOffs.push_back(GameCore::OneOffID(uiEventID));
        }
        SendNotification(kOneOff, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);

        kThisTurnEvent.m_iStartPlot = iPlotIndex;
        kThisTurnEvent.m_iCurrentPlot = iPlotIndex;
        kThisTurnEvent.m_eCurrentDirection = static_cast<GameCore::DirectionTypes>(-1);
        kThisTurnEvent.m_iTilesDamaged += iTilesDamaged;
        kThisTurnEvent.m_iPopLost += iPopLost;
        kThisTurnEvent.m_iUnitsLost += iUnitsLost;
        kThisTurnEvent.m_iFertilityAdded += iFertilityAdded;
        kThisTurnEvent.m_szName = kOneOff.GetName();
        if (!GameCore::Context::Globals::IsGenerating()) {
            const GameCore::PlotCoord kLocation = pkMap->GetPlot(iPlotIndex)->GetLocation();
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xd548fc58, static_cast<uint>(kEvent.m_eRandomEvent)),
                GameCore::Reporting::Value(0x57c6ed, static_cast<int>(uiEventID)),
                GameCore::Reporting::Value(0x8c468e3c, kLocation),
                GameCore::Reporting::Value(0x5a38d38c, pkEvent->GetSeverity()));
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xe869c8ff, static_cast<uint>(kEvent.m_eRandomEvent)),
                GameCore::Reporting::Value(0x8c468e3c, kLocation),
                GameCore::Reporting::Value(0x5a38d38c, pkEvent->GetSeverity()),
                GameCore::Reporting::Value(0x57c6ed, static_cast<int>(uiEventID)));
        }
    }
}

// Linux XP2 RVA 0x296e330
void Manager::SendNotification(const GameCore::Game::Climate::Storm & kStorm, int iTilesDamaged,
                               int iPopLost, int iUnitsLost, int iFertilityAdded) {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & pRandomEvents =
        GameCore::Definitions::GetRandomEventDefinitions();
    const GameCore::Definition::RandomEvent * const pEvent =
        pRandomEvents.Find(static_cast<uint>(kStorm.m_eStormType));
    const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
    const int iCurrentLocation = kStorm.GetTurnEndPlot();
    if (iCurrentLocation < 0) {
        return;
    }
    const GameCore::PlotCoord kLocation = pkMap->GetPlot(iCurrentLocation)->GetLocation();
    const int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (!pEvent) {
        return;
    }

    const GameCore::Game::Climate::StormModel & kStorms = GetStormModel();
    Localization::String szMessage;
    Localization::String szSummary;
    const int iDuration = pEvent->GetDuration();
    const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const int iElapsedTurns = iCurrentTurn - kStorm.m_iStartTurn + 1;
    const ::String::Basic szDirectionString = GetDirectionString(kStorm.m_eCurrentDirection);
    if (iCurrentTurn == kStorm.m_iStartTurn) {
        szMessage = Localization::Lookup("LOC_NOTIFICATION_STORM_ARRIVED_MESSAGE");
        if (iFertilityAdded >= 0) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_STORM_ARRIVED_SUMMARY");
            szSummary << pEvent->GetName();
            szSummary << kStorm.m_szName.c_str();
            szSummary << szDirectionString.c_str();
            szSummary << iTilesDamaged;
            szSummary << iPopLost;
            szSummary << iUnitsLost;
            szSummary << iFertilityAdded;
        } else {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_STORM_ARRIVED_LOSSES_SUMMARY");
            szSummary << pEvent->GetName();
            szSummary << kStorm.m_szName.c_str();
            szSummary << szDirectionString.c_str();
            szSummary << iTilesDamaged;
            szSummary << iPopLost;
            szSummary << iUnitsLost;
            szSummary << -iFertilityAdded;
        }
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (kStorms.IsStormRevealed(kStorm, kPlayer->GetID())) {
                GameCore::Reporting::Notification::Send(kPlayer->GetID(),
                    0xe90d955a, kLocation, szMessage, szSummary);
            }
        }
    } else if (iElapsedTurns < iDuration) {
        szMessage = Localization::Lookup("LOC_NOTIFICATION_STORM_MOVED_MESSAGE");
        if (iFertilityAdded >= 0) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_STORM_MOVED_SUMMARY");
            szSummary << pEvent->GetName();
            szSummary << kStorm.m_szName.c_str();
            szSummary << szDirectionString.c_str();
            szSummary << iTilesDamaged;
            szSummary << iPopLost;
            szSummary << iUnitsLost;
            szSummary << iFertilityAdded;
        } else {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_STORM_MOVED_LOSSES_SUMMARY");
            szSummary << pEvent->GetName();
            szSummary << kStorm.m_szName.c_str();
            szSummary << szDirectionString.c_str();
            szSummary << iTilesDamaged;
            szSummary << iPopLost;
            szSummary << iUnitsLost;
            szSummary << -iFertilityAdded;
        }
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (kStorms.IsStormRevealed(kStorm, kPlayer->GetID())) {
                GameCore::Reporting::Notification::Send(kPlayer->GetID(),
                    0x64ef5109, kLocation, szMessage, szSummary);
            }
        }
    } else {
        szMessage = Localization::Lookup("LOC_NOTIFICATION_STORM_DISSIPATED_MESSAGE");
        if (iFertilityAdded >= 0) {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_STORM_DISSIPATED_SUMMARY");
            szSummary << pEvent->GetName();
            szSummary << kStorm.m_szName.c_str();
            szSummary << iTilesDamaged;
            szSummary << iPopLost;
            szSummary << iUnitsLost;
            szSummary << iFertilityAdded;
        } else {
            szSummary = Localization::Lookup("LOC_NOTIFICATION_STORM_DISSIPATED_LOSSES_SUMMARY");
            szSummary << pEvent->GetName();
            szSummary << kStorm.m_szName.c_str();
            szSummary << iTilesDamaged;
            szSummary << iPopLost;
            szSummary << iUnitsLost;
            szSummary << -iFertilityAdded;
        }
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (kStorms.IsStormRevealed(kStorm, kPlayer->GetID())) {
                GameCore::Reporting::Notification::Send(kPlayer->GetID(),
                    0x2e409db0, kLocation, szMessage, szSummary);
            }
        }
    }

    Localization::String szStormTypeName = Localization::Lookup(pEvent->GetName());
    GameCore::Interfaces::ILogFile1 * const log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
    if (log != nullptr) {
        ::String::Basic logMessage;
        logMessage.Reserve(0x80);
        logMessage.Format(
            "%d, STORM, Severity = %d, %s, Center at: (%d - %d), Tiles Damaged = %d, Pop Lost = %d, Units Killed = %d, Fertility Added = %d",
            gameTurn, static_cast<int>(pEvent->GetSeverity()), szStormTypeName.toUTF8(),
            kLocation.x, kLocation.y, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
        log->Message(logMessage.c_str());
    }
}

// Linux XP2 RVA 0x2970a50
void Manager::MoveActiveStorms() {
    GameCore::Game::Climate::PlotIndexVector aMovesMade;
    eastl::vector<GameCore::StormID, eastl::allocator> aActiveStorms(EditValues().m_aActiveStorms);
    for (GameCore::StormID kStormID : aActiveStorms) {
        aMovesMade.clear();
        GameCore::Game::Climate::Storm * const pkStorm = m_kValues.EditStormByID(kStormID);
        if (pkStorm) {
            const auto& pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
            const auto* pkEvent = pRandomEvents.Find(static_cast<uint>(pkStorm->m_eStormType));
            GameCore::Game::PossibleEvent kEvent;
            kEvent.m_eRandomEvent = pkStorm->m_eStormType;
            kEvent.m_eSeverity = pkStorm->m_eSeverity;
            if (!pkEvent) {
                continue;
            }

            int iTilesDamaged = 0;
            int iPopLost = 0;
            int iFertilityAdded = 0;
            int iUnitsLost = 0;
            int iMovementPoints = pkEvent->GetMovement();
            const int iDuration = pkEvent->GetDuration();
            const int iTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
            const int iElapsedTurns = iTurn + 1 - pkStorm->m_iStartTurn;
            int iMoveToPlot = GetNextStormPlot(kEvent, pkStorm->m_iCurrentPlot, iMovementPoints);
            while (iMoveToPlot != -1) {
                pkStorm->m_iCurrentPlot = iMoveToPlot;
                ApplyStormEffects(*pkStorm, (iElapsedTurns >= iDuration ? 50 : 100), iTilesDamaged, iPopLost,
                                  iUnitsLost, iFertilityAdded);
                aMovesMade.push_back(iMoveToPlot);
                iMoveToPlot = GetNextStormPlot(kEvent, pkStorm->m_iCurrentPlot, iMovementPoints);
            }
            const int iNewStormPlot = pkStorm->m_iCurrentPlot;
            pkStorm->m_aTurnEndPlots.push_back(iNewStormPlot);
            pkStorm->m_eCurrentDirection = GetStormDirection(iNewStormPlot);
            SendNotification(*pkStorm, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);

            auto& kRandEvts = GameCore::Game::RandomEvents::Edit();
            auto pkEvents = kRandEvts.GetEventsForTurn(pkStorm->m_iStartTurn);
            for (GameCore::Game::HistoricalEvent * const pkHistoricalEvent : pkEvents) {
                if (pkHistoricalEvent->m_eRandomEvent == pkStorm->m_eStormType &&
                    pkHistoricalEvent->m_iStartPlot == pkStorm->m_iStartPlot) {
                    pkHistoricalEvent->m_iCurrentPlot = pkStorm->m_iCurrentPlot;
                    pkHistoricalEvent->m_eCurrentDirection = pkStorm->m_eCurrentDirection;
                    pkHistoricalEvent->m_iTilesDamaged += iTilesDamaged;
                    pkHistoricalEvent->m_iPopLost += iPopLost;
                    pkHistoricalEvent->m_iUnitsLost += iUnitsLost;
                    pkHistoricalEvent->m_iFertilityAdded += iFertilityAdded;
                    break;
                }
            }

            Data::TypedVariantVectorMap kParams;
            kParams.SetVariant(0xa1e5a149, 0);
            kParams.SetVariant(0x57c6ed, kStormID.GetID());
            kParams.SetVariant(0xd6fcf3e4, static_cast<int>(
                GameCore::Context::Globals::GetMap()->GetPlayerVisibility().GetVisibility(
                    GameCore::Context::Globals::GetLocalObserver()).GetRevealedState(iNewStormPlot)));
            kParams.SetVariant(0x0b9e7c29, aMovesMade.data(), static_cast<uint>(aMovesMade.size()));
            kParams.SetVariant(0x8c468e3c, GameCore::Map::GetInstance().GetPlotXY(iNewStormPlot),
                               Data::VariantValueType::dvt_Coord2DInt32, 0x01000000);
            GameCore::Reporting::Event::Send(0x21e62149, kParams);

            if (iElapsedTurns >= iDuration) {
                m_kValues.SetStormInactive(kStormID);
                GameCore::Reporting::Event::Send(0xfee911d7,
                    GameCore::Reporting::Value(0x57c6ed, kStormID.GetID()),
                    GameCore::Reporting::Value(0x8c468e3c,
                        GameCore::Map::GetInstance().GetPlotXY(iNewStormPlot)));
            }

            GameCore::Interfaces::ILogFile1 * const pkLog =
                GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
            if (pkLog != nullptr && pkLog->IsEnabled()) {
                ::String::Basic szLogMessage;
                szLogMessage.Reserve(0x80);
                szLogMessage.Format("%d, STORM MOVEMENT, ", iTurn);
                ::String::Basic szPlot;
                szPlot.Reserve(6);
                for (const int iIndex : aMovesMade) {
                    szPlot.Format("%d,", iIndex);
                    szLogMessage += szPlot;
                }
                pkLog->Message(szLogMessage.c_str());
            }
        }
    }
}

// Linux XP2 RVA 0x296f3c0
void Manager::SendNotification(const GameCore::Game::Climate::Drought & kDrought, int iTilesDamaged,
                               int iPopLost, int iUnitsLost, int iFertilityAdded) {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & pRandomEvents =
        GameCore::Definitions::GetRandomEventDefinitions();
    const GameCore::Definition::RandomEvent * const pEvent =
        pRandomEvents.Find(static_cast<uint>(kDrought.m_eDroughtType));
    const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
    const int iCurrentLocation = kDrought.GetTurnEndPlot();
    if (iCurrentLocation < 0) {
        return;
    }
    const GameCore::Map::Plot::Instance * const pkPlot = pkMap->GetPlot(iCurrentLocation);
    const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
    const int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const int iDuration = kDrought.GetEndTurn() - gameTurn;
    if (pEvent == nullptr) {
        return;
    }

    const GameCore::Game::Climate::DroughtModel & kDroughts = GetDroughtModel();
    Localization::String szMessage;
    Localization::String szSummary;
    szMessage = Localization::Lookup("LOC_NOTIFICATION_DROUGHT_ARRIVED_MESSAGE");
    if (iFertilityAdded >= 0) {
        szSummary = Localization::Lookup("LOC_NOTIFICATION_DROUGHT_ARRIVED_SUMMARY");
        szSummary << pEvent->GetName();
        szSummary << kDrought.m_szName.c_str();
        szSummary << iDuration;
        szSummary << iTilesDamaged;
    } else {
        szSummary = Localization::Lookup("LOC_NOTIFICATION_DROUGHT_ARRIVED_LOSSES_SUMMARY");
        szSummary << pEvent->GetName();
        szSummary << kDrought.m_szName.c_str();
        szSummary << iDuration;
        szSummary << iTilesDamaged;
        szSummary << -iFertilityAdded;
    }

    for (GameCore::Player::Instance * const & kPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (kDroughts.IsDroughtRevealed(kDrought, kPlayer->GetID())) {
            GameCore::Reporting::Notification::Send(kPlayer->GetID(), 0xaaebfd2a,
                                                    kLocation, szMessage, szSummary);
        }
    }

    Localization::String szStormTypeName = Localization::Lookup(pEvent->GetName());
    GameCore::Interfaces::ILogFile1 * const log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
    if (log != nullptr) {
        ::String::Basic logMessage;
        logMessage.Reserve(0x80);
        logMessage.Format("%d, DROUGHT, Severity = %d, %s, Center at: (%d - %d), Tiles Damaged = %d",
            gameTurn, static_cast<int>(pEvent->GetSeverity()), szStormTypeName.toUTF8(),
            kLocation.x, kLocation.y, iTilesDamaged);
        log->Message(logMessage.c_str());
    }
}

// Linux XP2 RVA 0x2970410
void Manager::SendNotification(const GameCore::Game::Climate::OneOff & kOneOff, int iTilesDamaged,
                               int iPopLost, int iUnitsLost, int iFertilityAdded) {
    const GameCore::Definition::RandomEvent * const pkEvent =
        GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(kOneOff.m_eEventType));
    const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
    if (kOneOff.GetPlots().size() == 0) {
        return;
    }
    const int iPlotIndex = kOneOff.GetPlots()[0];
    if (pkEvent == nullptr || iPlotIndex < 0) {
        return;
    }
    const GameCore::Map::Plot::Instance * const pkPlot = pkMap->GetPlot(iPlotIndex);

    for (GameCore::Definition::RandomEvent_Notification * const pkNotification :
         GameCore::Definitions::GetRandomEvent_NotificationDefinitions()) {
        if (pkNotification->GetRandomEventTypeHash() != pkEvent->GetTypeHash()) {
            continue;
        }
        const int iElapsedTurns = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() - kOneOff.m_iStartTurn;
    auto&& r_ = pkNotification->GetMinTurn();
        if (r_.IsValid() && iElapsedTurns < r_.Get()) {
            continue;
        }
        if (pkNotification->GetMaxTurn().IsValid() && iElapsedTurns > pkNotification->GetMaxTurn().Get()) {
            continue;
        }

        GameCore::Game::Climate::NotificationData * pkPending = nullptr;
        for (GameCore::Game::Climate::NotificationData & kExisting :
             EditValues().m_aTemporaryNotifications) {
            if (kExisting.iNotificationCollectionID != pkNotification->GetCollectionIndex()) {
                continue;
            }
            const GameCore::Map::Plot::Instance * const pkExistingPlot = pkMap->GetPlot(kExisting.iPlotLocation);
            if (pkPlot == nullptr || pkExistingPlot == nullptr) {
                continue;
            }
            const int iDistance = pkMap->GetPlotDistance(pkPlot->GetLocation(), pkExistingPlot->GetLocation());
            int iRadius = 0;
            if (pkNotification->GetCompilationRadius().IsValid()) {
                iRadius = pkNotification->GetCompilationRadius().Get();
            }
            if (iDistance <= iRadius) {
                pkPending = &kExisting;
            }
        }
        if (pkPending == nullptr) {
            GameCore::Game::Climate::NotificationData kNewNotification;
            kNewNotification.iNotificationCollectionID = pkNotification->GetCollectionIndex();
            kNewNotification.iPlotLocation = iPlotIndex;
            EditValues().m_aTemporaryNotifications.push_back(kNewNotification);
            pkPending = &EditValues().m_aTemporaryNotifications.back();
        }
        pkPending->iFertilityAdded += iFertilityAdded;
        pkPending->iPopLost += iPopLost;
        pkPending->iTilesDamaged += iTilesDamaged;
        pkPending->iUnitsLost += iUnitsLost;
    }

    Localization::String szStormTypeName = Localization::Lookup(pkEvent->GetName());
    GameCore::Interfaces::ILogFile1 * const pkLog =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
    if (pkPlot != nullptr && pkLog != nullptr) {
        const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        ::String::Basic szLogMessage;
        szLogMessage.Reserve(0x80);
        szLogMessage.Format("%d, ONEOFF, Severity = %d, %s, Center at: (%d - %d), Tiles Damaged = %d",
            iCurrentTurn, static_cast<int>(pkEvent->GetSeverity()), szStormTypeName.toUTF8(),
            pkPlot->GetLocation().x, pkPlot->GetLocation().y, iTilesDamaged);
        pkLog->Message(szLogMessage.c_str());
    }
}

// Linux XP2 RVA 0x29724d0
void Manager::SendNotifications() {
    const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
    for (const GameCore::Game::Climate::NotificationData & kNotification :
         EditValues().m_aTemporaryNotifications) {
        const GameCore::Definition::RandomEvent_Notification * const pkNotificationDef =
            GameCore::Definitions::GetRandomEvent_NotificationDefinitions().At(
                kNotification.iNotificationCollectionID);
        const GameCore::Map::Plot::Instance * const pkPlot = pkMap->GetPlot(kNotification.iPlotLocation);
        if (pkNotificationDef) {
            Localization::String szMessage = Localization::Lookup(pkNotificationDef->GetTitle());
            Localization::String szSummary = Localization::Lookup(pkNotificationDef->GetSummary());
            szMessage << GetOneOffName(kNotification.iPlotLocation).c_str();
            szMessage.NameArgument(szMessage.GetArgumentCount(), "Name");
            szSummary << GetOneOffName(kNotification.iPlotLocation).c_str();
            szSummary.NameArgument(szSummary.GetArgumentCount(), "Name");

            szMessage << kNotification.iFertilityAdded;
            szMessage.NameArgument(szMessage.GetArgumentCount(), "FertilityAdded");
            szSummary << kNotification.iFertilityAdded;
            szSummary.NameArgument(szSummary.GetArgumentCount(), "FertilityAdded");
            szMessage << kNotification.iPopLost;
            szMessage.NameArgument(szMessage.GetArgumentCount(), "PopLost");
            szSummary << kNotification.iPopLost;
            szSummary.NameArgument(szSummary.GetArgumentCount(), "PopLost");
            szMessage << kNotification.iTilesDamaged;
            szMessage.NameArgument(szMessage.GetArgumentCount(), "TilesDamaged");
            szSummary << kNotification.iTilesDamaged;
            szSummary.NameArgument(szSummary.GetArgumentCount(), "TilesDamaged");
            szMessage << kNotification.iUnitsLost;
            szMessage.NameArgument(szMessage.GetArgumentCount(), "UnitsLost");
            szSummary << kNotification.iUnitsLost;
            szSummary.NameArgument(szSummary.GetArgumentCount(), "UnitsLost");

            const auto* pkEvent = GameCore::Definitions::GetRandomEventDefinitions().Find(
                pkNotificationDef->GetRandomEventTypeHash());
            if (pkEvent && pkEvent->IsGlobal()) {
                for (GameCore::Player::Instance * const & pkPlayer :
                     GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                    GameCore::Reporting::Notification::Send(pkPlayer->GetID(),
                        GameCore::Reporting::Notification::Type(pkNotificationDef->GetNotificationTypeHash()),
                        szMessage, szSummary, GameCore::Reporting::Value(0, false));
                }
            } else {
                for (GameCore::Player::Instance * const & pkPlayer :
                     GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                    if (pkPlayer->GetVisibility().IsRevealed(kNotification.iPlotLocation) && pkPlot) {
                        GameCore::Reporting::Notification::Send(pkPlayer->GetID(),
                            GameCore::Reporting::Notification::Type(pkNotificationDef->GetNotificationTypeHash()),
                            pkPlot->GetLocation(), szMessage, szSummary);
                    }
                }
            }
        }
    }
    EditValues().m_aTemporaryNotifications.clear();
}

// Linux XP2 RVA 0x296b470
void Manager::DoTurn() {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & kFeatures =
        GameCore::Definitions::GetFeatureDefinitions();
    m_kValues.EditValues().m_iLastTurnWorstCO2Footprint = 0;
    int iThisTurnTotalCO2Footprint = 0;
    for (const GameCore::PlayerTypes & kPlayerID :
         GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        auto&& v_ = m_kValues.EditValues();
        v_.m_aLastTurnCO2Footprint.edit()[static_cast<uint>(kPlayerID)] =
            m_kValues.GetValues().m_aThisTurnCO2Footprint.get()[static_cast<uint>(kPlayerID)];
        m_kValues.EditValues().m_aThisTurnCO2Footprint.edit()[static_cast<uint>(kPlayerID)] =
            GetPlayerCO2Footprint(kPlayerID, false);
        const int iDelta = m_kValues.EditValues().m_aThisTurnCO2Footprint.edit()[static_cast<uint>(kPlayerID)] -
            m_kValues.EditValues().m_aLastTurnCO2Footprint.edit()[static_cast<uint>(kPlayerID)];
        iThisTurnTotalCO2Footprint += iDelta;
        if (iDelta > m_kValues.EditValues().m_iLastTurnWorstCO2Footprint.get()) {
            m_kValues.EditValues().m_iLastTurnWorstCO2Footprint = iDelta;
        }
    }
    const int iAliveMajorCount = GameCore::Player::Manager::GetInstance().GetAliveMajorsCount();
    m_kValues.EditValues().m_iLastTurnAverageCO2Footprint =
        iThisTurnTotalCO2Footprint / (iAliveMajorCount > 0 ? iAliveMajorCount : 1);

    if (m_kValues.GetValues().GetTotalForestedTiles() == -1) {
        int iCount = 0;
        for (int iX = 0; iX < GameCore::Context::Globals::GetMap()->GetGridWidth(); ++iX) {
            for (int iY = 0; iY < GameCore::Context::Globals::GetMap()->GetGridHeight(); ++iY) {
                const auto* pkPlot = GameCore::Context::Globals::GetMap()->GetPlot(iX, iY);
                if (pkPlot == nullptr) {
                    continue;
                }
                const GameCore::Definition::Feature * const pkFeature =
                    kFeatures.Find(static_cast<uint>(pkPlot->GetFeatureType()));
                if (pkFeature != nullptr && pkFeature->IsRemovable()) {
                    ++iCount;
                }
            }
        }
        m_kValues.EditValues().m_iTotalForestedTiles = iCount;
    }

    const int iTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (GetClimateModel().GetTurnFirstResourceConsumed() == -1 &&
        m_kValues.GetValues().m_aResourcesExpended.get().size() > 0) {
        m_kValues.EditValues().m_iTurnFirstResourceConsumed = iTurn - 1;
    }
    if (GetClimateModel().GetTurnFirstResourceConsumed() < 0) {
        return;
    }

    const int iDeforestationPoints = GetCurrentTurnDeforestationPoints();
    m_kValues.EditValues().m_iCumulativeDeforestationPoints += iDeforestationPoints;
    if (iTurn > m_kValues.GetValues().m_iTurnFirstResourceConsumed.get()) {
        const float fAveragePoints =
            static_cast<float>(m_kValues.GetValues().m_iCumulativeDeforestationPoints.get()) /
            static_cast<float>(iTurn - m_kValues.GetValues().m_iTurnFirstResourceConsumed.get());
        const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> &
            kDeforestEffects = GameCore::Definitions::GetDeforestationEffectDefinitions();
        for (GameCore::Definition::DeforestationEffect * const & pDeforestEffect : kDeforestEffects) {
            if (fAveragePoints < pDeforestEffect->GetMaxAverageDeforestation()) {
                m_kValues.EditValues().m_iCO2FootprintModifier = pDeforestEffect->GetCO2PercentModifier();
                break;
            }
        }
    }

    iThisTurnTotalCO2Footprint *= (100 + GetCO2FootprintModifier()) / 100;
    if (iThisTurnTotalCO2Footprint <= 0) {
        return;
    }

    int iClimatePointsNextIceLoss = -1;
    int iClimatePointsNextSeaLevelRise = -1;
    int iPreviousIceLoss = -1;
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> &
        pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    for (GameCore::Definition::RandomEvent * pkEvent : pRandomEvents) {
        const uint32 uiTypeHash = pkEvent->GetTypeHash();
        if (pkEvent->GetEffectOperatorTypeHash() == 0x876c673a) {
            if (pkEvent->GetClimateChangePoints() == GetClimateChangeForLastSeaLevelEvent()) {
                iPreviousIceLoss = pkEvent->GetIceLoss();
            } else if (pkEvent->GetClimateChangePoints() > GetClimateChangeForLastSeaLevelEvent()) {
                if (pkEvent->GetClimateChangePoints() <= GetClimateChangeLevel()) {
                    continue;
                }
                if (iClimatePointsNextIceLoss == -1 && pkEvent->GetIceLoss() > 0 &&
                    pkEvent->GetIceLoss() != iPreviousIceLoss) {
                    iClimatePointsNextIceLoss = pkEvent->GetClimateChangePoints();
                }
                if (iClimatePointsNextSeaLevelRise == -1) {
                    const auto& lowlands = GameCore::Definitions::GetCoastalLowlandDefinitions();
                    for (auto* kLowland : lowlands) {
                        [[maybe_unused]] const auto eLowland =
                            static_cast<GameCore::CoastalLowlandTypes>(kLowland->GetCollectionIndex());
                        if (kLowland->GetFloodedEventHash() == uiTypeHash) {
                            iClimatePointsNextSeaLevelRise = pkEvent->GetClimateChangePoints();
                        } else if (kLowland->GetSubmergedEventHash() == uiTypeHash) {
                            iClimatePointsNextSeaLevelRise = pkEvent->GetClimateChangePoints();
                        }
                    }
                }
            }
        }
        if (iClimatePointsNextSeaLevelRise != -1 && iClimatePointsNextIceLoss != -1) {
            break;
        }
    }

    const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::Definition::Map * const pkMapSize =
        GameCore::Definitions::GetMapDefinitions().At(static_cast<uint>(pkMap->GetMapSize()));
    if (pkMapSize == nullptr) {
        return;
    }
    const GameCore::Definition::Map_XP2 * const pkMapSizeXP2 =
        GameCore::Definitions::GetMap_XP2Definitions().Find(pkMapSize->GetMapSizeTypeHash());
    if (pkMapSizeXP2 == nullptr) {
        return;
    }
    const int iCO2ForTempRise = pkMapSizeXP2->GetCO2For1DegreeTempRise() / 1000;
    if (iClimatePointsNextIceLoss != -1) {
        const int iClimateChange = iClimatePointsNextIceLoss - GetClimateChangeFromRealism();
        const float fNeededTempChange = static_cast<float>(iClimateChange) * 0.5f - GetClimateModel().GetTemperatureChange();
        const int iCO2Needed = static_cast<int>(static_cast<float>(iCO2ForTempRise) * fNeededTempChange);
        m_kValues.EditValues().m_iNextIceLossTurns = iCO2Needed / iThisTurnTotalCO2Footprint + 1;
    }
    if (iClimatePointsNextSeaLevelRise != -1) {
        const int iClimateChange = iClimatePointsNextSeaLevelRise - GetClimateChangeFromRealism();
        const float fNeededTempChange = static_cast<float>(iClimateChange) * 0.5f - GetClimateModel().GetTemperatureChange();
        const int iCO2Needed = static_cast<int>(static_cast<float>(iCO2ForTempRise) * fNeededTempChange);
        m_kValues.EditValues().m_iNextSeaLevelRiseTurns = iCO2Needed / iThisTurnTotalCO2Footprint + 1;
    }
}

// Linux XP2 RVA 0x296db70
void Manager::ApplyStormEffects(GameCore::Game::Climate::Storm & kStorm, int iTurnStrength,
                                int & iTilesDamaged, int & iPopLost, int & iUnitsLost,
                                int & iFertilityAdded) {
    GameCore::Game::RandomEvents & kRandomEvents = GameCore::Game::RandomEvents::Edit();
    GameCore::Map::Feature::Manager & kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    const auto& pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto* pkEvent = pRandomEvents.Find(static_cast<uint>(kStorm.m_eStormType));
    const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (pkEvent == nullptr) {
        return;
    }

    GameCore::Game::Climate::PlotIndexVector aEnhancedTiles;
    GameCore::Game::Climate::PlotIndexVector aPlots;
    GetStormModel().GetStormPlots(kStorm, aPlots);
    GameCore::Game::PlayerRandomDamageArray allDamageDealt;
    for (int iPlotIndex : aPlots) {
        if (eastl::find(kStorm.m_aPlotsAffected.begin(), kStorm.m_aPlotsAffected.end(), iPlotIndex) ==
            kStorm.m_aPlotsAffected.end()) {
            const auto& pEventDamages = pkEvent->GetDamageCollection();
            for (const auto* pkDamage : pEventDamages) {
                if (pkDamage->GetMinTurn().IsValid()) {
                    if (iCurrentTurn - kStorm.m_iStartTurn < pkDamage->GetMinTurn().Get()) {
                        continue;
                    }
                }
                if (pkDamage->GetMaxTurn().IsValid()) {
                    if (iCurrentTurn - kStorm.m_iStartTurn > pkDamage->GetMaxTurn().Get()) {
                        continue;
                    }
                }
                int iPercentChance = pkDamage->GetPercentage() * iTurnStrength / 100;
                if (pkDamage->GetCoastalLowlandPercentage().IsValid() &&
                    GameCore::Map::Terrain::Manager::Get().GetCoastalLowlandType(iPlotIndex) !=
                        static_cast<GameCore::CoastalLowlandTypes>(-1)) {
                    iPercentChance = pkDamage->GetCoastalLowlandPercentage().Get();
                }
                const int iDiceRoll = GameCore::Context::Globals::GetGame()->GetRandNum(100, "Pillage Improvement Chance");
                if (iDiceRoll < iPercentChance) {
                    kRandomEvents.DealEventDamage(pkDamage->GetCollectionIndex(), iPlotIndex, allDamageDealt);
                }
            }

            if (!HaltStormFertility()) {
                const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
                if (!pkMap->GetPlot(iPlotIndex)->IsWater() &&
                    !pkMap->GetPlot(iPlotIndex)->IsImpassable()) {
                    const auto& pEventYields = pkEvent->GetYieldCollection();
                    for (const auto* pkYield : pEventYields) {
                        const int iPercentChance = pkYield->GetPercentage() * iTurnStrength / 100;
                        const GameCore::Definition::Yield * const pkYieldInfo =
                            GameCore::Definitions::GetYieldDefinitions().Find(pkYield->GetYieldTypeHash());
                        if (pkYieldInfo) {
                            const auto eYield = static_cast<GameCore::YieldTypes>(pkYieldInfo->GetCollectionIndex());
                            const int iDiceRoll = GameCore::Context::Globals::GetGame()->GetRandNum(100, "Boosted Yield Chance");
                            if (iDiceRoll < iPercentChance) {
                                auto* pkPlot = GameCore::Context::Globals::EditMap()->EditPlot(iPlotIndex);
                                kFeatureManager.AddPlotYield(iPlotIndex, eYield, pkYield->GetAmount());
                                ++iFertilityAdded;
                                allDamageDealt.AdjustFertility(pkPlot->GetOwner(), 1);
                                if (eastl::find(aEnhancedTiles.begin(), aEnhancedTiles.end(), iPlotIndex) == aEnhancedTiles.end()) {
                                    aEnhancedTiles.push_back(iPlotIndex);
                                }
                            }
                        }
                    }
                }
            } else {
                if (GetFertilityRemovalChance() > 0) {
                    const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
                    if (!pkMap->GetPlot(iPlotIndex)->IsWater() &&
                        !pkMap->GetPlot(iPlotIndex)->IsImpassable()) {
                        const int iDrop = kFeatureManager.DropAllYields(iPlotIndex, GetFertilityRemovalChance());
                        iFertilityAdded -= iDrop;
                    }
                }
            }
            kStorm.m_aPlotsAffected.push_back(iPlotIndex);
        }
    }

    allDamageDealt.SendSignal(kStorm.m_eStormType);
    for (GameCore::PlayerTypes ePlayer : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        iTilesDamaged += allDamageDealt.GetAffectedTilesCount(ePlayer);
        iPopLost += allDamageDealt.GetKilledPopCount(ePlayer);
        iUnitsLost += allDamageDealt.GetKilledUnitsCount(ePlayer);
    }

    if (aEnhancedTiles.size() != 0) {
        GameCore::Interfaces::ILogFile1 * const pkLog =
            GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
        if (pkLog != nullptr) {
            ::String::Basic szLogMessage;
            szLogMessage.Reserve(0x80);
            szLogMessage.Format("%d, ENHANCED TILES, At plot: %d, ", iCurrentTurn, kStorm.m_iCurrentPlot);
            ::String::Basic szPlot;
            szPlot.Reserve(6);
            for (const int iPlotIndex : aEnhancedTiles) {
                szPlot.Format("%d,", iPlotIndex);
                szLogMessage += szPlot;
            }
            pkLog->Message(szLogMessage.c_str());
        }
    }
}

// Linux XP2 RVA 0x296f0e0
void Manager::ApplyDroughtEffects(GameCore::Game::Climate::Drought & kDrought, int & iTilesDamaged,
                                  int & iPopLost, int & iUnitsLost, int & iFertilityAdded) {
    GameCore::Game::RandomEvents & kRandomEvents = GameCore::Game::RandomEvents::Edit();
    GameCore::Map::Feature::Manager & kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    const GameCore::Definition::RandomEvent * const pkEvent =
        GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(kDrought.m_eDroughtType));
    const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (pkEvent == nullptr) {
        return;
    }

    GameCore::Game::PlayerRandomDamageArray allDamageDealt;
    for (int iPlotIndex : kDrought.m_aTurnEndPlots) {
        for (const GameCore::Definition::RandomEvent_Damage * const pkDamage : pkEvent->GetDamageCollection()) {
            if (pkDamage->GetMinTurn().IsValid()) {
                if (iCurrentTurn - kDrought.m_iStartTurn < pkDamage->GetMinTurn().Get()) {
                    continue;
                }
            }
            if (pkDamage->GetMaxTurn().IsValid()) {
                if (iCurrentTurn - kDrought.m_iStartTurn > pkDamage->GetMaxTurn().Get()) {
                    continue;
                }
            }
            const int iPercentChance = pkDamage->GetPercentage();
            const int iDiceRoll = GameCore::Context::Globals::GetGame()->GetRandNum(100, "Pillage Improvement Chance");
            if (iDiceRoll < iPercentChance) {
                kRandomEvents.DealEventDamage(pkDamage->GetCollectionIndex(), iPlotIndex, allDamageDealt);
            }
        }
        if (GetFertilityRemovalChance() > 0) {
            const int iDrop = kFeatureManager.DropAllYields(iPlotIndex, GetFertilityRemovalChance());
            iFertilityAdded -= iDrop;
        }
    }

    allDamageDealt.SendSignal(kDrought.m_eDroughtType);
    for (GameCore::PlayerTypes ePlayer : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        iTilesDamaged += allDamageDealt.GetAffectedTilesCount(ePlayer);
        iPopLost += allDamageDealt.GetKilledPopCount(ePlayer);
        iUnitsLost += allDamageDealt.GetKilledUnitsCount(ePlayer);
    }
}

// Linux XP2 RVA 0x296faf0
void Manager::ApplyOneOffEffects(const GameCore::Game::Climate::OneOff & kOneOff,
                                 int & iTilesDamaged, int & iPopLost, int & iUnitsLost,
                                 int & iFertilityAdded) {
    GameCore::Game::RandomEvents & kRandomEvents = GameCore::Game::RandomEvents::Edit();
    GameCore::Map::Feature::Manager & kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    const GameCore::Definition::RandomEvent * const pkEvent =
        GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(kOneOff.GetType()));
    const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (pkEvent == nullptr || kOneOff.GetPlots().size() == 0) {
        return;
    }

    GameCore::Game::Climate::PlotIndexVector aEnhancedTiles;
    GameCore::Game::PlayerRandomDamageArray allDamageDealt;
    for (int iPlotIndex : kOneOff.GetPlots()) {
        const auto & kPlacementDefinitions =
            GameCore::Definitions::GetRandomEvent_ImprovementPlacementDefinitions();
        auto* pkMap = GameCore::Context::Globals::EditMap();
        if (!pkMap->GetPlot(iPlotIndex)->IsWater() && !pkMap->GetPlot(iPlotIndex)->IsImpassable()) {
            const auto& pEventYields = pkEvent->GetYieldCollection();
            for (const auto* pkYield : pEventYields) {
                if (pkYield->GetTurn().IsValid()) {
                    if (pkYield->GetTurn().Get() != iCurrentTurn - kOneOff.m_iStartTurn) {
                        continue;
                    }
                }
                const int iPercentChance = pkYield->GetPercentage();
                const GameCore::Definition::Yield * const pkYieldInfo =
                    GameCore::Definitions::GetYieldDefinitions().Find(pkYield->GetYieldTypeHash());
                if (pkYieldInfo) {
                    const auto eYield = static_cast<GameCore::YieldTypes>(pkYieldInfo->GetCollectionIndex());
                    const int iDiceRoll = GameCore::Context::Globals::GetGame()->GetRandNum(100, "Boosted Yield Chance");
                    if (iDiceRoll <= iPercentChance) {
                        GameCore::Map::Plot::Instance * const pkPlot =
                            GameCore::Context::Globals::EditMap()->EditPlot(iPlotIndex);
                        if (pkYield->IsReplaceFeature()) {
                            const GameCore::Definition::Feature * const pkFeature =
                                GameCore::Definitions::GetFeatureDefinitions().Find(pkYield->GetFeatureTypeHash());
                            if (pkFeature) {
                                const GameCore::FeatureTypes eFeature =
                                    static_cast<GameCore::FeatureTypes>(pkFeature->GetCollectionIndex());
                                const GameCore::FeatureTypes eExistingFeature = pkPlot->GetFeatureType();
                                bool bReplaced = false;
                                if (eExistingFeature == static_cast<GameCore::FeatureTypes>(-1)) {
                                    auto& terrainBuilder = GameCore::Context::Globals::EditMap()->GetTerrainBuilder();
                                    terrainBuilder.SetFeatureType(GameCore::Context::Globals::EditMap()->EditPlot(pkPlot->GetLocation()),
                                                                  eFeature, static_cast<GameCore::DirectionTypes>(-1));
                                    bReplaced = true;
                                } else {
                                    const auto* pkExistingFeature =
                                        GameCore::Definitions::GetFeatureDefinitions().At(static_cast<uint>(eExistingFeature));
                                    if (pkExistingFeature) {
                                        const auto* pkExistingFeatureXP2 =
                                            GameCore::Definitions::GetFeature_XP2Definitions().Find(pkExistingFeature->GetTypeHash());
                                        if (!pkExistingFeatureXP2 || pkExistingFeatureXP2->IsValidForReplacement()) {
                                            auto& terrainBuilder = GameCore::Context::Globals::EditMap()->GetTerrainBuilder();
                                            terrainBuilder.SetFeatureType(
                                                GameCore::Context::Globals::EditMap()->EditPlot(pkPlot->GetLocation()),
                                                eFeature, static_cast<GameCore::DirectionTypes>(-1));
                                            bReplaced = true;
                                        }
                                    }
                                }
                                if (bReplaced) {
                                    kFeatureManager.AddPlotYield(iPlotIndex, eYield, pkYield->GetAmount());
                                    ++iFertilityAdded;
                                    if (eastl::find(aEnhancedTiles.begin(), aEnhancedTiles.end(), iPlotIndex) == aEnhancedTiles.end()) {
                                        aEnhancedTiles.push_back(iPlotIndex);
                                    }
                                }
                            }
                        } else {
                            kFeatureManager.AddPlotYield(iPlotIndex, eYield, pkYield->GetAmount());
                            ++iFertilityAdded;
                            if (eastl::find(aEnhancedTiles.begin(), aEnhancedTiles.end(), iPlotIndex) == aEnhancedTiles.end()) {
                                aEnhancedTiles.push_back(iPlotIndex);
                            }
                        }
                    }
                }
            }
        }

        const auto& pEventDamages = pkEvent->GetDamageCollection();
        for (const auto* pkDamage : pEventDamages) {
            if (pkDamage->GetMinTurn().IsValid()) {
                if (iCurrentTurn - kOneOff.m_iStartTurn < pkDamage->GetMinTurn().Get()) {
                    continue;
                }
            }
            if (pkDamage->GetMaxTurn().IsValid()) {
                if (iCurrentTurn - kOneOff.m_iStartTurn > pkDamage->GetMaxTurn().Get()) {
                    continue;
                }
            }
            int iPercentChance = pkDamage->GetPercentage();
            if (pkDamage->GetCoastalLowlandPercentage().IsValid() &&
                GameCore::Map::Terrain::Manager::Get().GetCoastalLowlandType(iPlotIndex) !=
                    static_cast<GameCore::CoastalLowlandTypes>(-1)) {
                iPercentChance = pkDamage->GetCoastalLowlandPercentage().Get();
            }
            const int iDiceRoll = GameCore::Context::Globals::GetGame()->GetRandNum(100, "Pillage Improvement Chance");
            if (iDiceRoll < iPercentChance) {
                kRandomEvents.DealEventDamage(pkDamage->GetCollectionIndex(), iPlotIndex, allDamageDealt);
            }
        }

        for (const GameCore::Definition::RandomEvent_ImprovementPlacement * const pkPlacement :
             kPlacementDefinitions) {
            if (pkPlacement->GetRandomEventTypeHash() != pkEvent->GetRandomEventTypeHash()) {
                continue;
            }
            const uint uiImprovement = pkPlacement->GetImprovementTypeHash();
            const auto* pkImprovement = GameCore::Definitions::GetImprovementDefinitions().Find(uiImprovement);
            if (pkImprovement == nullptr) {
                continue;
            }
            auto& kImprovementBuilder = pkMap->GetImprovementBuilder();
            kImprovementBuilder.SetImprovementType(
                pkMap->EditPlot(iPlotIndex), static_cast<GameCore::ImprovementTypes>(pkImprovement->GetCollectionIndex()),
                static_cast<GameCore::PlayerTypes>(-1), static_cast<GameCore::DirectionTypes>(-1), false);
            ++iFertilityAdded;
            break;
        }
    }

    allDamageDealt.SendSignal(kOneOff.GetType());
    for (GameCore::PlayerTypes ePlayer : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        iTilesDamaged += allDamageDealt.GetAffectedTilesCount(ePlayer);
        iPopLost += allDamageDealt.GetKilledPopCount(ePlayer);
        iUnitsLost += allDamageDealt.GetKilledUnitsCount(ePlayer);
    }

    if (aEnhancedTiles.size() != 0) {
        GameCore::Interfaces::ILogFile1 * const pkLog =
            GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
        if (pkLog != nullptr) {
            ::String::Basic szLogMessage;
            szLogMessage.Reserve(0x80);
            szLogMessage.Format("%d, ENHANCED TILES, At plot: %d, ", iCurrentTurn, kOneOff.GetPlots()[0]);
            ::String::Basic szPlot;
            szPlot.Reserve(6);
            for (const int iPlotIndex : aEnhancedTiles) {
                szPlot.Format("%d,", iPlotIndex);
                szLogMessage += szPlot;
            }
            pkLog->Message(szLogMessage.c_str());
        }
    }
}

// Linux XP2 RVA 0x2972300
void Manager::DoActiveOneOffs() {
    eastl::vector<GameCore::OneOffID, eastl::allocator> aActiveOneOffs(EditValues().m_aActiveOneOffs);
    int iTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    for (GameCore::OneOffID kEventID : aActiveOneOffs) {
        GameCore::Game::Climate::OneOff * pOneOff = m_kValues.EditOneOffByID(kEventID);
        if (!pOneOff)
            continue;

        GameCore::Game::Climate::OneOff kOneOff(*pOneOff);
        const GameCore::Definition::RandomEvent * pEventDef =
            GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(kOneOff.GetType()));
        if (pEventDef == nullptr) continue;
        if (pEventDef->GetDuration() + kOneOff.m_iStartTurn <= iTurn) {
            m_kValues.SetOneOffInactive(kEventID);
        } else {
            int iTilesDamaged = 0;
            int iPopLost = 0;
            int iFertilityAdded = 0;
            int iUnitsLost = 0;
            ApplyOneOffEffects(kOneOff, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
            SendNotification(kOneOff, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
        }

    }
}

// Linux XP2 RVA 0x29722a0
void Manager::ContinueEvents() {
    if (Manager::Get().GetDroughtModel().HaveActiveDrought()) {
        Manager::Edit().CheckForEndingDroughts();
    }
    if (Manager::Get().GetStormModel().HaveActiveStorm()) {
        Manager::Edit().MoveActiveStorms();
    }
    DoActiveOneOffs();
}

// Linux XP2 RVA 0x2971c10
void Manager::CheckForEndingDroughts() {
    eastl::vector<GameCore::DroughtID, eastl::allocator> aActiveDroughts(EditValues().m_aActiveDroughts);
    const int iTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    for (GameCore::DroughtID kDroughtID : aActiveDroughts) {
        GameCore::Game::Climate::Drought * const pkDrought = m_kValues.EditDroughtByID(kDroughtID);
        if (pkDrought && iTurn >= pkDrought->m_iEndTurn) {
            const auto& pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
            const auto* pkEvent = pRandomEvents.Find(static_cast<uint>(pkDrought->m_eDroughtType));
            const int iCurrentLocation = pkDrought->GetTurnEndPlot();
            if (iCurrentLocation >= 0 && pkEvent != nullptr) {
                const GameCore::PlotCoord kLocation =
                    GameCore::Context::Globals::GetMap()->GetPlot(iCurrentLocation)->GetLocation();
                Localization::String szMessage;
                Localization::String szSummary;
                szMessage = Localization::Lookup("LOC_NOTIFICATION_DROUGHT_CLEARED_MESSAGE");
                szSummary = Localization::Lookup("LOC_NOTIFICATION_DROUGHT_CLEARED_SUMMARY");
                szSummary << pkEvent->GetName();
                szSummary << pkDrought->m_szName.c_str();

                for (GameCore::Player::Instance * const & pkPlayer :
                     GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                    if (GetDroughtModel().IsDroughtRevealed(*pkDrought, pkPlayer->GetID())) {
                        GameCore::Reporting::Notification::Send(pkPlayer->GetID(),
                            0x14d54449, kLocation, szMessage, szSummary);
                    }
                }

                m_kValues.SetDroughtInactive(kDroughtID);
                if (!GameCore::Context::Globals::IsGenerating()) {
                    GameCore::Reporting::Event::Send(0xa5168c8e,
                        GameCore::Reporting::Value(0x57c6ed, kDroughtID.GetID()),
                        GameCore::Reporting::Value(0x8c468e3c, kLocation),
                        GameCore::Reporting::Value(0xf36f4928, static_cast<int>(
                            GameCore::Context::Globals::GetMap()->GetPlayerVisibility().GetVisibility(
                                GameCore::Context::Globals::GetLocalObserver()).GetRevealedState(kLocation))));
                }
            }
        }
    }
}

// Linux XP2 RVA 0x296d790
bool Manager::IsTerrainValid(GameCore::RandomEventTypes eEventType, GameCore::TerrainTypes eTerrain) const {
    const auto & randomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto & terrains = GameCore::Definitions::GetTerrainDefinitions();
    const GameCore::Definition::RandomEvent * pkEvent = randomEvents.Find(static_cast<uint>(eEventType));
    if (pkEvent == nullptr) {
        return false;
    }
    const auto & terrainCollection = pkEvent->GetTerrainCollection();
    for (const GameCore::Definition::RandomEvent_Terrain * pEventTerrain : terrainCollection) {
        const GameCore::Definition::Terrain * pkTerrain = terrains.Find(pEventTerrain->GetTerrainTypeHash());
        if (pkTerrain != nullptr && pkTerrain->GetCollectionIndex() == static_cast<uint>(eTerrain)) {
            return true;
        }
    }
    return terrainCollection.GetCount() == 0;
}

// Linux XP2 RVA 0x29718f0
bool Manager::IsFeatureValid(GameCore::RandomEventTypes eEventType, GameCore::FeatureTypes eFeature) const {
    const auto & randomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto & features = GameCore::Definitions::GetFeatureDefinitions();
    const GameCore::Definition::RandomEvent * pkEvent = randomEvents.Find(static_cast<uint>(eEventType));
    if (pkEvent == nullptr) {
        return false;
    }
    bool foundany = false;
    for (const GameCore::Definition::RandomEvent_Feature * pEventFeature : GameCore::Definitions::GetRandomEvent_FeatureDefinitions()) {
        if (pEventFeature->GetRandomEventTypeHash() != pkEvent->GetTypeHash()) {
            continue;
        }
        foundany = true;
        const GameCore::Definition::Feature * pkFeature = features.Find(pEventFeature->GetFeatureTypeHash());
        if (pkFeature != nullptr && pkFeature->GetCollectionIndex() == static_cast<uint>(eFeature)) {
            return true;
        }
    }
    return !foundany;
}

// Linux XP2 RVA 0x296ece0
bool Manager::IsValidDroughtTile(GameCore::RandomEventTypes eEventType,
                                 const GameCore::Map::Plot::Instance * pkCandidatePlot) const {
    if (pkCandidatePlot->GetFeatureType() == static_cast<GameCore::FeatureTypes>(-1) ||
        pkCandidatePlot->IsRiver() && !pkCandidatePlot->IsCoastalLand(-1) ||
        !IsTerrainValid(eEventType, pkCandidatePlot->GetTerrainType())) return !GetStormModel().HasHexSufferedStorm(pkCandidatePlot->GetIndex());
    return false;
}

// Linux XP2 RVA 0x296f7c0
bool Manager::IsValidOneOffTile(GameCore::RandomEventTypes eEventType,
                                const GameCore::Map::Plot::Instance * pkCandidatePlot) const {
    const GameCore::Definition::RandomEvent * pkEvent =
        GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(eEventType));
    if (pkEvent == nullptr || pkEvent->IsAvoidTerritory() &&
        pkCandidatePlot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) return false;
    if (pkEvent->IsTargetCities() && !pkCandidatePlot->GetCityAttributes().IsCity()) {
        return false;
    }
    return !IsTerrainValid(eEventType, pkCandidatePlot->GetTerrainType()) ||
        !IsFeatureValid(eEventType, pkCandidatePlot->GetFeatureType()) ? false : !pkCandidatePlot->IsImpassable();
}

// Linux XP2 RVA 0x296f010
GameCore::Game::Climate::PlotIndexVector Manager::ComputeDroughtPlots(
    GameCore::Game::Climate::Drought & kDrought) const {
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    GameCore::Game::Climate::PlotIndexVector vThrowaway;
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(kDrought.GetCurrentPlot());
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const GameCore::Definition::RandomEvent * pkEvent =
        pRandomEvents.Find(static_cast<uint>(kDrought.m_eDroughtType));
    if (pkPlot != nullptr && pkEvent != nullptr) {
        int iHexes = pkEvent->GetHexes();
        FindRequiredTilesAroundPlot(pkPlot, static_cast<uint>(iHexes),
            [this, &kDrought](const GameCore::Map::Plot::Instance * pkCandidatePlot) {
                return IsValidDroughtTile(kDrought.m_eDroughtType, pkCandidatePlot);
            }, vThrowaway);
    }
    return vThrowaway;
}

// Linux XP2 RVA 0x296f9c0
GameCore::Game::Climate::PlotIndexVector Manager::ComputeOneOffPlots(
    const GameCore::Game::Climate::OneOff & kOneOff, int iPlotIndex) const {
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    GameCore::Game::Climate::PlotIndexVector vThrowaway;
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iPlotIndex);
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const GameCore::Definition::RandomEvent * pkEvent =
        pRandomEvents.Find(static_cast<uint>(kOneOff.m_eEventType));
    if (pkEvent->IsGlobal()) {
        int iPlotCount = pkMap->GetPlotCount();
        for (int intPlotIndex = 0; intPlotIndex < iPlotCount; ++intPlotIndex) {
            vThrowaway.push_back(intPlotIndex);
        }
    } else if (pkPlot != nullptr && pkEvent != nullptr) {
        int iHexes = pkEvent->GetHexes();
        FindRequiredTilesAroundPlot(pkPlot, static_cast<uint>(iHexes),
            [this, &kOneOff](const GameCore::Map::Plot::Instance * pkCandidatePlot) {
                return IsValidOneOffTile(kOneOff.m_eEventType, pkCandidatePlot);
            }, vThrowaway);
    }
    return vThrowaway;
}

// Linux XP2 RVA 0x296d9a0
GameCore::DirectionTypes Manager::GetStormDirection(int iCurrentLocation) {
    GameCore::DirectionTypes eReturnValue;
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iCurrentLocation);
    GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1> kPotentialMoveDirections;
    int iStormLatitude = pkMap->GetPlotLatitude(pkPlot->GetX(), pkPlot->GetY());
    const auto & pWinds = GameCore::Definitions::GetPrevailingWindDefinitions();
    for (auto * const & kWind : pWinds) {
        GameCore::DirectionTypes eDirection = GameCore::Definition::Utility::NameToDirectionType(
            GameCore::Utilities::MakeHash(kWind->GetDirectionType()));
        if (kWind->GetMinimumLatitude() <= iStormLatitude && kWind->GetMaximumLatitude() >= iStormLatitude) {
            kPotentialMoveDirections.push_back(eDirection, kWind->GetWeight());
        }
    }
    if (kPotentialMoveDirections.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
            &GameCore::Game::Instance::GetRandNum);
        eReturnValue = kPotentialMoveDirections.ChooseByWeight(&fcn, "Storm Direction Preview");
    } else {
        eReturnValue = static_cast<GameCore::DirectionTypes>(-1);
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x29712e0
int Manager::ScoreStormPlot(GameCore::Game::PossibleEvent & kEvent,
                            const GameCore::Map::Plot::Instance * pkCandidatePlot,
                            int iRequiredTiles, int iSpacing) const {
    GameCore::Game::Climate::PlotIndexVector vThrowaway;
    int iScore = FindRequiredTilesAroundPlot(pkCandidatePlot, static_cast<uint>(iRequiredTiles),
        [this, &kEvent](const GameCore::Map::Plot::Instance * pkPlot) {
            return IsTerrainValid(kEvent.m_eRandomEvent, pkPlot->GetTerrainType());
        }, vThrowaway) ? iSpacing + 1 : 0;
    if (iScore > 0) {
        int iDistance = GetStormModel().GetPreviousStormDistanceFromPlot(pkCandidatePlot->GetIndex());
        iScore += iDistance >= iSpacing ? 0 : iDistance - iSpacing;
    }
    return iScore;
}

// Linux XP2 RVA 0x2972030
int Manager::ScoreDroughtPlot(GameCore::Game::PossibleEvent & kEvent,
                              const GameCore::Map::Plot::Instance * pkCandidatePlot,
                              int iRequiredTiles, int iSpacing) const {
    GameCore::Game::Climate::PlotIndexVector vThrowaway;
    int iScore = FindRequiredTilesAroundPlot(pkCandidatePlot, static_cast<uint>(iRequiredTiles),
        [this, &kEvent](const GameCore::Map::Plot::Instance * pkPlot) {
            return IsValidDroughtTile(kEvent.m_eRandomEvent, pkPlot);
        }, vThrowaway) ? iSpacing + 1 : 0;
    if (iScore > 0) {
        int iDistance = GetDroughtModel().GetPreviousDroughtDistanceFromPlot(pkCandidatePlot->GetIndex());
        iScore += iDistance >= iSpacing ? 0 : iDistance - iSpacing;
    }
    return iScore;
}

// Linux XP2 RVA 0x2972170
int Manager::ScoreOneOffPlot(const GameCore::Game::PossibleEvent & kEvent,
                             const GameCore::Map::Plot::Instance * pkCandidatePlot,
                             int iRequiredTiles, int) const {
    GameCore::Game::Climate::PlotIndexVector vThrowaway;
    return FindRequiredTilesAroundPlot(pkCandidatePlot, static_cast<uint>(iRequiredTiles),
        [this, &kEvent](const GameCore::Map::Plot::Instance * pkPlot) {
            return IsValidOneOffTile(kEvent.m_eRandomEvent, pkPlot);
        }, vThrowaway);
}

// Linux XP2 RVA 0x296d840
int Manager::ChooseStormStartPlot(GameCore::Game::PossibleEvent & kEvent) {
    GameCore::Utilities::WeightedVector<int, 1> kPotentialStartPlots;
    const auto& pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto* pkEvent = pRandomEvents.Find(static_cast<uint>(kEvent.m_eRandomEvent));
    // XP2 reads iHexes at 0x296d876, then queries the event again for the radius.
    [[maybe_unused]] int iHexes = pkEvent->GetHexes();
    int iRequiredTiles = 2;
    if (pkEvent->GetHexes() <= 18) {
        iRequiredTiles = pkEvent->GetHexes() > 2;
    }
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    int iPlotCount = pkMap->GetPlotCount();
    for (int iPlotIndex = 0; iPlotIndex < iPlotCount; ++iPlotIndex) {
        const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iPlotIndex);
        int iSpacing = pkEvent->GetSpacing();
        int iWeight = ScoreStormPlot(kEvent, pkPlot, iRequiredTiles, iSpacing);
        if (iWeight > 0) {
            kPotentialStartPlots.push_back(iPlotIndex, iWeight);
        }
    }
    if (kPotentialStartPlots.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
            &GameCore::Game::Instance::GetRandNum);
        int iChosenPlot = kPotentialStartPlots.ChooseAtRandom(&fcn, "Pick Storm Start Plot");
        return iChosenPlot;
    }
    return -1;
}

// Linux XP2 RVA 0x296ed60
int Manager::ChooseDroughtStartPlot(GameCore::Game::PossibleEvent & kEvent) {
    GameCore::Utilities::WeightedVector<int, 1> kPotentialStartPlots;
    const auto& pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto* pkEvent = pRandomEvents.Find(static_cast<uint>(kEvent.m_eRandomEvent));
    int iRequiredTiles = pkEvent->GetHexes();
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    int iPlotCount = pkMap->GetPlotCount();
    for (int iPlotIndex = 0; iPlotIndex < iPlotCount; ++iPlotIndex) {
        const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iPlotIndex);
        int iSpacing = pkEvent->GetSpacing();
        int iWeight = ScoreDroughtPlot(kEvent, pkPlot, iRequiredTiles, iSpacing);
        if (iWeight > 0) {
            kPotentialStartPlots.push_back(iPlotIndex, iWeight);
        }
    }
    if (kPotentialStartPlots.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
            &GameCore::Game::Instance::GetRandNum);
        int iChosenPlot = kPotentialStartPlots.ChooseAtRandom(&fcn, "Pick Drought Start Plot");
        return iChosenPlot;
    }
    return -1;
}

// Linux XP2 RVA 0x296f860
int Manager::ChooseOneOffStartPlot(const GameCore::Game::PossibleEvent & kEvent) const {
    GameCore::Utilities::WeightedVector<int, 1> kPotentialStartPlots;
    const auto& pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto* pkEvent = pRandomEvents.Find(static_cast<uint>(kEvent.m_eRandomEvent));
    if (!pkEvent->IsGlobal()) {
        int iRequiredTiles = pkEvent->GetHexes();
        const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
        int iPlotCount = pkMap->GetPlotCount();
        for (int iPlotIndex = 0; iPlotIndex < iPlotCount; ++iPlotIndex) {
            const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iPlotIndex);
            int iSpacing = pkEvent->GetSpacing();
            int iWeight = ScoreOneOffPlot(kEvent, pkPlot, iRequiredTiles, iSpacing);
            if (iWeight > 0) {
                kPotentialStartPlots.push_back(iPlotIndex, iWeight);
            }
        }
        if (kPotentialStartPlots.size() > 0) {
            GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
                &GameCore::Game::Instance::GetRandNum);
            int iChosenPlot = kPotentialStartPlots.ChooseAtRandom(&fcn, "Pick One Off Start Plot");
            return iChosenPlot;
        }
        return -1;
    }
    return 0;
}

// Linux XP2 RVA 0x29713c0
bool Manager::FindRequiredTilesAroundPlot(
    const GameCore::Map::Plot::Instance * pkPlot, uint iRequiredTiles,
    std::function<bool (const GameCore::Map::Plot::Instance *)> f_ValidateSingleTile,
    GameCore::Game::Climate::PlotIndexVector & kFoundTiles) const {
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    kFoundTiles.clear();
    kFoundTiles.reserve(iRequiredTiles);
    if (f_ValidateSingleTile(pkPlot)) {
        switch (iRequiredTiles) {
        case 0:
            return false;
        case 1:
            kFoundTiles.push_back(pkPlot->GetIndex());
            return true;
        }
        const uint iRadius = static_cast<int>(std::floor(
            std::sqrt(12.0f * static_cast<float>(iRequiredTiles) - 3.0f) / 6.0f + 0.5f));
        const uint iInnerTileCount = 3 * iRadius * iRadius - 3 * iRadius + 1;
        eastl::vector<bool, eastl::allocator> aEligibleTiles;
        auto fProcessInnerTile = [&aEligibleTiles, &kFoundTiles, &f_ValidateSingleTile](
            const GameCore::Map::Plot::Instance * pkCandidatePlot) {
            bool bEligible = f_ValidateSingleTile(pkCandidatePlot);
            aEligibleTiles.push_back(bEligible);
            if (bEligible) {
                kFoundTiles.push_back(pkCandidatePlot->GetIndex());
            }
        };
        pkMap->IterateNeighbors(pkPlot, iRadius - 1, fProcessInnerTile);
        if (aEligibleTiles.size() != iInnerTileCount) {
            kFoundTiles.clear();
            return false;
        }
        for (bool& bEligible : aEligibleTiles) {
            if (!bEligible) {
                kFoundTiles.clear();
                return false;
            }
        }
        if (iRequiredTiles == iInnerTileCount) {
            return true;
        }
        aEligibleTiles.clear();
        eastl::vector<int, eastl::allocator> aRingTiles;
        auto fProcessOuterTile = [&aEligibleTiles, &aRingTiles, &f_ValidateSingleTile](
            const GameCore::Map::Plot::Instance * pkCandidatePlot) {
            const bool bEligible = f_ValidateSingleTile(pkCandidatePlot);
            aEligibleTiles.push_back(bEligible);
            aRingTiles.push_back(pkCandidatePlot->GetIndex());
        };
        pkMap->IterateRingClockwise(pkPlot, iRadius, fProcessOuterTile);
        const uint iRingSize = 6 * iRadius;
        if (aEligibleTiles.size() != iRingSize) {
            kFoundTiles.clear();
            return false;
        }
        iRequiredTiles -= iInnerTileCount;
        GameCore::Game::Climate::PlotIndexVector aCurrentRun;
        GameCore::Game::Climate::PlotIndexVector aPrefix;
        for (uint i = 0; i < aEligibleTiles.size(); ++i) {
            if (aEligibleTiles[i]) {
                if (aCurrentRun.size() == i) {
                    aPrefix.push_back(aRingTiles[i]);
                }
                aCurrentRun.push_back(aRingTiles[i]);
                if (aCurrentRun.size() == iRequiredTiles) {
                    break;
                }
            } else {
                aCurrentRun.clear();
            }
        }
        if (aCurrentRun.size() == iRequiredTiles) {
            for (int iPlotIndex : aCurrentRun) {
                kFoundTiles.push_back(iPlotIndex);
            }
            return true;
        }
        if (aCurrentRun.size() + aPrefix.size() >= iRequiredTiles) {
            for (int iPlotIndex : aCurrentRun) {
                kFoundTiles.push_back(iPlotIndex);
            }
            // XP2 tests only the first tile across the ring boundary.
            for (int iPlotIndex : aPrefix) {
                if (kFoundTiles.size() < iRequiredTiles) {
                    kFoundTiles.push_back(iPlotIndex);
                    return true;
                }
                break;
            }
        }
    }
    kFoundTiles.clear();
    return false;
}

// Linux XP2 RVA 0x296c4c0
int Manager::GetFloodBarrierCostMultiplier(const GameCore::City::Instance * pkCity,
                                           int iMultiplierPerTile,
                                           int iMultiplierPerSeaLevel) const {
    int iReturnValue = 0;
    if (iMultiplierPerTile > 0) {
        int iNumLowlandTiles = 0;
        GameCore::Player::CityID kCityID = pkCity->GetComponentID();
        GameCore::Map::Terrain::CoastalLowlandDataHandler & kCoastalLowlands =
            GameCore::Map::Terrain::Manager::Edit().EditCoastalLowlands();
        auto countLowland = [kCityID, &iNumLowlandTiles](GameCore::PlotCoord kLocation) {
            const GameCore::Map::Plot::Instance * pkPlot =
                GameCore::Map::GetInstance().GetPlot(kLocation);
            if (pkPlot != nullptr && pkPlot->GetCityAttributes().GetOwningCity() == kCityID &&
                GameCore::Map::Terrain::Manager::Get().GetCoastalLowlandType(pkPlot->GetIndex()) !=
                    static_cast<GameCore::CoastalLowlandTypes>(-1)) {
                ++iNumLowlandTiles;
            }
        };
        kCoastalLowlands.EnumerateCityCoastalLowlands(kCityID, countLowland);
        iReturnValue = iMultiplierPerTile * iNumLowlandTiles;
    }
    int iSeaLevel = GetSeverityForLastSeaLevelEvent() + 1;
    iReturnValue = iSeaLevel * iReturnValue * iMultiplierPerSeaLevel;
    return iReturnValue;
}

// Linux XP2 RVA 0x29710f0
int Manager::GetNextStormPlot(GameCore::Game::PossibleEvent & kEvent,
                              int iCurrentLocation, int & iMovesRemaining) {
    int iMoveToLocation = -1;
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iCurrentLocation);
    GameCore::Utilities::WeightedVector<int, 1> kPotentialMovePlots;
    int iStormLatitude = pkMap->GetPlotLatitude(pkPlot->GetX(), pkPlot->GetY());
    const auto & pWinds = GameCore::Definitions::GetPrevailingWindDefinitions();
    for (auto * const & kWind : pWinds) {
        if (kWind->GetMinimumLatitude() <= iStormLatitude &&
            kWind->GetMaximumLatitude() >= iStormLatitude) {
            const GameCore::Map::Plot::Instance * pkMoveTo =
                pkMap->GetAdjacentPlot(pkPlot->GetLocation(), GameCore::Definition::Utility::NameToDirectionType(
            GameCore::Utilities::MakeHash(kWind->GetDirectionType())));
            if (pkMoveTo != nullptr) {
                kPotentialMovePlots.push_back(pkMoveTo->GetIndex(), kWind->GetWeight());
            }
        }
    }
    if (kPotentialMovePlots.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
            &GameCore::Game::Instance::GetRandNum);
        iMoveToLocation = kPotentialMovePlots.ChooseByWeight(&fcn, "Storm Direction");
        int iMoveCost = 1;
        if (!IsTerrainValid(kEvent, pkMap->GetPlot(iMoveToLocation)->GetTerrainType())) {
            iMoveCost = 2;
        }
        if (iMoveCost > iMovesRemaining) {
            return -1;
        }
        iMovesRemaining -= iMoveCost;
    }
    return iMoveToLocation;
}

// Linux XP2 RVA 0x2970890
int Manager::PopulatePossibleEvents(GameCore::RealismSettingTypes eRealism,
                                    GameCore::RandomEventTypes eEvent, float fOccurrences,
                                    GameCore::Game::PossibleEventList * pkEventList,
                                    GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList,
                                    int & iClimateIncreasedWeight) const {
    int iWeightAllocated = 0;
    int iGameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const GameCore::Definition::RandomEvent * pkEvent =
        pRandomEvents.Find(static_cast<uint>(eEvent));
    if (pkEvent != nullptr && fOccurrences > 0.0f) {
        GameCore::Game::PossibleEvent kNewEvent;
        kNewEvent.m_eRandomEvent = eEvent;
        kNewEvent.m_eRiver = static_cast<GameCore::NamedRiverTypes>(-1);
        kNewEvent.m_eVolcano = static_cast<GameCore::NamedVolcanoTypes>(-1);
        kNewEvent.m_eNaturalWonderVolcano = static_cast<GameCore::FeatureTypes>(-1);
        kNewEvent.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(pkEvent->GetSeverity());
        pkEventList->push_back(kNewEvent);
        int iWeight = GetScaledWeightForMap(static_cast<int>(fOccurrences * 10.0f));
        int iThisClimateBoost = static_cast<int>(
            static_cast<float>(iWeight) * pkEvent->GetChanceIncreasePerDegree() *
            Manager::Get().GetTemperatureChange());
        iThisClimateBoost /= 100;
        iWeightAllocated = iWeight + iThisClimateBoost;
        GameCore::Game::PossibleEvent * pkMostRecentEvent = &pkEventList->back();
        int iEventIndex = static_cast<int>(pkEventList->size()) - 1;
        pkWeightedList->push_back(iEventIndex, iWeightAllocated);
        iClimateIncreasedWeight += iThisClimateBoost;
    }
    return iWeightAllocated;
}

// Linux XP2 RVA 0x29719e0
::String::Basic Manager::GetDirectionString(GameCore::DirectionTypes eDirection) {
    switch (eDirection) {
    case DirectionTypes::DIRECTION_NORTHEAST: return "LOC_DIRECTION_NORTH_EAST";
    case DirectionTypes::DIRECTION_EAST: return "LOC_DIRECTION_EAST";
    case DirectionTypes::DIRECTION_SOUTHEAST: return "LOC_DIRECTION_SOUTH_EAST";
    case DirectionTypes::DIRECTION_SOUTHWEST: return "LOC_DIRECTION_SOUTH_WEST";
    case DirectionTypes::DIRECTION_WEST: return "LOC_DIRECTION_WEST";
    case DirectionTypes::DIRECTION_NORTHWEST: return "LOC_DIRECTION_NORTH_WEST";
    default: return "";
    }
}

// Linux XP2 RVA 0x2971a50
GameCore::PlayerTypes Manager::GetStormNearestPlayer(int iPlotIndex) {
    GameCore::PlayerTypes eReturnValue;
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iPlotIndex);
    if (pkPlot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) &&
        GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).IsMajor()) {
        return pkPlot->GetOwner();
    }
    int iBestDistance = 0x7fffffff;
    GameCore::City::Instance * pkBestCity = nullptr;
    for (GameCore::Player::Instance * const & majorCiv :
         GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        GameCore::City::Instance * pkCity =
            majorCiv->GetCities().FindClosest(pkPlot, false, static_cast<GameCore::PlayerTypes>(-1));
        if (pkCity != nullptr) {
            const GameCore::PlotCoord kPlotLocation = pkPlot->GetLocation();
            int iDistance = pkMap->GetPlotDistance(kPlotLocation, pkCity->GetLocation());
            if (iDistance < iBestDistance) {
                iBestDistance = iDistance;
                pkBestCity = pkCity;
            }
        }
    }
    if (pkBestCity != nullptr) {
        return pkBestCity->GetOwner();
    }
    GameCore::PlayerTypes eBestPlayer = static_cast<GameCore::PlayerTypes>(-1);
    for (GameCore::Player::Instance * const & majorCiv :
         GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        const GameCore::PlotCoord kPlotLocation = pkPlot->GetLocation();
        int iDistance = pkMap->GetPlotDistance(
            kPlotLocation, majorCiv->GetStartingValues().GetLocation());
        if (iDistance < iBestDistance) {
            eBestPlayer = majorCiv->GetID();
            iBestDistance = iDistance;
        }
    }
    eReturnValue = eBestPlayer;
    return eReturnValue;
}

// Linux XP2 RVA 0x296daf0
::String::Basic Manager::GetStormName(int iPlotIndex) {
    ::String::Basic szReturnValue;
    GameCore::PlayerTypes ePlayer = GetStormNearestPlayer(iPlotIndex);
    if (ePlayer != GameCore::PlayerTypes::NO_PLAYER) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
            &GameCore::Game::Instance::GetRandNum);
        GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::EditPlayer(ePlayer);
        szReturnValue = kPlayer.EditNameManager().GetNextCitizenName(
            &fcn, static_cast<GameCore::DiplomaticSourceTypes>(0));
    }
    return szReturnValue;
}

// Linux XP2 RVA 0x296eea0
::String::Basic Manager::GetDroughtName(int iPlotIndex) {
    ::String::Basic szReturnValue;
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    int iBestDistance = 0x7fffffff;
    GameCore::City::Instance * pkBestCity = nullptr;
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iPlotIndex);
    for (GameCore::Player::Instance * const & player : GameCore::Player::Manager::GetInstance().GetAlive()) {
        GameCore::City::Instance * pkCity =
            player->GetCities().FindClosest(pkPlot, false, static_cast<GameCore::PlayerTypes>(-1));
        if (pkCity != nullptr) {
            int iDistance = pkMap->GetPlotDistance(pkPlot->GetLocation(), pkCity->GetLocation());
            if (iDistance < iBestDistance) {
                pkBestCity = pkCity;
                iBestDistance = iDistance;
            }
        }
    }
    if (pkBestCity != nullptr) {
        szReturnValue = pkBestCity->GetName();
    } else if (pkPlot->GetContinentType() != static_cast<GameCore::ContinentTypes>(-1)) {
        const auto & pContinents = GameCore::Definitions::GetContinentDefinitions();
        const GameCore::Definition::Continent * pkContinent =
            pContinents.Find(static_cast<uint>(pkPlot->GetContinentType()));
        if (pkContinent != nullptr) {
            szReturnValue = pkContinent->GetDescription();
        }
    }
    return szReturnValue;
}

// Linux XP2 RVA 0x296ae80
const GameCore::Game::Climate::Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x296aea0
GameCore::Game::Climate::Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x296aec0
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x296b0e0
void Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    m_kValues.EditValues().Initialize();
}

// Linux XP2 RVA 0x296b110
void Manager::Reset() {
    Manager::Initialize(m_pkParent);
}

} // namespace GameCore::Game::Climate

// Linux XP2 RVA 0x296b120
bool GameCore::Game::Climate::Manager::RestoreVisualState(Component::VisualStateSequence sequence) {
    if (sequence != Component::VisualStateSequence::PostPlayer) return true;
    for (auto id : m_kValues.EditValues().m_aActiveStorms) {
        const auto* storm = m_kValues.GetStormByID(id);
        if (storm) {
            Reporting::Event::Send(0x13b135e4u,
                Reporting::Value(0x57c6edu, id.GetID()),
                Reporting::Value(0x8c468e3cu, Map::GetInstance().GetPlotXY(storm->m_iCurrentPlot)),
                Reporting::Value(0xd6fcf3e4u, static_cast<int>(
                    Context::Globals::GetMap()->GetPlayerVisibility().GetVisibility(
                        Context::Globals::GetLocalObserver()).GetRevealedState(storm->m_iCurrentPlot))));
        }
    }
    for (auto id : m_kValues.EditValues().m_aActiveDroughts) {
        const auto* drought = m_kValues.GetDroughtByID(id);
        if (drought) {
            Reporting::Event::Send(0x07f2abd3u,
                Reporting::Value(0x57c6edu, id.GetID()),
                Reporting::Value(0x8c468e3cu, Map::GetInstance().GetPlotXY(drought->m_iCurrentPlot)),
                Reporting::Value(0xd6fcf3e4u, static_cast<int>(
                    Context::Globals::GetMap()->GetPlayerVisibility().GetVisibility(
                        Context::Globals::GetLocalObserver()).GetRevealedState(drought->m_iCurrentPlot))));
        }
    }
    return true;
}

// Linux XP2 RVA 0x2972a40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::Storm & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2972a90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::Drought & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2972ae0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::OneOff & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2967930
void Manager::PostUnserialize() {
    InitializeLists();
}

// Linux XP2 RVA 0x2969d50
bool ClimateData::HaveActiveDrought() const {
    return m_aActiveDroughts.size() != 0;
}

// Linux XP2 RVA 0x2969d70
GameCore::DroughtID ClimateData::GetFirstActiveDrought() const {
    return HaveActiveDrought() ? m_aActiveDroughts[0] : DroughtID();
}

// Linux XP2 RVA 0x2969dc0
GameCore::DroughtID ClimateData::GetNextActiveDrought(const GameCore::DroughtID kID) const {
    for (auto it = m_aActiveDroughts.begin(); it != m_aActiveDroughts.end(); ++it) {
        if (*it == kID) {
            if (++it != m_aActiveDroughts.end()) return *it;
            break;
        }
    }
    return DroughtID();
}

// Linux XP2 RVA 0x296a380
const GameCore::Game::Climate::Drought * ClimateData::GetDroughtByIndex(int iDroughtIndex) const {
    if (iDroughtIndex < 0 || iDroughtIndex >= static_cast<int>(m_aDroughts.get().size())) return nullptr;
    return &m_aDroughts.get()[iDroughtIndex];
}

// Linux XP2 RVA 0x296a4f0
bool ClimateData::IsDroughtActive(const GameCore::DroughtID kID) const {
    const auto* drought = GetDroughtByID(kID);
    return drought && drought->IsActive();
}

// Linux XP2 RVA 0x296a780
const GameCore::Game::Climate::OneOff * ClimateData::GetOneOffByIndex(int iOneOffIndex) const {
    if (iOneOffIndex < 0 || iOneOffIndex >= static_cast<int>(m_aOneOffs.get().size())) return nullptr;
    return &m_aOneOffs.get()[iOneOffIndex];
}

// Linux XP2 RVA 0x296a9a0
GameCore::Game::Climate::Storm * ClimateDataHandler::EditStormByIndex(int iStormIndex) {
    if (iStormIndex < 0 || iStormIndex >= static_cast<int>(m_aStorms.get().size())) return nullptr;
    return &m_aStorms.edit()[iStormIndex];
}

// Linux XP2 RVA 0x296aa00
GameCore::Game::Climate::Storm * ClimateDataHandler::EditActiveStormByIndex(int iStormIndex) {
    if (static_cast<uint>(iStormIndex) >= m_aActiveStorms.size()) return nullptr;
    return EditStormByID(m_aActiveStorms[iStormIndex]);
}

// Linux XP2 RVA 0x296aa60
GameCore::Game::Climate::Storm * ClimateDataHandler::EditStormByID(const GameCore::StormID kID) {
    if (kID.GetID() < 0 || kID.GetID() >= m_aStorms.get().size()) return nullptr;
    return &m_aStorms.edit()[kID.GetID()];
}

// Linux XP2 RVA 0x296ab80
GameCore::Game::Climate::Drought * ClimateDataHandler::EditDroughtByIndex(int iDroughtIndex) {
    if (iDroughtIndex < 0 || iDroughtIndex >= static_cast<int>(m_aDroughts.get().size())) return nullptr;
    return &m_aDroughts.edit()[iDroughtIndex];
}

// Linux XP2 RVA 0x296abe0
GameCore::Game::Climate::Drought * ClimateDataHandler::EditActiveDroughtByIndex(int iDroughtIndex) {
    if (static_cast<uint>(iDroughtIndex) >= m_aActiveDroughts.size()) return nullptr;
    return EditDroughtByID(m_aActiveDroughts[iDroughtIndex]);
}

// Linux XP2 RVA 0x296ac40
GameCore::Game::Climate::Drought * ClimateDataHandler::EditDroughtByID(const GameCore::DroughtID kID) {
    if (kID.GetID() < 0 || kID.GetID() >= m_aDroughts.get().size()) return nullptr;
    return &m_aDroughts.edit()[kID.GetID()];
}

// Linux XP2 RVA 0x296ad60
GameCore::Game::Climate::OneOff * ClimateDataHandler::EditOneOffByID(const GameCore::OneOffID kID) {
    if (kID.GetID() < 0 || kID.GetID() >= m_aOneOffs.get().size()) return nullptr;
    return &m_aOneOffs.edit()[kID.GetID()];
}

} // namespace GameCore::Game::Climate

// Linux XP2 RVA 0x296b100
void GameCore::Game::Climate::Manager::Uninitialize() {
}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x296fae0
::String::Basic Manager::GetOneOffName(int iPlotIndex) {
    return GetDroughtName(iPlotIndex);
}

// Linux XP2 RVA 0x2972150
void Manager::InitializeLists() {
    m_kValues.EditValues().InitializeLists();
}

} // namespace GameCore::Game::Climate
