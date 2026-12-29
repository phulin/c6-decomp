#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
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
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/RandomEvents.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.parts/NamedRiver.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.parts/NamedRiver.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiverCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Floodplain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2Maintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/BuildingPower.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2Value.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.parts/RandomEvent_Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EraParameters.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Floodplain.parts/Feature_Floodplain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiverCivilization.parts/NamedRiverCivilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.parts/RandomEvent_Damage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.parts/RandomEvent_Yield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/AtmosphereModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/DroughtModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOffModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/SeaLevelModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/StormModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/Instance.auto.inl"
#include <algorithm>

namespace Serialization {

static const int RiverFlood_CurrentVersion = 5;

// Linux XP2 RVA 0x2de3dd0
OStream& operator<<(OStream& stream, const GameCore::Map::River::Flood& value) {
    stream << RiverFlood_CurrentVersion;
    stream << value.m_iTurn;
    stream << value.m_iDuration;
    EnumToStream(stream, value.m_eSeverity);
    stream << value.m_bMitigated;
    return stream;
}

// Linux XP2 RVA 0x2de3e30
IStream& operator>>(IStream& stream, GameCore::Map::River::Flood& value) {
    int version;
    stream >> version;
    stream >> value.m_iTurn;
    ReadVersioned(stream, value.m_iDuration, version, 4, 1);
    EnumFromStream(stream, value.m_eSeverity);
    ReadVersioned(stream, value.m_bMitigated, version, 5, false);
    return stream;
}

} // namespace Serialization

namespace GameCore::Map::River {

const int RiverInstance_CurrentVersion = 4;

// Linux XP2 RVA 0x2de40d0
void Instance::StoreRiverFloodingData() {
    const auto& randomEvents = Game::RandomEvents::Get();
    const FixedPointT<8> expectedTurns(randomEvents.GetExpectedGameTurns());
    const auto realism = Context::Globals::GetConfiguration()->GetRealism();
    const FixedPointT<8> zero(0);
    const auto& definitions = Definitions::GetRandomEventDefinitions();
    for (const auto& randomEvent : definitions) {
        if (!randomEvent || randomEvent->GetEffectOperatorTypeHash() != 0x4916dab4u) continue;
        const int severity = randomEvent->GetSeverity();
        while (severity >= static_cast<int>(m_floodPeriodsBySeverity.size())) {
            m_floodPeriodsBySeverity.push_back(FixedPointT<8>(-1));
            m_floodChanceBySeverity.push_back(FixedPointT<8>(0));
        }
        const float frequency = randomEvents.GetFrequency(realism,
            static_cast<RandomEventTypes>(randomEvent->GetCollectionIndex()));
        if (!(frequency > 0.0f)) continue;
        m_floodPeriodsBySeverity[severity] = expectedTurns / FixedPointT<8>(frequency);
        m_floodChanceBySeverity[severity] = FixedPointT<8>(100) / m_floodPeriodsBySeverity[severity];
    }
}

// Linux XP2 RVA 0x2de4080
int Instance::GetFloods(RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (const auto& event : m_aFloods)
        if (static_cast<int>(eSeverity) < 0 || event.m_eSeverity == eSeverity) ++count;
    return count;
}

// Linux XP2 RVA 0x2de4800
int Instance::GetRiverEdgeIndex(int iPlotIndex, DirectionTypes eDirection) const {
    return GetRiverEdgeIndex(iPlotIndex, Map::Get().GetAdjacentPlotIndex(iPlotIndex, eDirection));
}

// Linux XP2 RVA 0x2de4760
bool Instance::IsEdgeInRiver(int iPlotIndex1, int iPlotIndex2) const {
    if (!IsPlotInRiver(iPlotIndex1) || !IsPlotInRiver(iPlotIndex2)) return false;
    for (auto edge : m_aRiverEdgeList) {
        if ((edge.x == iPlotIndex1 && edge.y == iPlotIndex2) ||
            (edge.x == iPlotIndex2 && edge.y == iPlotIndex1)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2de4830
int Instance::GetRiverEdgeIndex(int iPlotIndex1, int iPlotIndex2) const {
    if (!IsPlotInRiver(iPlotIndex1) || !IsPlotInRiver(iPlotIndex2)) return -1;
    int index = 0;
    for (auto edge : m_aRiverEdgeList) {
        if ((edge.x == iPlotIndex1 && edge.y == iPlotIndex2) ||
            (edge.x == iPlotIndex2 && edge.y == iPlotIndex1)) return index;
        ++index;
    }
    return -1;
}

// Linux XP2 RVA 0x2de4960
bool Instance::InsertEdge(int iPlotIndex1, int iPlotIndex2, int iIndex) {
    if (!IsEdgeInRiver(iPlotIndex1, iPlotIndex2)) {
        PlotCoord edge(iPlotIndex1, iPlotIndex2);
        int index = m_aRiverEdgeList.size();
        m_aRiverEdgeList.push_back(edge);
        if (index > iIndex) {
            for (; index > iIndex; --index) m_aRiverEdgeList[index] = m_aRiverEdgeList[index - 1];
            m_aRiverEdgeList[iIndex] = edge;
        }
        RebuildPlotList();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2de4a90
bool Instance::RemoveEdge(int iPlotIndex1, int iPlotIndex2) {
    for (auto it = m_aRiverEdgeList.begin(); it != m_aRiverEdgeList.end(); ++it) {
        if ((it->x == iPlotIndex1 && it->y == iPlotIndex2) ||
            (it->x == iPlotIndex2 && it->y == iPlotIndex1)) {
            m_aRiverEdgeList.erase(it);
            RebuildPlotList();
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2de4a10
void Instance::RebuildPlotList() {
    m_aPlotIndices.clear();
    for (auto edge : m_aRiverEdgeList) {
        AddPlot(edge.x);
        AddPlot(edge.y);
    }
}

// Linux XP2 RVA 0x2de3ee0
void Instance::Write(Serialization::OStream& out) const {
    out << RiverInstance_CurrentVersion;
    out << m_eRiver;
    out << m_iRiverID;
    out << m_aPlotIndices;
    out << m_aFloodplainIndices;
    out << m_uiDiscoveringCivHash;
    out << m_szCustomName;
    out << m_aFloods;
    out << m_aRiverEdgeList;
    out << m_floodPeriodsBySeverity;
    out << m_floodChanceBySeverity;
}

// Linux XP2 RVA 0x2de3fa0
void Instance::Read(Serialization::IStream& in) {
    int version;
    in >> version;
    in >> m_eRiver;
    in >> m_iRiverID;
    in >> m_aPlotIndices;
    in >> m_aFloodplainIndices;
    in >> m_uiDiscoveringCivHash;
    in >> m_szCustomName;
    in >> m_aFloods;
    if (version >= 4) in >> m_aRiverEdgeList;
    Serialization::ReadVersioned(in, m_floodPeriodsBySeverity, version, 2, m_floodPeriodsBySeverity);
    Serialization::ReadVersioned(in, m_floodChanceBySeverity, version, 2, m_floodChanceBySeverity);
}

// Linux XP2 RVA 0x2de4690
bool Instance::IsPlotInRiver(int iPlotIndex) const {
    return Manager::Get().IsPlotInRiverID(GetID(), iPlotIndex);
}

// Linux XP2 RVA 0x2de4c00
RiverDataModel::RiverDataModel(FAutoArchive & kParentArchive)
    : m_NextRiverID(AutoVariableString("m_NextRiverID"), kParentArchive),
      m_aRiverPlots(AutoVariableString("m_aRiverPlots"), kParentArchive),
      m_aRiverFloodPlains(AutoVariableString("m_aRiverFloodPlains"), kParentArchive) {}

// Linux XP2 RVA 0x2de4d20
// Linux XP2 RVA 0x2de4dd0
RiverDataModel::~RiverDataModel() {
    ClearRivers();
}

} // namespace GameCore::Map::River

namespace GameCore::Map {

// Linux XP2 RVA 0x2de4e50
uint River::RiverDataModel::GetNumRivers() const {
    return m_aRivers.size();
}

// Linux XP2 RVA 0x2de5c40
bool River::RiverDataModel::CanBeFlooded(int iPlotIndex) const {
    return River::RiverDataModel::GetRiverForFloodplain(iPlotIndex) != static_cast<NamedRiverTypes>(-1);
}

} // namespace GameCore::Map

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de53f0
Localization::String RiverDataModel::GetRiverNameString(int iPlotIndex) const {
    const auto & kRivers = GameCore::Definitions::GetNamedRiverDefinitions();
    Localization::String szReturnValue;
    if (iPlotIndex >= 0 && iPlotIndex < static_cast<int>(m_aRiverPlots.get().Size())) {
        const NamedRiverTypes eFloodableRiver = RiverDataModel::GetRiverForFloodplain(iPlotIndex);
        if (eFloodableRiver != static_cast<NamedRiverTypes>(-1)) {
            szReturnValue = Localization::Lookup(
                kRivers.Find(static_cast<uint32_t>(eFloodableRiver))->GetName());
        } else {
            bool bAddedOne = false;
            for (const RiverID & riverId : m_aRiverPlots.get()[iPlotIndex]) {
                const Instance * pkRiver = GetRiverByID(riverId);
                if (!pkRiver) continue;
                Localization::String szNextName;
                if (pkRiver->GetType() == static_cast<NamedRiverTypes>(-1)) continue;
                if (pkRiver->GetCustomName().GetLength() > 0) {
                    szNextName = pkRiver->GetCustomName().c_str();
                } else {
                    const auto * pkRiverDef = kRivers.Find(static_cast<uint32_t>(pkRiver->GetType()));
                    if (pkRiverDef) {
                        szNextName = static_cast<const Localization::String &>(Localization::Lookup(pkRiverDef->GetName()));
                    }
                }

                if (!bAddedOne) {
                    szReturnValue = szNextName;
                    bAddedOne = true;
                } else {
                    Localization::String szTemp(szReturnValue);
                    szReturnValue = static_cast<const Localization::String &>(
                        Localization::Lookup("LOC_RIVER_CONCATENATION_STRING"));
                    szReturnValue << szTemp;
                    szReturnValue << szNextName;
                }
            }
        }
    }
    return szReturnValue;
}

// Linux XP2 RVA 0x2de5700
Localization::String RiverDataModel::GetRiverName(NamedRiverTypes eRiver) const {
    Localization::String szReturnValue;
    for (const Instance * pkRiver : m_aRivers) {
        if (pkRiver->GetType() == eRiver) {
            if (pkRiver->GetCustomName().GetLength() > 0) {
                szReturnValue = pkRiver->GetCustomName().c_str();
            } else {
                const auto & kRivers = GameCore::Definitions::GetNamedRiverDefinitions();
                const auto * pkRiverDef = kRivers.Find(static_cast<uint32_t>(pkRiver->GetType()));
                if (pkRiverDef) {
                    szReturnValue = Localization::Lookup(pkRiverDef->GetName());
                }
            }
        }
    }
    return szReturnValue;
}

// Linux XP2 RVA 0x2de5930
GameCore::PlotCoord RiverDataModel::GetFloodplainLocation(NamedRiverTypes eRiver) const {
    GameCore::PlotCoord result;
    auto river = m_aRivers.begin();
    const auto end = m_aRivers.end();
    while (river != end) {
        const Instance * current = *river;
        if (current->GetType() == eRiver && current->GetFloodplains().size()) {
            const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
            result = map->GetPlot(current->GetFloodplains()[0])->GetLocation();
            break;
        }
        ++river;
    }
    return result;
}

// Linux XP2 RVA 0x2de5c70
bool RiverDataModel::HasDistrictOnFloodplain(DistrictTypes eDistrict, NamedRiverTypes eRiver,
        bool bMustBeCompleted, PlayerTypes eFilterByPlayer, PlayerTypes & eOwningPlayer) const {
    const Instance * pkRiver = GetRiver(eRiver);
    if (pkRiver) {
        if (!pkRiver->IsFloodable()) return true;

        for (int iPlotIndex : pkRiver->GetFloodplains()) {
            const auto * pkPlot = GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
            const DistrictTypes eRiverDistrict = pkPlot->GetDistrictType();
            if (eRiverDistrict != eDistrict) continue;
            if (eFilterByPlayer != static_cast<PlayerTypes>(-1) && pkPlot->GetOwner() != eFilterByPlayer) continue;

            const auto * pkDistrict = GameCore::City::CManager::GetDistrict(
                    pkPlot->GetCityAttributes().GetDistrict());
            if (!pkDistrict) continue;
            if (bMustBeCompleted) {
                if (!pkDistrict->IsComplete()) continue;
                if (pkDistrict->IsPillaged()) continue;
            }

            eOwningPlayer = pkDistrict->GetOwner();
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2de5da0
bool RiverDataModel::HasWonderOnFloodplain(BuildingTypes eBuilding, NamedRiverTypes eRiver,
        bool, PlayerTypes eFilterByPlayer, PlayerTypes & eOwningPlayer) const {
    const Instance * pkRiver = GetRiver(eRiver);
    if (pkRiver) {
        if (!pkRiver->IsFloodable()) return true;

        for (int iPlotIndex : pkRiver->GetFloodplains()) {
            const auto * pkPlot = GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
            const BuildingTypes eRiverBuilding = pkPlot->GetCityAttributes().GetWonderType();
            if (eRiverBuilding != eBuilding) continue;
            if (eFilterByPlayer != static_cast<PlayerTypes>(-1) && pkPlot->GetOwner() != eFilterByPlayer) continue;

            const auto & kCityAttributes = GameCore::City::CManager::GetAttributes(pkPlot);
            const auto * pkDistrict = GameCore::City::CManager::GetDistrict(
                    pkPlot->GetCityAttributes().GetDistrict());
            if (!pkDistrict) continue;
            if (pkDistrict->IsPillaged()) continue;
            if (kCityAttributes.IsWonderComplete()) {
                eOwningPlayer = pkDistrict->GetOwner();
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2de5ee0
bool RiverDataModel::AvoidsRandomEvent(int iPlotIndex, RandomEventTypes eEvent) const {
    auto&& v_ = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * definition = v_.Find(static_cast<uint32_t>(eEvent));
    if (definition) {
        const auto * plot = GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
        if (plot) {
            const auto & players = GameCore::Player::Manager::GetInstance().GetAliveMajors();
            auto player = players.begin();
            const auto end = players.end();
            while (player != end) {
                if ((*player)->GetID() == plot->GetOwner())
                    return (*player)->GetAvoidedRandomEvents(eEvent);
                ++player;
            }
            return false;
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2de5fe0
FixedPoint RiverDataModel::GetFloodPeriod(int iPlotIndex, int iMinSeverity) const {
    FixedPoint total(0);
    if (iPlotIndex >= 0 && iPlotIndex < static_cast<int>(m_aRiverPlots.get().Size())) {
        for (RiverID id : m_aRiverFloodPlains.get()[iPlotIndex]) {
            const Instance * river = GetRiverByID(id);
            if (!river || !river->IsPlotFloodable(iPlotIndex)) continue;

            const auto & periods = river->GetFloodPeriods();
            if (static_cast<int>(periods.size()) < iMinSeverity) continue;
            auto period = periods.begin() + iMinSeverity;
            while (period < periods.end()) {
                total += FixedPoint(100) / *period;
                ++period;
            }
        }
    }
    if (total > FixedPoint(0)) return FixedPoint(100) / total;
    return FixedPoint(-1);
}

// Linux XP2 RVA 0x2de4e60
NamedRiverTypes RiverDataModel::GetRiverTypeAtIndex(uint uiIndex) const {
    return uiIndex < m_aRivers.size() ? m_aRivers[uiIndex]->GetType() : static_cast<NamedRiverTypes>(-1);
}

// Linux XP2 RVA 0x2de4ea0
RiverID RiverDataModel::GetRiverIDAtIndex(uint uiIndex) const {
    return uiIndex < m_aRivers.size() ? m_aRivers[uiIndex]->GetID() : -1;
}

// Linux XP2 RVA 0x2de4fc0
const Instance * RiverDataModel::GetRiverByIndex(uint uiIndex) const {
    return uiIndex < m_aRivers.size() ? m_aRivers[uiIndex] : nullptr;
}

// Linux XP2 RVA 0x2de58b0
PlotIndexPairVectorPtr RiverDataModel::GetRiverEdgesAtIndex(uint uiIndex) const {
    return uiIndex < m_aRivers.size() ? &m_aRivers[uiIndex]->GetEdges() : nullptr;
}

// Linux XP2 RVA 0x2de58f0
PlotIndexVectorPtr RiverDataModel::GetRiverPlotsAtIndex(uint uiIndex) const {
    return uiIndex < m_aRivers.size() ? &m_aRivers[uiIndex]->GetPlots() : nullptr;
}

// Linux XP2 RVA 0x2de5a70
PlotIndexVectorPtr RiverDataModel::GetFloodplainPlotsAtIndex(uint uiIndex) const {
    return uiIndex < m_aRivers.size() ? &m_aRivers[uiIndex]->GetFloodplains() : nullptr;
}

// Linux XP2 RVA 0x2de4ee0
int RiverDataModel::GetRiverIndexByID(RiverID kID) const {
    for (uint i = 0; i < m_aRivers.size(); ++i)
        if (m_aRivers[i]->GetID() == kID) return i;
    return -1;
}

// Linux XP2 RVA 0x2de4f50
const Instance * RiverDataModel::GetRiver(NamedRiverTypes eRiver) const {
    auto river = m_aRivers.begin();
    while (river != m_aRivers.end()) {
        if ((*river)->GetType() == eRiver) return *river;
        ++river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de5080
Instance * RiverDataModel::EditRiverByID(RiverID riverID) {
    for (auto* river : m_aRivers)
        if (river->GetID() == riverID) return river;
    return nullptr;
}

// Linux XP2 RVA 0x2de5b50
const Instance * RiverDataModel::GetRiverInstanceForFloodplain(int iPlotIndex) const {
    for (auto* river : m_aRivers)
        if (river->IsPlotInFloodplain(iPlotIndex)) return river;
    return nullptr;
}

// Linux XP2 RVA 0x2de5830
PlotIndexPairVectorPtr RiverDataModel::GetRiverEdges(NamedRiverTypes eRiver) const {
    for (auto* river : m_aRivers)
        if (river->GetType() == eRiver && river->GetEdges().size()) return &river->GetEdges();
    return nullptr;
}

// Linux XP2 RVA 0x2de59f0
PlotIndexVectorPtr RiverDataModel::GetFloodplainPlots(NamedRiverTypes eRiver) const {
    for (auto* river : m_aRivers)
        if (river->GetType() == eRiver && river->GetFloodplains().size()) return &river->GetFloodplains();
    return nullptr;
}

// Linux XP2 RVA 0x2de50e0
NamedRiverTypesVector RiverDataModel::GetRiverTypes(int iPlotIndex) const {
    NamedRiverTypesVector types;
    if (iPlotIndex >= 0 && iPlotIndex < static_cast<int>(m_aRiverPlots.get().Size())) {
        for (const RiverID & riverId : m_aRiverPlots.get()[iPlotIndex]) {
            const Instance * pkRiver = GetRiverByID(riverId);
            if (pkRiver) types.push_back(pkRiver->GetType());
        }
    }
    return types;
}

// Linux XP2 RVA 0x2de51a0
const RiverIDVector & RiverDataModel::GetRiverIDs(int iPlotIndex) const {
    if (iPlotIndex >= 0 && iPlotIndex < static_cast<int>(m_aRiverPlots.get().Size()))
        return m_aRiverPlots.get()[iPlotIndex];
    static const RiverIDVector aEmptyVec;
    return aEmptyVec;
}

// Linux XP2 RVA 0x2de5f90
bool RiverDataModel::IsPlotFloodable(int plotIndex) const {
    if (plotIndex >= 0 && plotIndex < static_cast<int>(m_aRiverPlots.get().Size())) {
        if (m_aRiverFloodPlains.get()[plotIndex].size()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2de5240
RiverID RiverDataModel::GetRiverIDAtEdge(int iPlotIndex, DirectionTypes eEdgeDirection) const {
    for (auto id : RiverDataModel::GetRiverIDs(iPlotIndex)) {
        auto* river = GetRiverByID(id);
        if (river && river->IsEdgeInRiver(iPlotIndex, eEdgeDirection)) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x2de52d0
const Instance * RiverDataModel::GetRiverAtEdge(int iPlotIndex, DirectionTypes eEdgeDirection) const {
    for (auto id : RiverDataModel::GetRiverIDs(iPlotIndex)) {
        auto* river = GetRiverByID(id);
        if (river && river->IsEdgeInRiver(iPlotIndex, eEdgeDirection)) return river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de5360
Instance * RiverDataModel::EditRiverAtEdge(int iPlotIndex, DirectionTypes eEdgeDirection) {
    for (auto id : RiverDataModel::GetRiverIDs(iPlotIndex)) {
        auto* river = EditRiverByID(id);
        if (river && river->IsEdgeInRiver(iPlotIndex, eEdgeDirection)) return river;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2de5ab0
int RiverDataModel::GetNumFloodableRivers() const {
    uint count = 0;
    for (auto* river : m_aRivers) if (river->IsFloodable()) ++count;
    return static_cast<int>(count);
}

// Linux XP2 RVA 0x2de5b00
int RiverDataModel::GetNumFloods() const {
    uint count = 0;
    for (auto* river : m_aRivers) count += river->GetNumFloods();
    return static_cast<int>(count);
}

// Linux XP2 RVA 0x2de56e0
NamedRiverTypes RiverDataModel::GetRiverForFloodplain(int iPlotIndex) const {
    const auto* river = GetRiverInstanceForFloodplain(iPlotIndex);
    return river ? river->GetType() : static_cast<NamedRiverTypes>(-1);
}

// Linux XP2 RVA 0x2de5c50
bool RiverDataModel::IsFlooded(int iPlotIndex, FloodInfo * pkFloodInfo) const {
    const auto* river = GetRiverInstanceForFloodplain(iPlotIndex);
    return river && river->IsFlooded(pkFloodInfo);
}

// Linux XP2 RVA 0x2de5bb0
int RiverDataModel::GetRiverEdgesAtPlot(int iPlotIndex) const {
    int count = 0;
    if (auto* river = GetRiverInstanceForFloodplain(iPlotIndex))
        for (auto edge : river->GetEdges())
            if (edge.x == iPlotIndex || edge.y == iPlotIndex) ++count;
    return count;
}

// Linux XP2 RVA 0x2de4df0
void RiverDataModel::Initialize() {
    m_NextRiverID = 1;
    ClearRivers();
    m_aRiverPlots.edit().Clear();
    m_aRiverFloodPlains.edit().Clear();
}

} // namespace GameCore::Map::River

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de6300
GameCore::Map::River::Manager * Manager::CreateComponent(GameCore::Map::IInstance * owner) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2("XP2_Map_River_Manager.cpp"),
        1059, 51, 0) Manager(owner);
}

} // namespace GameCore::Map::River

namespace GameCore::Map {

// Linux XP2 RVA 0x2de6420
void River::Manager::Initialize(GameCore::Map::IInstance * pkParent) {
    m_pkParent = pkParent;
}

// Linux XP2 RVA 0x2de6440
void River::Manager::Reset() {
    m_kValues.Initialize();
}

// Linux XP2 RVA 0x2de67b0
void River::Manager::DoTurn() {
    UpdateFloods();
}

// Linux XP2 RVA 0x2de9790
void River::Manager::OnPostWorldBuilderMapLoad() {
    RestoreFloodplains();
}

// Linux XP2 RVA 0x2de46c0
const GameCore::Map::River::Manager & River::Manager::Get() {
    return *static_cast<const River::Manager*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2de6230
GameCore::Map::River::Manager & River::Manager::Edit() {
    return *static_cast<River::Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2de7190
void River::Manager::RemoveRiverEdge(int iPlotIndex, GameCore::DirectionTypes eDirection, int iRiverID) {
    RemoveRiverEdge(iPlotIndex, Map::Get().GetAdjacentPlotIndex(iPlotIndex, eDirection), iRiverID);
}

} // namespace GameCore::Map

namespace GameCore::Map::River {

const int RiverManager_CurrentVersion = 4;

// Linux XP2 RVA 0x2de6830
void Manager::InitializeModel() {
    auto& model = EditRiverModel();
    auto* plots = &model.m_aRiverPlots;
    if (!plots->get().IsEmpty()) return;
    RiverIDVector empty;
    const int count = Context::Globals::GetMap()->GetPlotCount();
    plots->edit().Initialize(count, empty);
    model.m_aRiverFloodPlains.edit().Initialize(count, empty);
}

// Linux XP2 RVA 0x2de68c0
Instance * Manager::AppendRiver() {
    InitializeModel();
    auto & kModel = EditRiverModel();
    const RiverID iRiverID = kModel.m_NextRiverID.get();
    kModel.m_NextRiverID++;
    return AddRiver(iRiverID);
}

// Linux XP2 RVA 0x2de6bf0
void Manager::AddRiverEdge(int iPlotIndexA, int iPlotIndexB, int iRiverID) {
    if (auto* river = EditRiverByID(iRiverID))
        InsertRiverEdge(iPlotIndexA, iPlotIndexB, iRiverID, river->m_aRiverEdgeList.size());
}

// Linux XP2 RVA 0x2de6dd0
void Manager::AddRiverEdge(int iPlotIndex, DirectionTypes eDirection, int iRiverID) {
    if (auto* river = EditRiverByID(iRiverID))
        InsertRiverEdge(iPlotIndex, eDirection, iRiverID, river->m_aRiverEdgeList.size());
}

// Linux XP2 RVA 0x2de6e70
void Manager::AddRiverEdge(PlotCoord kCoordA, PlotCoord kCoordB, int iRiverID) {
    const int b = GetParent().GetPlotIndex(kCoordB);
    AddRiverEdge(GetParent().GetPlotIndex(kCoordA), b, iRiverID);
}

// Linux XP2 RVA 0x2de67c0
void Manager::UpdateFloods() {
    const int turn = GetParent().GetGame()->GetCurrentGameTurn();
    for (auto* river : EditRiverModel().m_aRivers) river->DoTurn(turn);
}

// Linux XP2 RVA 0x2de71d0
void Manager::DiscoverRiver(int iPlotIndex, CivilizationTypes eDiscoveringCiv) {
    for (auto it_ = GetRiverModel().m_aRiverPlots.get()[iPlotIndex].begin(); it_ != GetRiverModel().m_aRiverPlots.get()[iPlotIndex].end(); ++it_) {
        auto id = *it_;
        auto* river = EditRiverByID(id);
        if (!river) continue;
        if (river->GetDiscoveringCiv() != static_cast<CivilizationTypes>(0) && river->GetType() != static_cast<NamedRiverTypes>(-1)) continue;
        river->m_uiDiscoveringCivHash = static_cast<uint>(eDiscoveringCiv);
        river->m_eRiver = ChooseRiverName(eDiscoveringCiv);
    }
}

// Linux XP2 RVA 0x2de6c50
void Manager::InsertRiverEdge(int a, int b, int riverID, int index) {
    auto* river = EditRiverByID(riverID);
    if (!river || !river->InsertEdge(a, b, index)) return;
    const int size = EditRiverModel().m_aRiverPlots.get().Size();
    if (a >= 0 && a < size) {
        const auto& ids = EditRiverModel().m_aRiverPlots.get()[a];
        if (std::find(ids.begin(), ids.end(), riverID) == ids.end())
            EditRiverModel().m_aRiverPlots.edit()[a].push_back(riverID);
    }
    if (b >= 0 && b < size) {
        const auto& ids = EditRiverModel().m_aRiverPlots.get()[b];
        if (std::find(ids.begin(), ids.end(), riverID) == ids.end())
            EditRiverModel().m_aRiverPlots.edit()[b].push_back(riverID);
    }
}

// Linux XP2 RVA 0x2de6fa0
void Manager::RemoveRiverEdge(int a, int b, int riverID) {
    auto* river = EditRiverModel().EditRiverByID(riverID);
    if (!river || !river->RemoveEdge(a, b)) return;
    if (!river->ValidatePlotInRiver(a) && EditRiverModel().m_aRiverPlots.get().IsAllocated(a)) {
        auto& ids = EditRiverModel().m_aRiverPlots.edit()[a];
        auto it = std::find(ids.begin(), ids.end(), riverID);
        if (it != ids.end()) ids.erase(it);
    }
    if (!river->ValidatePlotInRiver(b) && EditRiverModel().m_aRiverPlots.get().IsAllocated(b)) {
        auto& ids = EditRiverModel().m_aRiverPlots.edit()[b];
        auto it = std::find(ids.begin(), ids.end(), riverID);
        if (it != ids.end()) ids.erase(it);
    }
}

// Linux XP2 RVA 0x2de66e0
bool Manager::Write(Serialization::OStream& out) const {
    out << GameCore::Map::River::RiverManager_CurrentVersion;
    out << GetRiverModel().m_NextRiverID;
    out << static_cast<unsigned>(GetRiverModel().m_aRivers.size());
    for (const auto* river : GetRiverModel().m_aRivers) out << *river;
    out << GetRiverModel().m_aRiverPlots;
    out << GetRiverModel().m_aRiverFloodPlains;
    return true;
}

// Linux XP2 RVA 0x2de6290
void Manager::RegisterComponent(const char * pszComponentID,
                                GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = GameCore::Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

// Linux XP2 RVA 0x2de6380
Manager::Manager(GameCore::Map::IInstance * pkParent)
    : GameCore::Map::Component::IInstance(pkParent),
      m_syncArchive(*this, AutoVariableString("River::Manager"),
                    AutoVariable::GetSyncManager()),
      m_kValues(m_syncArchive) {}

// Linux XP2 RVA 0x2de91a0
GameCore::DistrictTypes Manager::GetFloodPreventionDistrict() const {
    const auto & districts = GameCore::Definitions::GetDistrictDefinitions();
    const auto & districtsXP2 = GameCore::Definitions::GetDistrict_XP2Definitions();
    for (auto * const & kXP2District : districtsXP2) {
        if (!kXP2District->IsPreventsFloods()) continue;
        const auto * pkDistrictInfo = districts.Find(kXP2District->GetDistrictTypeHash());
        if (pkDistrictInfo) return static_cast<GameCore::DistrictTypes>(pkDistrictInfo->GetCollectionIndex());
    }
    return static_cast<GameCore::DistrictTypes>(-1);
}

// Linux XP2 RVA 0x2de9220
GameCore::BuildingTypes Manager::GetFloodPreventionBuilding() const {
    const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
    const auto & buildingsXP2 = GameCore::Definitions::GetBuilding_XP2Definitions();
    for (auto * const & kXP2Building : buildingsXP2) {
        if (!kXP2Building->IsPreventsFloods()) continue;
        const auto * pkBuildingInfo = buildings.Find(kXP2Building->GetBuildingTypeHash());
        if (pkBuildingInfo) return static_cast<GameCore::BuildingTypes>(pkBuildingInfo->GetCollectionIndex());
    }
    return static_cast<GameCore::BuildingTypes>(-1);
}

// Linux XP2 RVA 0x2de92a0
void Manager::MarkFlooded(GameCore::NamedRiverTypes eRiver, int iSeverity, int iTurn,
                          bool bMitigated) {
    auto & aRivers = EditRiverModel().m_aRivers;
    for (auto * pkRiver : aRivers) {
        if (pkRiver->m_eRiver != eRiver) continue;
        GameCore::Map::River::Flood kFlood;
        kFlood.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(iSeverity);
        kFlood.m_iTurn = iTurn;
        kFlood.m_iDuration = 1;
        kFlood.m_bMitigated = bMitigated;
        pkRiver->SetFlooded(kFlood);
    }
}

// Linux XP2 RVA 0x2de95e0
void Manager::DamageAllStructures(GameCore::NamedRiverTypes eRiver) {
    auto & kRandEvts = GameCore::Game::RandomEvents::Edit();
    const auto * pkRiver = GetRiver(eRiver);
    const auto & aPlots = pkRiver->m_aFloodplainIndices;
    auto itr = aPlots.begin();
    const auto end = aPlots.end();
    while (itr != end) {
        const int iPlotIndex = *itr;
        auto * pkPlot = GameCore::Context::Globals::EditMap()->EditPlot(iPlotIndex);
        if (pkPlot->GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1))
            kRandEvts.PillageDistrict(iPlotIndex);
        if (pkPlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1))
            kRandEvts.PillageImprovement(iPlotIndex);
        ++itr;
    }
}

// Linux XP2 RVA 0x2de9690
bool Manager::IsFloodplainRevealed(GameCore::NamedRiverTypes eRiver,
                                   GameCore::PlayerTypes ePlayer) const {
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const GameCore::Map::River::Instance * pkRiver = GetRiver(eRiver);
    if (!pkRiver) return false;
    const auto & floodplains = pkRiver->m_aFloodplainIndices;
    auto itr = floodplains.begin();
    const auto end = floodplains.end();
    bool bReturnValue = false;
    while (itr != end) {
        const int iPlotIndex = *itr;
        if (kPlayer.GetVisibility().IsRevealed(static_cast<uint>(iPlotIndex))) {
            bReturnValue = true;
            break;
        }
        ++itr;
    }
    return bReturnValue;
}

// Linux XP2 RVA 0x2de7a40
void Manager::RestoreFloodplains() {
    GameCore::Map::River::RiverDataModel & kRiverModel = EditRiverModel();
    auto & aRivers = kRiverModel.m_aRivers;
    for (auto * pkRiver : aRivers) {
        if (FindFloodplain(*pkRiver, pkRiver->m_aFloodplainIndices)) {
            if (pkRiver->m_aFloodplainIndices.size() > 32)
                pkRiver->m_aFloodplainIndices.resize(32);
            for (int iPlotIndex : pkRiver->m_aFloodplainIndices) {
                if (iPlotIndex < 0 || iPlotIndex >= static_cast<int>(
                        EditRiverModel().m_aRiverFloodPlains.get().Size()))
                    continue;
                kRiverModel.m_aRiverFloodPlains.edit()[iPlotIndex].push_back(pkRiver->GetID());
            }
        }
        pkRiver->StoreRiverFloodingData();
    }
}

// Linux XP2 RVA 0x2de6450
bool Manager::Read(Serialization::IStream & loadFrom, uint uiBlockSize) {
    bool bSuccess = true;
    uint uiRiverCount;
    int iVersion;
    loadFrom >> iVersion;
    if (iVersion >= 4) {
        loadFrom >> EditRiverModel().m_NextRiverID;
    } else {
        EditRiverModel().m_NextRiverID = 0;
    }

    loadFrom >> uiRiverCount;
    while (uiRiverCount--) {
        Instance * pkRiver = new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP2("XP2_Map_River_Manager.cpp"),
            0x454, 0x33, 0) Instance();
        loadFrom >> *pkRiver;
        EditRiverModel().m_aRivers.push_back(pkRiver);
    }

    Serialization::ReadVersioned(loadFrom, EditRiverModel().m_aRiverPlots, iVersion, 3,
                                 EditRiverModel().m_aRiverPlots);
    Serialization::ReadVersioned(loadFrom, EditRiverModel().m_aRiverFloodPlains, iVersion, 3,
                                 EditRiverModel().m_aRiverFloodPlains);
    if (EditRiverModel().m_NextRiverID == 0) {
        GameCore::Map::River::RiverID kLargestID = 0;
        for (auto * pkRiver : EditRiverModel().m_aRivers) {
            if (pkRiver->GetID() > kLargestID) kLargestID = pkRiver->GetID();
        }
        EditRiverModel().m_NextRiverID = kLargestID + 1;
    }
    (void)uiBlockSize;
    return bSuccess;
}

// Linux XP2 RVA 0x2de6920
Instance * Manager::AddRiver(int iRiverID) {
    InitializeModel();
    Instance * pkRiver = EditRiverByID(iRiverID);
    if (pkRiver) return pkRiver;
    auto&& r_ = EditRiverModel();
    if (iRiverID >= r_.m_NextRiverID.get()) r_.m_NextRiverID = iRiverID + 1;
    pkRiver = new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2("XP2_Map_River_Manager.cpp"),
        0x4c6, 0x33, 0) Instance();
    r_.m_aRivers.push_back(pkRiver);
    pkRiver->m_uiDiscoveringCivHash = 0;
    pkRiver->m_eRiver = static_cast<GameCore::NamedRiverTypes>(-1);
    pkRiver->m_szCustomName = "";
    pkRiver->m_iRiverID = iRiverID;
    return pkRiver;
}

// Linux XP2 RVA 0x2de6a80
bool Manager::RemoveRiver(int iRiverID) {
    auto & kModel = EditRiverModel();
    Instance * pkRiver = EditRiverByID(iRiverID);
    if (pkRiver) {
        const auto & kPlots = pkRiver->GetPlots();
        for (int iPlotIndex : kPlots) {
            if (EditRiverModel().m_aRiverPlots.get().IsAllocated(iPlotIndex)) {
                auto & kRiverIDs = EditRiverModel().m_aRiverPlots.edit()[iPlotIndex];
                auto itr = kRiverIDs.begin();
                const auto end = kRiverIDs.end();
                while (itr != end && *itr != iRiverID) ++itr;
                if (itr != kRiverIDs.end()) kRiverIDs.erase(itr);
            }
        }
        auto & aRivers = kModel.m_aRivers;
        auto it = aRivers.begin();
        while (it != aRivers.end()) {
            Instance * pkCurrentRiver = *it;
            if (pkCurrentRiver->m_iRiverID == iRiverID) {
                delete pkCurrentRiver;
                aRivers.erase(it);
                break;
            }
            ++it;
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2de7260
GameCore::NamedRiverTypes Manager::ChooseRiverName(GameCore::CivilizationTypes eDiscoveringCiv) {
    GameCore::NamedRiverTypes eReturnValue;
    GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1> aRiverCandidates;
    const GameCore::Definition::NamedRiverCollection & kRivers =
        GameCore::Definitions::GetNamedRiverDefinitions();
    const GameCore::Definition::NamedRiverCivilizationCollection & kRiverCivs =
        GameCore::Definitions::GetNamedRiverCivilizationDefinitions();
    for (auto * const & kRecord : kRiverCivs) {
        const GameCore::Definition::Civilization * civDefinition =
            GameCore::Definitions::GetCivilizationDefinitions().Find(kRecord->GetCivilizationType());
        if (civDefinition && civDefinition->GetCivilizationTypeHash() ==
                                 static_cast<uint>(eDiscoveringCiv)) {
            if (kRecord->GetNamedRiverReference()) {
                const GameCore::NamedRiverTypes eCandidate =
                    static_cast<GameCore::NamedRiverTypes>(
                        kRecord->GetNamedRiverReference()->GetCollectionIndex());
                if (!IsRiverInGame(eCandidate)) aRiverCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aRiverCandidates.size() == 0) {
        GameCore::Player::Manager & playerManager =
            GameCore::Context::Globals::GetGame()->GetPlayerManager();
        const eastl::fixed_vector<GameCore::Player::Instance *, 64, true,
                                  eastl::allocator> & wasEverAliveCivilizations =
            playerManager.GetWasEverAliveMajors();
        for (auto * const & kRecord : kRivers) {
            const GameCore::NamedRiverTypes eCandidate =
                static_cast<GameCore::NamedRiverTypes>(kRecord->GetCollectionIndex());
            if (!IsRiverInGame(eCandidate)) {
                const GameCore::Definition::DefinitionReferenceCollection<
                    GameCore::Definition::Civilization> & kCivs = kRecord->GetRiverCivilizations();
                bool bUsable = true;
                for (const auto * kCiv : kCivs) {
                    const GameCore::Definition::Civilization * civDefinition =
                        GameCore::Definitions::GetCivilizationDefinitions().Find(
                            kCiv->GetCivilizationType());
                    if (civDefinition && civDefinition->GetCivilizationTypeHash() !=
                                             static_cast<uint>(eDiscoveringCiv)) {
                        for (GameCore::Player::Instance * const & aliveCiv : wasEverAliveCivilizations) {
                            if (static_cast<uint>(aliveCiv->GetCivilizationType()) ==
                                civDefinition->GetCivilizationTypeHash()) {
                                bUsable = false;
                                break;
                            }
                        }
                    }
                    if (!bUsable) break;
                }
                if (bUsable) aRiverCandidates.push_back(eCandidate, 1);
            }
        }
    }
    if (aRiverCandidates.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            GameCore::Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
        eReturnValue = aRiverCandidates.ChooseAtRandom(&fcn, "Random River");
    } else {
        eReturnValue = static_cast<GameCore::NamedRiverTypes>(-1);
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x2de7540
void Manager::GenerateFloodplains(bool bRiversStartInland, int iMinSize, int iMaxSize,
                                  GameCore::Map::River::PlotIndexVector * pkOutput) {
    GameCore::Map::Terrain::Builder & kTerrainBuilder =
        GameCore::Context::Globals::EditMap()->GetTerrainBuilder();
    if (pkOutput) pkOutput->clear();
    auto & aRivers = EditRiverModel().m_aRivers;
    for (auto * pkRiver : aRivers) {
        eastl::vector<int> aFloodPlainHexes =
            GenerateOneFloodplain(*pkRiver, bRiversStartInland, iMinSize, iMaxSize);
        for (int iPlotIndex : aFloodPlainHexes) {
            GameCore::Map::Plot::Instance * pkPlot = GameCore::Map::Edit().EditPlot(iPlotIndex);
            GameCore::FeatureTypes eFloodplain = GetValidFloodplain(iPlotIndex);
            if (pkPlot) kTerrainBuilder.SetFeatureType(
                pkPlot, eFloodplain, static_cast<GameCore::DirectionTypes>(-1));
            pkRiver->m_aFloodplainIndices.push_back(iPlotIndex);
            if (iPlotIndex >= 0 &&
                iPlotIndex < static_cast<int>(EditRiverModel().m_aRiverFloodPlains.get().Size())) {
                EditRiverModel().m_aRiverFloodPlains.edit()[iPlotIndex].push_back(pkRiver->GetID());
            }
            if (pkOutput) pkOutput->push_back(iPlotIndex);
        }
        pkRiver->StoreRiverFloodingData();
    }
}

// Linux XP2 RVA 0x2de7750
GameCore::Map::River::PlotIndexVector Manager::GenerateOneFloodplain(
    const GameCore::Map::River::Instance & river, bool bRiversStartInland,
    int iMinSize, int iMaxSize) {
    GameCore::Map::River::PlotIndexVector aReturnPlotIndices;
    GameCore::Map::River::PlotIndexVector aIndicesStartingAtMouth;
    if (bRiversStartInland) {
        for (auto itr = river.m_aPlotIndices.rbegin(); itr != river.m_aPlotIndices.rend(); ++itr)
            aIndicesStartingAtMouth.push_back(*itr);
    } else {
        for (const int & iPlotIndex : river.m_aPlotIndices)
            aIndicesStartingAtMouth.push_back(iPlotIndex);
    }

    bool bHaveValidFloodplain = false;
    GameCore::Map::River::PlotIndexVector aCurrentFloodplainHexes;
    for (int iPotentialFloodplain : aIndicesStartingAtMouth) {
        GameCore::FeatureTypes eFeature = GetValidFloodplain(iPotentialFloodplain);
        if (eFeature != static_cast<GameCore::FeatureTypes>(-1)) {
            aCurrentFloodplainHexes.push_back(iPotentialFloodplain);
            if (static_cast<int>(aCurrentFloodplainHexes.size()) >= iMaxSize) {
                bHaveValidFloodplain = true;
                break;
            }
        } else {
            if (static_cast<int>(aCurrentFloodplainHexes.size()) >= iMinSize) {
                bHaveValidFloodplain = true;
                break;
            }
            aCurrentFloodplainHexes.clear();
        }
    }
    if (bHaveValidFloodplain || static_cast<int>(aCurrentFloodplainHexes.size()) >= iMinSize) {
        for (int & iPlotIndex : aCurrentFloodplainHexes)
            aReturnPlotIndices.push_back(iPlotIndex);
    }
    return aReturnPlotIndices;
}

// Linux XP2 RVA 0x2de7960
GameCore::FeatureTypes Manager::GetValidFloodplain(int iPlotIndex) const {
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const GameCore::Map::Terrain::Builder & kTerrainBuilder = kMap.GetTerrainBuilder();
    const GameCore::Definition::FeatureCollection & kFeatureDefs =
        GameCore::Definitions::GetFeatureDefinitions();
    for (GameCore::Definition::Feature * const & kFeature : kFeatureDefs) {
        const GameCore::FeatureTypes eFeature =
            static_cast<GameCore::FeatureTypes>(kFeature->GetCollectionIndex());
        const auto * pkFloodplainInfo =
            GameCore::Definitions::GetFeature_FloodplainDefinitions().Find(
                kFeature->GetFeatureTypeHash());
        if (!pkFloodplainInfo) continue;
        const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlotIndex);
        if (pkPlot && (pkPlot->GetFeatureType() == eFeature ||
                       kTerrainBuilder.CanHaveFeature(pkPlot, eFeature)))
            return eFeature;
    }
    return static_cast<GameCore::FeatureTypes>(-1);
}

// Linux XP2 RVA 0x2de7b70
bool Manager::FindFloodplain(const GameCore::Map::River::Instance & river,
                             GameCore::Map::River::PlotIndexVector & aReturnPlotIndices) {
    aReturnPlotIndices.clear();
    int iBreakCount = 0;
    GameCore::Map::River::PlotIndexVector::const_reverse_iterator itr =
        river.m_aPlotIndices.rbegin();
    while (itr != river.m_aPlotIndices.rend()) {
        const int iPlotIndex = *itr;
        GameCore::FeatureTypes eFeature = HasFloodplainFeature(iPlotIndex);
        if (eFeature != static_cast<GameCore::FeatureTypes>(-1)) {
            aReturnPlotIndices.push_back(*itr);
            iBreakCount = 0;
        } else {
            ++iBreakCount;
            if (iBreakCount >= 2) {
                if (aReturnPlotIndices.size() >= 3) break;
                aReturnPlotIndices.clear();
            }
        }
        ++itr;
    }
    return !aReturnPlotIndices.empty();
}

// Linux XP2 RVA 0x2de7c60
int Manager::PopulatePossibleEvents(
    GameCore::RealismSettingTypes eRealism, GameCore::RandomEventTypes eEvent,
    float fOccurrences, GameCore::Game::PossibleEventList * pkEventList,
    GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList,
    int & iClimateIncreasedWeight) {
    int iWeightAllocated = 0;
    int iGameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pkEvent = pRandomEvents.Find(static_cast<unsigned>(eEvent));
    if (pkEvent) {
        int iSeverity = pkEvent->GetSeverity();
        auto & aRivers = EditRiverModel().m_aRivers;
        auto itr = aRivers.begin();
        const auto end = aRivers.end();
        if (itr != end) {
            for (; itr != end; ++itr) {
                const auto * pkRiver = *itr;
                if (pkRiver->IsFloodable()) {
                    int iPreviousOccurrences = pkRiver->GetFloods(
                        static_cast<GameCore::RandomEventSeverityTypes>(iSeverity));
                    int iFirstTimeOccurrenceBoost =
                        GameCore::Context::Globals::GetParameters()->
                            RANDOM_EVENT_FIRST_TIME_OCCURRENCE_BOOST();
                    GameCore::Game::PossibleEvent kNewEvent;
                    kNewEvent.m_eRandomEvent = eEvent;
                    kNewEvent.m_eRiver = pkRiver->m_eRiver;
                    kNewEvent.m_eVolcano = GameCore::NamedVolcanoTypes(-1);
                    kNewEvent.m_eNaturalWonderVolcano = GameCore::FeatureTypes(-1);
                    kNewEvent.m_eSeverity =
                        static_cast<GameCore::RandomEventSeverityTypes>(iSeverity);
                    pkEventList->push_back(kNewEvent);
                    int iWeight = (iPreviousOccurrences > 0 ? 100 :
                                   iFirstTimeOccurrenceBoost + 100) * static_cast<int>(fOccurrences * 10.0f) / 100;
                    int iThisClimateBoost = static_cast<int>(
                        static_cast<float>(pkEvent->GetChanceIncreasePerDegree()) * static_cast<float>(iWeight) *
                        GameCore::Game::Climate::Manager::Get().GetTemperatureChange());
                    iThisClimateBoost /= 100;
                    iWeight += iThisClimateBoost;
                    GameCore::Game::PossibleEvent * pkMostRecentEvent = &pkEventList->back();
                    const int iEventIndex = static_cast<int>(pkEventList->size()) - 1;
                    pkWeightedList->push_back(iEventIndex, iWeight);
                    iWeightAllocated += iWeight;
                    iClimateIncreasedWeight += iThisClimateBoost;
                }
            }
        }
    }
    (void)eRealism;
    (void)iGameTurn;
    return iWeightAllocated;
}

// Linux XP2 RVA 0x2de7e60
void Manager::TriggerEvent(GameCore::Game::PossibleEvent & kEvent,
                           GameCore::Game::HistoricalEvent & kThisTurnEvent) {
    GameCore::PlayerTypes eMitigatingPlayer = static_cast<GameCore::PlayerTypes>(-1);
    int iTilesDamaged = 0;
    int iPopLost = 0;
    int iFertilityAdded = 0;
    int iUnitsLost = 0;
    const bool bMitigated = FloodRiver(kEvent.m_eRiver, kEvent.m_eRandomEvent,
                                       eMitigatingPlayer, iTilesDamaged, iPopLost,
                                       iUnitsLost);
    const auto & kClimateManager = GameCore::Game::Climate::Manager::Get();
    if (!kClimateManager.GetClimateModel().HaltFloodFertility())
        SpreadYields(kEvent.m_eRiver, kEvent.m_eRandomEvent, bMitigated, iFertilityAdded);
    SendNotification(kEvent.m_eRiver, kEvent.m_eRandomEvent, eMitigatingPlayer !=
                     static_cast<GameCore::PlayerTypes>(-1), iTilesDamaged, iPopLost,
                     iUnitsLost, iFertilityAdded);
    const auto * kRiver = GetRiver(kEvent.m_eRiver);
    const int iPlotIndex = kRiver->GetFloodplains()[0];
    kThisTurnEvent.m_iStartPlot = iPlotIndex;
    kThisTurnEvent.m_iCurrentPlot = iPlotIndex;
    kThisTurnEvent.m_eCurrentDirection = static_cast<GameCore::DirectionTypes>(-1);
    kThisTurnEvent.m_iTilesDamaged += iTilesDamaged;
    kThisTurnEvent.m_iPopLost += iPopLost;
    kThisTurnEvent.m_iUnitsLost += iUnitsLost;
    kThisTurnEvent.m_iFertilityAdded += iFertilityAdded;
    {
        kThisTurnEvent.m_szName = GetRiverName(kEvent.m_eRiver).toUTF8();
    }
    if (eMitigatingPlayer != static_cast<GameCore::PlayerTypes>(-1)) {
        GameCore::Game::Instance * pkGame = GameCore::Context::Globals::EditGame();
        if (pkGame) {
            pkGame->GetSignals().OnRiverFloodMitigated.Dispatch(
                eMitigatingPlayer, kEvent.m_eRiver, kEvent.m_eRandomEvent);
        }
    }
}

// Linux XP2 RVA 0x2de8010
bool Manager::FloodRiver(GameCore::NamedRiverTypes eRiver,
                         GameCore::RandomEventTypes eEvent,
                         GameCore::PlayerTypes & eMitigatingPlayer,
                         int & iTilesDamaged, int & iPopLost, int & iUnitsLost) {
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<unsigned>(eEvent));
    const auto * pkRiver = GetRiver(eRiver);
    GameCore::PlotCoord kLocation = GetFloodplainLocation(eRiver);
    int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    bool bMitigated = false;
    if (pEvent && pkRiver) {
        GameCore::DistrictTypes eFloodPreventionDistrict = GetFloodPreventionDistrict();
        GameCore::BuildingTypes eFloodPreventionBuilding = GetFloodPreventionBuilding();
        if (eFloodPreventionDistrict != static_cast<GameCore::DistrictTypes>(-1) &&
            HasDistrictOnFloodplain(eFloodPreventionDistrict, eRiver, true,
                                    static_cast<GameCore::PlayerTypes>(-1), eMitigatingPlayer)) {
            bMitigated = true;
        } else if (eFloodPreventionBuilding != static_cast<GameCore::BuildingTypes>(-1) &&
                   HasWonderOnFloodplain(eFloodPreventionBuilding, eRiver, true,
                                         static_cast<GameCore::PlayerTypes>(-1), eMitigatingPlayer)) {
            bMitigated = true;
        }
        MarkFlooded(eRiver, pEvent->GetSeverity(), gameTurn, bMitigated);
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xe869c8ffu, static_cast<unsigned>(eEvent)),
            GameCore::Reporting::Value(0x8c468e3cu, kLocation),
            GameCore::Reporting::Value(0x5a38d38cu, pEvent->GetSeverity()),
            GameCore::Reporting::Value(0x892b274au, static_cast<int>(bMitigated)));
        if (!bMitigated) {
            const auto & pEventDamages = pEvent->GetDamageCollection();
            bool bAvoidRandomEventNotification = false;
            GameCore::Game::PlayerRandomDamageArray allDamageDealt;
            for (const auto * kDamage : pEventDamages) {
                int iPercentChance = kDamage->GetPercentage();
                for (int iPlotIndex : pkRiver->m_aFloodplainIndices) {
                    if (AvoidsRandomEvent(iPlotIndex, eEvent) == true) {
                        if (!bAvoidRandomEventNotification) {
                            AvoidsRandomEventNotification(iPlotIndex, eEvent);
                            bAvoidRandomEventNotification = true;
                        }
                    } else {
                        int iDiceRoll = GameCore::Context::Globals::GetGame()->GetRandNum(
                            100, "Pillage Improvement Chance");
                        if (iPercentChance > iDiceRoll)
                            GameCore::Game::RandomEvents::Edit().DealEventDamage(kDamage->GetCollectionIndex(), iPlotIndex,
                                                      allDamageDealt);
                    }
                }
            }
            allDamageDealt.SendSignal(eEvent);
            for (GameCore::PlayerTypes ePlayer : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
                iTilesDamaged += allDamageDealt.GetAffectedTilesCount(ePlayer);
                iPopLost += allDamageDealt.GetKilledPopCount(ePlayer);
                iUnitsLost += allDamageDealt.GetKilledUnitsCount(ePlayer);
            }
        }
    }
    return bMitigated;
}

// Linux XP2 RVA 0x2de8410
void Manager::SpreadYields(GameCore::NamedRiverTypes eRiver,
                           GameCore::RandomEventTypes eEvent, bool bMitigated,
                           int & iFertilityAdded) {
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<unsigned>(eEvent));
    const auto * pkRiver = GetRiver(eRiver);
    if (!pEvent || !pkRiver) return;
    const auto & pEventYields = pEvent->GetYieldCollection();
    for (const auto * kYield : pEventYields) {
        int iPercentChance = kYield->GetPercentage();
        if (bMitigated) {
            const int iReduction = pEvent->GetMitigatedYieldReduction();
            iPercentChance = (iPercentChance * (100 - iReduction)) / 100;
        }
        const auto * pYieldRef = GameCore::Definitions::GetYieldDefinitions().Find(
            kYield->GetYieldTypeHash());
        if (!pYieldRef) continue;
        GameCore::YieldTypes eYield =
            static_cast<GameCore::YieldTypes>(pYieldRef->GetCollectionIndex());
        const auto * pFeatureRef = GameCore::Definitions::GetFeatureDefinitions().Find(
            kYield->GetFeatureTypeHash());
        if (!pFeatureRef) continue;
        GameCore::FeatureTypes eResultingFeature =
            static_cast<GameCore::FeatureTypes>(pFeatureRef->GetCollectionIndex());
        for (int iPlotIndex : pkRiver->m_aFloodplainIndices) {
            int iDiceRoll = GameCore::Context::Globals::GetGame()->GetRandNum(
                100, "Boosted Yield Chance");
            if (iDiceRoll >= iPercentChance) continue;
            GameCore::Map::Plot::Instance * pkPlot =
                GameCore::Context::Globals::EditMap()->EditPlot(iPlotIndex);
            if (pkPlot->GetFeatureType() != eResultingFeature) continue;
            auto&& v_ = GameCore::Map::Feature::Manager::Edit();
            v_.AddPlotYield(iPlotIndex, eYield, 1);
            ++iFertilityAdded;
        }
    }
}

// Linux XP2 RVA 0x2de9340
void Manager::AvoidsRandomEventNotification(int iPlotIndex,
                                            GameCore::RandomEventTypes eEvent) {
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<unsigned>(eEvent));
    if (!pEvent) return;
    int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const GameCore::Map::Plot::Instance * pkPlot =
        GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (pkPlot) {
        GameCore::PlotCoord kLocation = pkPlot->GetLocation();
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (kPlayer->GetID() != pkPlot->GetOwner()) continue;
            if (!kPlayer->GetAvoidedRandomEvents(eEvent)) continue;
            Localization::String szMessage;
            Localization::String szSummary;
            szMessage = static_cast<const Localization::String &>(
                Localization::Lookup("LOC_NOTIFICATION_EVENT_AVOIDED_MESSAGE"));
            szSummary = static_cast<const Localization::String &>(
                Localization::Lookup("LOC_NOTIFICATION_EVENT_AVOIDED_SUMMARY"));
            szSummary << pEvent->GetName();
            const auto & kGameConfig =
                GameCore::Context::Globals::GetContext()->GetConfiguration();
            szSummary << kGameConfig.GetPlayerConfiguration(static_cast<uint>(kPlayer->GetID()))
                             .GetCivilizationShortDescription();
            for (GameCore::Player::Instance * const & pkPlayer :
                 GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                if (pkPlayer->GetVisibility().IsRevealed(kLocation))
                    GameCore::Reporting::Notification::Send(
                        pkPlayer->GetID(), 0x2dbbe750u,
                        kLocation, szMessage, szSummary);
            }
        }
        (void)gameTurn;
    }
}

// Linux XP2 RVA 0x2de8600
void Manager::SendNotification(GameCore::NamedRiverTypes eRiver,
                               GameCore::RandomEventTypes eEvent, bool bMitigated,
                               int iTilesDamaged, int iPopLost, int iUnitsLost,
                               int iFertilityAdded) {
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pEvent = pRandomEvents.Find(static_cast<unsigned>(eEvent));
    const auto * pkRiver = GetRiver(eRiver);
    GameCore::PlotCoord kLocation = GetFloodplainLocation(eRiver);
    int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (!pEvent || !pkRiver) return;
    Localization::String szMessage;
    Localization::String szSummary;
    if (bMitigated) {
        GameCore::DistrictTypes eFloodPreventionDistrict = GetFloodPreventionDistrict();
        GameCore::BuildingTypes eFloodPreventionBuilding = GetFloodPreventionBuilding();
        GameCore::PlayerTypes eOwningPlayer = static_cast<GameCore::PlayerTypes>(-1);
        if (eFloodPreventionDistrict != static_cast<GameCore::DistrictTypes>(-1) &&
            HasDistrictOnFloodplain(eFloodPreventionDistrict, eRiver, true,
                                    static_cast<GameCore::PlayerTypes>(-1), eOwningPlayer)) {
            const GameCore::Definition::District * pDistrictInfo =
                GameCore::Definitions::GetDistrictDefinitions().Find(
                static_cast<unsigned>(eFloodPreventionDistrict));
            szMessage = static_cast<const Localization::String &>(Localization::Lookup(
                "LOC_NOTIFICATION_RIVER_FLOOD_MITIGATED_MESSAGE"));
            szSummary = static_cast<const Localization::String &>(Localization::Lookup(
                "LOC_NOTIFICATION_RIVER_FLOOD_MITIGATED_SUMMARY"));
            szSummary << GetRiverName(eRiver);
            szSummary << pDistrictInfo->GetName();
            szSummary << iFertilityAdded;
            for (GameCore::Player::Instance * const & kPlayer :
                 GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                if (IsFloodplainRevealed(eRiver, kPlayer->GetID()))
                    GameCore::Reporting::Notification::Send(
                        kPlayer->GetID(), 0x2dbbe750u,
                        kLocation, szMessage, szSummary);
            }
        } else if (eFloodPreventionBuilding != static_cast<GameCore::BuildingTypes>(-1) &&
                   HasWonderOnFloodplain(eFloodPreventionBuilding, eRiver, true,
                                         static_cast<GameCore::PlayerTypes>(-1), eOwningPlayer)) {
            const GameCore::Definition::Building * pBuildingInfo =
                GameCore::Definitions::GetBuildingDefinitions().Find(
                static_cast<unsigned>(eFloodPreventionBuilding));
            szMessage = static_cast<const Localization::String &>(Localization::Lookup(
                "LOC_NOTIFICATION_RIVER_FLOOD_MITIGATED_MESSAGE"));
            szSummary = static_cast<const Localization::String &>(Localization::Lookup(
                "LOC_NOTIFICATION_RIVER_FLOOD_MITIGATED_SUMMARY"));
            szSummary << GetRiverName(eRiver);
            szSummary << pBuildingInfo->GetName();
            szSummary << iFertilityAdded;
            for (GameCore::Player::Instance * const & kPlayer :
                 GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                if (IsFloodplainRevealed(eRiver, kPlayer->GetID()))
                    GameCore::Reporting::Notification::Send(
                        kPlayer->GetID(), 0x2dbbe750u,
                        kLocation, szMessage, szSummary);
            }
        }
    } else if (pEvent->GetSeverity() == 0) {
        szMessage = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_RIVER_FLOODS_SEV0_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_RIVER_FLOODS_SEV0_SUMMARY"));
        szSummary << GetRiverName(eRiver);
        szSummary << iTilesDamaged;
        szSummary << iPopLost;
        szSummary << iUnitsLost;
        szSummary << iFertilityAdded;
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (IsFloodplainRevealed(eRiver, kPlayer->GetID()))
                GameCore::Reporting::Notification::Send(
                    kPlayer->GetID(), 0x25508c39u,
                    kLocation, szMessage, szSummary);
        }
    } else if (pEvent->GetSeverity() == 1) {
        szMessage = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_RIVER_FLOODS_SEV1_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_RIVER_FLOODS_SEV1_SUMMARY"));
        szSummary << GetRiverName(eRiver);
        szSummary << iTilesDamaged;
        szSummary << iPopLost;
        szSummary << iUnitsLost;
        szSummary << iFertilityAdded;
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (IsFloodplainRevealed(eRiver, kPlayer->GetID()))
                GameCore::Reporting::Notification::Send(
                    kPlayer->GetID(), 0x5257bcafu,
                    kLocation, szMessage, szSummary);
        }
    } else if (pEvent->GetSeverity() == 2) {
        szMessage = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_RIVER_FLOODS_SEV2_MESSAGE"));
        szSummary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_RIVER_FLOODS_SEV2_SUMMARY"));
        szSummary << GetRiverName(eRiver);
        szSummary << iTilesDamaged;
        szSummary << iPopLost;
        szSummary << iUnitsLost;
        szSummary << iFertilityAdded;
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (IsFloodplainRevealed(eRiver, kPlayer->GetID()))
                GameCore::Reporting::Notification::Send(
                    kPlayer->GetID(), 0xcb5eed15u,
                    kLocation, szMessage, szSummary);
        }
    }

    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
    if (log) {
        ::String::Basic logMessage;
        logMessage.Reserve(128);
        if (bMitigated) {
            logMessage.Format("%d, FLOOD MITIGATED, Severity=%d, %s, Floodplain at: (%d - %d)",
                              gameTurn, pEvent->GetSeverity(), GetRiverName(eRiver).toUTF8(),
                              kLocation.x, kLocation.y);
            log->Message(logMessage.c_str());
        } else {
            logMessage.Format("%d, FLOOD, Severity = %d, %s, Floodplain at: (%d - %d), Tiles Damaged = %d, Pop Lost = %d, Units Killed = %d, Fertility Added = %d",
                              gameTurn, pEvent->GetSeverity(), GetRiverName(eRiver).toUTF8(),
                              kLocation.x, kLocation.y, iTilesDamaged, iPopLost,
                              iUnitsLost, iFertilityAdded);
        }
        // XP2 logs mitigated floods at both 0x2de8f75 and 0x2de900c.
        log->Message(logMessage.c_str());
    }
}

uint Manager::ms_uiComponentIndex = ~0u;

} // namespace GameCore::Map::River

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Reconstruction/inc/GameEffects/Serialization/Functions.hpp"

namespace Serialization {

// Linux XP2 RVA 0x2de3ec0
::Serialization::OStream & operator<<(::Serialization::OStream & out, const GameCore::Map::River::Instance & row) {
    row.Write(out);
    return out;
}

// Linux XP2 RVA 0x2de3f80
::Serialization::IStream & operator>>(::Serialization::IStream & in, GameCore::Map::River::Instance & row) {
    row.Read(in);
    return in;
}

} // namespace Serialization

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de4290
void Instance::SetFlooded(const Flood& kFlood) {
    m_aFloods.push_back(kFlood);
    if (Context::Globals::IsGenerating()) return;

    const auto& map = Map::GetInstance();
    for (const int plot : m_aFloodplainIndices) {
        Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x1c8fa8d7u),
            Reporting::Value(0x8c468e3cu, map.GetPlotXY(plot)),
            Reporting::Value(0x15808e44u, true),
            Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()->GetPlayerVisibility()
                .GetVisibility(Context::Globals::GetLocalObserver()).GetRevealedState(plot))),
            Reporting::Value(0x892b274au, static_cast<int>(kFlood.m_bMitigated)));
    }
}

// Linux XP2 RVA 0x2de4450
bool Instance::IsFlooded(FloodInfo * pkFloodInfo) const {
    if (m_aFloods.empty()) return false;
    const int turn = Game::GetInstance().GetCurrentGameTurn();
    const auto& event = m_aFloods.back();
    const int end = static_cast<int>(static_cast<uint>(event.m_iTurn) + event.m_iDuration);
    if (end <= turn) return false;
    if (pkFloodInfo) *pkFloodInfo = event;
    return true;
}

// Linux XP2 RVA 0x2de44b0
void Instance::DoTurn(int iCurrentTurn) {
    if (m_aFloods.empty()) return;
    const auto& flood = m_aFloods.back();
    if (flood.m_iTurn + flood.m_iDuration != iCurrentTurn) return;

    const auto& map = Map::GetInstance();
    for (const int plot : m_aFloodplainIndices) {
        Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x1c8fa8d7u),
            Reporting::Value(0x8c468e3cu, map.GetPlotXY(plot)),
            Reporting::Value(0x15808e44u, false),
            Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
                ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
                .GetRevealedState(plot))));
    }
}

// Linux XP2 RVA 0x2de4640
bool Instance::IsPlotInFloodplain(int iPlotIndex) const {
    return eastl::find(m_aFloodplainIndices.begin(), m_aFloodplainIndices.end(), iPlotIndex) != m_aFloodplainIndices.end();
}

// Linux XP2 RVA 0x2de46e0
bool Manager::IsPlotInRiverID(RiverID riverID, int iPlotIndex) const {
    for (auto id : GetRiverIDs(iPlotIndex))
        if (id == riverID) return true;
    return false;
}

// Linux XP2 RVA 0x2de48d0
int Instance::ValidatePlotInRiver(int iPlotIndex) const {
    auto it = m_aPlotIndices.begin();
    const auto end = m_aPlotIndices.end();
    for (; it != end; ++it)
        if (*it == iPlotIndex) return 1;
    return 0;
}

// Linux XP2 RVA 0x2de4b40
bool Instance::AddPlot(int iPlotIndex) {
    auto it = eastl::find(m_aPlotIndices.begin(), m_aPlotIndices.end(), iPlotIndex);
    if (it != m_aPlotIndices.end()) return false;
    m_aPlotIndices.push_back(iPlotIndex);
    return true;
}

// Linux XP2 RVA 0x2de4ba0
bool Instance::RemovePlot(int iPlotIndex) {
    auto it = eastl::find(m_aPlotIndices.begin(), m_aPlotIndices.end(), iPlotIndex);
    if (it == m_aPlotIndices.end()) return false;
    m_aPlotIndices.erase(it);
    return true;
}

// Linux XP2 RVA 0x2de4d70
void RiverDataModel::ClearRivers() {
    auto river = m_aRivers.begin();
    while (river != m_aRivers.end()) {
        delete *river;
        ++river;
    }
    m_aRivers.clear();
}

// Linux XP2 RVA 0x2de4ff0
Instance * RiverDataModel::EditRiverByIndex(uint uiIndex) {
    return uiIndex < m_aRivers.size() ? m_aRivers[uiIndex] : nullptr;
}

// Linux XP2 RVA 0x2de5020
const Instance * RiverDataModel::GetRiverByID(RiverID riverID) const {
    for (auto* river : m_aRivers)
        if (river->GetID() == riverID) return river;
    return nullptr;
}

// Linux XP2 RVA 0x2de6190
bool RiverDataModel::IsRiverInGame(NamedRiverTypes eRiver) const {
    for (auto* river : m_aRivers)
        if (river->GetType() == eRiver) return true;
    return false;
}

} // namespace GameCore::Map::River

// Linux XP2 RVA 0x2de6430
void GameCore::Map::River::Manager::Uninitialize() {
}

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de9720
GameCore::FeatureTypes Manager::HasFloodplainFeature(int iPlotIndex) const {
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlotIndex);
    if (pkPlot) {
        GameCore::FeatureTypes eFeature = pkPlot->GetFeatureType();
        if (eFeature != static_cast<GameCore::FeatureTypes>(-1)) {
            const uint uiFeatureHash = GameCore::Types::GetHash(eFeature);
            const auto * pkFloodplainInfo =
                GameCore::Definitions::GetFeature_FloodplainDefinitions().Find(uiFeatureHash);
            if (pkFloodplainInfo) return eFeature;
        }
    }
    return static_cast<GameCore::FeatureTypes>(-1);
}

} // namespace GameCore::Map::River

namespace GameCore::Map {

// Linux XP2 RVA 0x2de9780
int River::Manager::GetDefaultFloodDuration(GameCore::RandomEventSeverityTypes eSeverity) {
    return 1;
}

} // namespace GameCore::Map
