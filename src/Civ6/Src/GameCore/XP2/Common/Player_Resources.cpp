#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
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
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_Consumption.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include <EASTL/sort.h>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/ResourcePower.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/BuildingPower.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2Maintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/InstanceEstablished.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_ResourceCost.parts/Building_ResourceCost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.parts/Improvement_ValidResource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.parts/Resource_Condition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_Consumption.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

namespace Serialization {

static const int CurrentVersion = 16;

// Linux XP2 RVA 0x2b6b0f0
OStream& operator<<(OStream& stream, const GameCore::Player::Resources& value) {
    stream << CurrentVersion;
    WriteIndexHashArray(stream, value.m_aFreeResourceVisibility.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    stream << value.m_iExtraAmenitiesPerOwnedLuxuryResource;
    stream << value.m_iExtraAmenitiesPerOwnedBonusResource;
    stream << value.m_bFullAccessOneStrategic;
    stream << value.m_iPreventHarvestResource;
    WriteIndexHashArray(stream, value.m_aResourceOwnership.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    stream << value.m_aAccumulatedResourcePerTurn;
    stream << value.m_aLuxuryAllocations;
    WriteIndexHashArray(stream, value.m_aiReservedResources.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_aiBannedResources.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_aiNoCapResources.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_iExportResourceExtracted.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_iImportResourceExtracted.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_iFreeResourcesExtracted.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_aiExtraAccumulationModifier.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_aiResourceStockpileCapModifier.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_aUnitResourceDemandPerTurn.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_aPowerResourceDemandPerTurn.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2b6b310
IStream& operator>>(IStream& stream, GameCore::Player::Resources& value) {
    int iVersion;
    stream >> iVersion;
    value.Reset();

    if (iVersion <= 1) {
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > vUnused;
        int numResources = GameCore::Definitions::GetResourceDefinitions().GetCount();
        vUnused.resize(numResources, 0);
        ReadIndexHashArray(stream, vUnused.data(),
                           GameCore::Definitions::GetResourceDefinitions());
    }

    ReadIndexHashArrayVersioned(stream, value.m_aFreeResourceVisibility.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 3, false);
    ReadVersioned(stream, value.m_iExtraAmenitiesPerOwnedLuxuryResource, iVersion, 4, 0);
    ReadVersioned(stream, value.m_iExtraAmenitiesPerOwnedBonusResource, iVersion, 5, 0);
    ReadVersioned(stream, value.m_bFullAccessOneStrategic, iVersion, 8, 0);
    ReadVersioned(stream, value.m_iPreventHarvestResource, iVersion, 10, 0);

    GameCore::Player::Resources::ResourceOwnershipArray aDefaultArray;
    aDefaultArray.resize(3, 0);
    ReadIndexHashArrayVersioned(stream, value.m_aResourceOwnership.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 6,
                                aDefaultArray);

    value.m_aAccumulatedResourcePerTurn.edit().Reset(FixedPointT<8>(0));
    ReadVersioned(stream, value.m_aAccumulatedResourcePerTurn, iVersion, 9,
                  value.m_aAccumulatedResourcePerTurn);
    ReadVersioned(stream, value.m_aLuxuryAllocations.edit(), iVersion, 7,
                  value.m_aLuxuryAllocations.get());

    ReadIndexHashArrayVersioned(stream, value.m_aiReservedResources.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 9, 0);
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >& kArray =
        value.m_aiReservedResources.edit();
    for (int* itr = kArray.begin(); itr != kArray.end(); ++itr) {
        if (*itr < 0) *itr = 0;
    }

    ReadIndexHashArrayVersioned(stream, value.m_aiBannedResources.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 11, 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiNoCapResources.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 11, 0);
    ReadIndexHashArrayVersioned(stream, value.m_iExportResourceExtracted.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 12, 0);
    ReadIndexHashArrayVersioned(stream, value.m_iImportResourceExtracted.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 12, 0);
    ReadIndexHashArrayVersioned(stream, value.m_iFreeResourcesExtracted.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 12, 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiExtraAccumulationModifier.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 13, 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiResourceStockpileCapModifier.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 14, 0);

    ReadIndexHashArrayVersioned(stream, value.m_aUnitResourceDemandPerTurn.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 15, 0);
    ReadIndexHashArrayVersioned(stream, value.m_aPowerResourceDemandPerTurn.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 15, 0);
    return stream;
}

} // namespace Serialization

// XP2 reads the city ID without an exception edge while visiting purchased plots.
template const uint& FAutoVariable<uint, GameCore::City::IInstance>::get() const;

// XP2 looks up Resource definitions without an exception cleanup.
template GameCore::Definition::Resource* const& std::vector<GameCore::Definition::Resource*>::operator[](size_t) const;

namespace GameCore::Player {

// Linux XP2 RVA 0x2b6bd70
Resources::Resources(const GameCore::Player::Instance *)
    : m_syncArchive(*this, AutoVariableString("Player::Resources"), AutoVariable::GetSyncManager()),
      m_aFreeResourceVisibility(AutoVariableString("m_aFreeResourceVisibility"), m_syncArchive),
      m_iExtraAmenitiesPerOwnedLuxuryResource(AutoVariableString("m_iExtraAmenitiesPerOwnedLuxuryResource"), m_syncArchive),
      m_iExtraAmenitiesPerOwnedBonusResource(AutoVariableString("m_iExtraAmenitiesPerOwnedBonusResource"), m_syncArchive),
      m_bFullAccessOneStrategic(AutoVariableString("m_bFullAccessOneStrategic"), m_syncArchive),
      m_iPreventHarvestResource(AutoVariableString("m_iPreventHarvestResource"), m_syncArchive),
      m_aResourceOwnership(AutoVariableString("m_aResourceOwnership"), m_syncArchive),
      m_aAccumulatedResourcePerTurn(AutoVariableString("m_aAccumulatedResourcePerTurn"), m_syncArchive),
      m_aUnitResourceDemandPerTurn(AutoVariableString("m_aUnitResourceDemandPerTurn"), m_syncArchive),
      m_aPowerResourceDemandPerTurn(AutoVariableString("m_aPowerResourceDemandPerTurn"), m_syncArchive),
      m_aLuxuryAllocations(AutoVariableString("m_aLuxuryAllocations"), m_syncArchive),
      m_aiReservedResources(AutoVariableString("m_aiReservedResources"), m_syncArchive),
      m_aiBannedResources(AutoVariableString("m_aiBannedResources"), m_syncArchive),
      m_aiNoCapResources(AutoVariableString("m_aiNoCapResources"), m_syncArchive),
      m_iExportResourceExtracted(AutoVariableString("m_iExportResourceExtracted"), m_syncArchive),
      m_iImportResourceExtracted(AutoVariableString("m_iImportResourceExtracted"), m_syncArchive),
      m_iFreeResourcesExtracted(AutoVariableString("m_iFreeResourcesExtracted"), m_syncArchive),
      m_aiExtraAccumulationModifier(AutoVariableString("m_aiExtraAccumulationModifier"), m_syncArchive),
      m_aiResourceStockpileCapModifier(AutoVariableString("m_aiResourceStockpileCapModifier"), m_syncArchive),
      m_pPlayer() {}

// Linux XP2 RVA 0x2b6b890
void Resources::Reset() {
    m_aFreeResourceVisibility.edit().clear();
    m_aFreeResourceVisibility.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), false);
    m_iExtraAmenitiesPerOwnedLuxuryResource = 0;
    m_iExtraAmenitiesPerOwnedBonusResource = 0;
    m_bFullAccessOneStrategic = false;
    m_iPreventHarvestResource = 0;

    m_aResourceOwnership.edit().clear();
    m_aAccumulatedResourcePerTurn.edit().Reset(FixedPoint(0));
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > ownership;
    ownership.resize(3, 0);
    m_aResourceOwnership.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), ownership);
    m_aiReservedResources.edit().clear();
    m_aiReservedResources.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    m_aiBannedResources.edit().clear();
    m_aiBannedResources.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    m_aiNoCapResources.edit().clear();
    m_aiNoCapResources.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    m_iExportResourceExtracted.edit().clear();
    m_iExportResourceExtracted.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    m_iImportResourceExtracted.edit().clear();
    m_iImportResourceExtracted.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    m_iFreeResourcesExtracted.edit().clear();
    m_iFreeResourcesExtracted.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    m_aiExtraAccumulationModifier.edit().clear();
    m_aiExtraAccumulationModifier.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    m_aiResourceStockpileCapModifier.edit().clear();
    m_aiResourceStockpileCapModifier.edit().resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);

    m_aUnitResourceDemandPerTurn.edit().Reset(FixedPoint(0));
    m_aPowerResourceDemandPerTurn.edit().Reset(FixedPoint(0));
}

// Linux XP2 RVA 0x2b6c650
void Resources::Initialize(GameCore::Player::Instance * player) {
    m_pPlayer = GameCore::ParentPtr<GameCore::Player::Instance>(player);
    Reset();
    const GameCore::PlayerTypes ePlayer = GetPlayer().GetID();
    const GameCore::Player::ComponentID kComponentID(ePlayer, 0, GameCore::Player::ComponentID::PLAYER_RESOURCES);
    m_syncArchive.SetID(kComponentID.GetBits());
}

// Linux XP2 RVA 0x2b6d0f0
void Resources::GetAvailableResourceAmounts(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] += GetAvailableResourceAmount(resource, true);
        const int cap = GetResourceStockpileCap(resource);
        if (cap > 0 && amounts[static_cast<int>(resource)] > cap) amounts[static_cast<int>(resource)] = cap;
    }
}

// Linux XP2 RVA 0x2b6d200
int Resources::GetResourceStockpileCap(ResourceTypes resource) const {
    int cap = 0;
    if (resource != ResourceTypes(-1)) {
        const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(resource));
        const auto * const pkConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetTypeHash());
        if (pkConsumption != nullptr) {
            const int baseCap = pkConsumption->GetStockpileCap();
            cap = GameCore::Rules::Economic::Get().AdjustForGameSpeed(baseCap);
            cap += m_aiResourceStockpileCapModifier.get()[static_cast<uint>(resource)];
        }
    }
    return cap;
}

// Linux XP2 RVA 0x2b6d290
void Resources::GetExportedResourceAmounts(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] += GetResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_EXPORTED, true);
    }
}

// Linux XP2 RVA 0x2b6d340
void Resources::GetReservedResourceAmounts(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] += GetReservedResourceAmount(resource);
    }
}

// Linux XP2 RVA 0x2b6d3f0
void Resources::GetAccumulatedResourcesPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] += GetResourceAccumulationPerTurn(resource).AsInt();
    }
}

// Linux XP2 RVA 0x2b6d600
void Resources::GetUnitResourceDemandsPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    const auto & resources = GameCore::Definitions::GetResourceDefinitions();
    for (const auto * const pkResourceInfo : resources) {
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] = GetPlayer().GetUnits().GetResourceDemandPerTurn(resource);
    }
}

// Linux XP2 RVA 0x2b6d720
void Resources::GetPowerResourceDemandsPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    const GameCore::PlayerTypes ePlayer = m_pPlayer->GetID();
    (void)ePlayer;
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] = m_aPowerResourceDemandPerTurn.get()[static_cast<int>(resource)].AsInt();
    }
}

// Linux XP2 RVA 0x2b6d9d0
void Resources::BeginImportResource(ResourceTypes resource, int amount) {
    GameCore::Game::Instance * const pkGame = GameCore::Context::Globals::GetGame();
    pkGame->GetSignals().OnImportResource.Dispatch(GetPlayer(), resource, amount);
    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED, amount);
}

// Linux XP2 RVA 0x2b6dbc0
void Resources::GetCityStateResourcesPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    const auto & minors = GameCore::Context::Globals::GetPlayerManager().GetAliveMinors();
    for (GameCore::Player::Instance * const & minorCiv : minors) {
        if (minorCiv->GetInfluence().GetSuzerain() != GetPlayer().GetID()) continue;
        const auto & resources = GameCore::Definitions::GetResourceDefinitions();
        for (const auto * const pkResourceInfo : resources) {
            if (pkResourceInfo == nullptr) continue;
            const auto * const pResourceConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetTypeHash());
            if (pResourceConsumption == nullptr || !pResourceConsumption->IsAccumulate()) continue;
            const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
            const int iAmount = minorCiv->GetResources().GetResourceAccumulationPerTurn(resource).AsInt();
            amounts[static_cast<int>(resource)] += iAmount;
            if (minorCiv->GetInfluence().GetCopyStrategicsCount(m_pPlayer->GetID()) > 0)
                amounts[static_cast<int>(resource)] += iAmount;
        }
    }
}

// Linux XP2 RVA 0x2b6de60
void Resources::GetResourcesExtractedByCity(uint cityID, GameCore::Player::ResourceSourceArray & kList) const {
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    GameCore::Player::CityID kCityID(GetPlayer().GetID(), cityID);
    const GameCore::Map::CityPlots & kMapCityPlots = kMap.GetCityPlots();
    GameCore::Map::CityPlotArray kPlots;
    kMapCityPlots.GetPurchasedPlots(kCityID, kPlots);
    for (int iPlot : kPlots) {
        const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlot);
        if (pkPlot != nullptr) {
            ResourceTypes eResource = GetResourceExtractableAt(pkPlot);
            if (eResource != ResourceTypes(-1)) {
                GameCore::Player::ResourceSource kSource;
                kSource.m_eResource = eResource;
                kSource.m_uiPlotIndex = static_cast<uint>(iPlot);
                kSource.m_bPillaged = pkPlot->IsImprovementPillaged();
                const auto pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(eResource));
                if (pkResourceInfo != nullptr) {
                    const auto pkResourceConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetTypeHash());
                    if (pkResourceConsumption != nullptr && pkResourceConsumption->IsAccumulate()) {
                        int iExtractionRate = pkResourceConsumption->GetBaseExtractionRate();
                        ImprovementTypes eImprovement = pkPlot->GetImprovementType();
                        if (eImprovement != ImprovementTypes(-1) && !pkPlot->IsImprovementPillaged())
                            iExtractionRate += pkResourceConsumption->GetImprovedExtractionRate();
                        kSource.m_iResourceAmount = iExtractionRate;
                    } else {
                        kSource.m_iResourceAmount = pkPlot->GetResourceCount();
                    }
                }
                kList.push_back(kSource);
            }
        }
    }
}

// Linux XP2 RVA 0x2b6e020
void Resources::GetResourcesExtractedByCity(uint cityID, GameCore::Player::ResourceSourceSummaryArray & kList) const {
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    GameCore::Player::CityID kCityID(GetPlayer().GetID(), cityID);
    const GameCore::Map::CityPlots & kMapCityPlots = kMap.GetCityPlots();
    GameCore::Map::CityPlotArray kPlots;
    kMapCityPlots.GetPurchasedPlots(kCityID, kPlots);
    for (int iPlot : kPlots) {
        const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlot);
        if (pkPlot != nullptr) {
            ResourceTypes eResource = GetResourceExtractableAt(pkPlot);
            if (eResource != ResourceTypes(-1)) {
                auto itr = std::find_if(kList.begin(), kList.end(), [&eResource](const GameCore::Player::ResourceSourceSummary & entry) {
                    return entry.m_eResource == eResource;
                });
                int iResourceAmount = 0;
                const auto pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(eResource));
                if (pkResourceInfo != nullptr) {
                    const auto pkResourceConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(
                        pkResourceInfo->GetTypeHash());
                    if (pkResourceConsumption != nullptr && pkResourceConsumption->IsAccumulate()) {
                        int iExtractionRate = pkResourceConsumption->GetBaseExtractionRate();
                        ImprovementTypes eImprovement = pkPlot->GetImprovementType();
                        if (eImprovement != ImprovementTypes(-1) && !pkPlot->IsImprovementPillaged()) {
                            iExtractionRate += pkResourceConsumption->GetImprovedExtractionRate();
                        } else if (eImprovement == ImprovementTypes(-1)) {
                            const GameCore::District::Instance * pkDistrict =
                                GameCore::City::CManager::GetDistrictAt(static_cast<uint>(iPlot));
                            if (pkDistrict != nullptr && pkDistrict->IsComplete() && !pkDistrict->IsPillaged())
                                iExtractionRate += pkResourceConsumption->GetImprovedExtractionRate();
                        }
                        iResourceAmount = iExtractionRate;
                    } else {
                        iResourceAmount = pkPlot->GetResourceCount();
                    }
                }
                if (itr != kList.end()) {
                    itr->m_iResourceAmount += iResourceAmount;
                    itr->m_bAnyPillaged |= pkPlot->IsImprovementPillaged();
                } else {
                    GameCore::Player::ResourceSourceSummary kSource;
                    kSource.m_eResource = eResource;
                    kSource.m_bAnyPillaged = pkPlot->IsImprovementPillaged();
                    kSource.m_iResourceAmount = iResourceAmount;
                    kList.push_back(kSource);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2b6dda0
void Resources::GetBonusResourcesPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] += GetResourceImportedExtracted(resource);
        amounts[static_cast<int>(resource)] += GetFreeResourcesExtracted(resource);
    }
}

// Linux XP2 RVA 0x2b6c6c0
bool Resources::IsResourceVisible(ResourceTypes resource) const {
    if (resource != ResourceTypes(-1)) {
        const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(resource));
        if (pkResourceInfo != nullptr) {
            if (m_aFreeResourceVisibility.get()[pkResourceInfo->GetCollectionIndex()]) return true;

            if (GetPlayer().GetInfluence().HasSuzerain()) {
                const GameCore::Player::Instance & kSuzerain =
                    GameCore::Context::Globals::GetPlayer(GetPlayer().GetInfluence().GetSuzerain());
                if (kSuzerain.GetResources().IsResourceVisible(resource)) return true;
            }

            for (auto* const pkResourceConditionInfo : GameCore::Definitions::GetResource_ConditionDefinitions()) {
                if (pkResourceConditionInfo == nullptr) continue;
                if (pkResourceConditionInfo->GetResourceTypeHash() == pkResourceInfo->GetResourceTypeHash()) {
                    if (pkResourceConditionInfo->IsUnlocksFromEffect()) return false;
                }
            }

            const GameCore::Definition::Technology * const pkTechInfo = pkResourceInfo->GetPrereqTechReference();
            const GameCore::Definition::Civic * const pkCivicInfo = pkResourceInfo->GetPrereqCivicReference();
            if (pkTechInfo != nullptr && !GetPlayer().GetTechs().HasTech(static_cast<TechTypes>(pkTechInfo->GetCollectionIndex()))) return false;
            if (pkCivicInfo != nullptr && !GetPlayer().GetCulture().HasCivic(static_cast<CivicTypes>(pkCivicInfo->GetCollectionIndex()))) return false;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b6c8d0
void Resources::SetFreeResourceVisibility(ResourceTypes resource) {
    const int index = static_cast<int>(resource);
    if (index < 0) return;
    auto & visibility = m_aFreeResourceVisibility.get();
    if (static_cast<uint>(index) >= visibility.size() || visibility[index]) return;
    m_aFreeResourceVisibility.edit()[index] = true;
    GameCore::Game::Instance * const pkGame = GameCore::Context::Globals::GetGame();
    if (pkGame != nullptr)
        pkGame->GetSignals().OnPlayerResourceVisibilityChanged.Dispatch(m_pPlayer.edit(), resource);
    RevealResourceOnVisibleTiles(resource);
}

// Linux XP2 RVA 0x2b6c980
void Resources::RevealResourceOnVisibleTiles(ResourceTypes resource) {
    GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::EditMap();
    GameCore::Map::Resource::Builder & kResourceBuilder = pkMap->GetResourceBuilder();
    const GameCore::PlayerTypes player = m_pPlayer->GetID();
    const GameCore::Map::Player::Visibility::Instance & playerVis =
        GameCore::Context::Globals::GetPlayerVisibility(player);
    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
    const int iNumPlots = pkMap->GetPlotCount();
    for (int iI = 0; iI < iNumPlots; ++iI) {
        const GameCore::Map::Plot::Instance * const pkPlot =
            GameCore::Context::Globals::GetMap()->GetPlotUnchecked(iI);
        const GameCore::ResourceTypes plotResource = pkPlot->GetResourceType();
        if (plotResource != ResourceTypes(-1) && plotResource == resource) {
            kResourceBuilder.UpdateRevealedAt(pkPlot, m_pPlayer->GetID());
            const GameCore::RevealedState eVisState = playerVis.GetRevealedState(iI);
            if (static_cast<int>(eVisState) != 0) {
                pkMap->GetPlayerVisibility().RefreshVisibility(m_pPlayer->GetID(), iI, eVisState,
                    GameCore::Map::Player::Visibility::VISIBILITY_MASK_RESOURCES);
                if (GetResourceExtractableAt(pkPlot) == resource)
                    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, pkPlot->GetResourceCount());

                GameCore::Game::Instance * const pkGame = GameCore::Context::Globals::GetGame();
                auto& kGameSignals = pkGame->GetSignals();
                kGameSignals.OnPlayerResourcesPlotVisibilityChanged.Dispatch(m_pPlayer.edit(), resource, pkPlot);
                if (m_pPlayer->GetID() == pkPlot->GetOwner()) {
                    const auto * const resourceInfo = GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(resource));
                    if (resourceInfo) {
                        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_DISCOVER_RESOURCE_MESSAGE");
                        Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_DISCOVER_RESOURCE_SUMMARY");
                        szSummary.PushArgument(resourceInfo->GetName());
                        GameCore::Reporting::Notification::Send(m_pPlayer->GetID(),
                            0x36460f2d, pkPlot->GetLocation(), szMessage, szSummary);
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2b6d820
void Resources::ChangeResourceAmount(ResourceTypes resource, ResourceOwnershipTypes ownership, int amount) {
    const int index = static_cast<int>(resource);
    const int kind = static_cast<int>(ownership);
    if (index < 0) return;
    if (static_cast<uint>(index) >= m_aResourceOwnership.get().size() || static_cast<uint>(kind) > 2) return;
    const GameCore::PlayerTypes ePlayer = m_pPlayer->GetID();
    (void)ePlayer;
    const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(index));
    if (pkResourceInfo == nullptr) return;
    const auto * const pkConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetResourceTypeHash());
    const bool bAccumulatedResource = pkConsumption != nullptr && pkConsumption->IsAccumulate();
    if ((kind == 1 || kind == 2) && bAccumulatedResource) return;
    int & iCurrentAmount = m_aResourceOwnership.edit()[index][kind];
    iCurrentAmount += amount;
    if (bAccumulatedResource && iCurrentAmount < 0) iCurrentAmount = 0;
    GameCore::Game::Instance * const pkGame = GameCore::Context::Globals::GetGame();
    if (pkGame != nullptr) {
        if (!pkGame->IsUninitializing()) AllocateLuxuries();
        GameCore::Game::Signals & kGameSignals = pkGame->GetSignals();
        kGameSignals.OnPlayerResourcesChanged.Dispatch(m_pPlayer.edit(), resource, ownership, amount);
    }
    GameCore::Reporting::Event::Send(0x1153df52, static_cast<int>(GetPlayer().GetID()), index);
}

// Linux XP2 RVA 0x2b70290
void Resources::DoTurnDeactivate() {
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        const auto * const pkConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetTypeHash());
        if (pkConsumption == nullptr || !pkConsumption->IsAccumulate()) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        const int amount = GetResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
        if (amount <= 0) continue;
        const int cap = GetResourceStockpileCap(resource);
        if (amount > cap) ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, cap - amount);
    }
}

// Linux XP2 RVA 0x2b6e2d0
void Resources::DoTurnActivate() {
    IncrementAccumulatedResources();
    AllocateLuxuries();
    GameCore::Game::NationalParks::Edit().ComputeParkAmenitiesForPlayer(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2b70060
void Resources::CheckNotifications() {
    const auto & resources = GameCore::Definitions::GetResourceDefinitions();
    for (const auto * const resourceInfo : resources) {
        const auto * const consumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(
            resourceInfo->GetTypeHash());
        if (nullptr == consumption || !consumption->IsAccumulate()) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(resourceInfo->GetCollectionIndex());
        (void)IsObsolete(resource);
        const FixedPoint demand = GetUnitResourceDemandPerTurn(resource) + GetPowerResourceDemandPerTurn(resource);
        if (GetResourceAccumulationPerTurn(resource) < FixedPoint(demand.AsInt())) {
            GameCore::Interfaces::IScriptSystem1 * const pScriptSystem = GameCore::Context::Globals::GetScriptSystem();
            GameCore::Interfaces::IScriptSystemArgs1 * const pArgs = pScriptSystem->CreateArgs();
            pArgs->Push(static_cast<int>(m_pPlayer->GetID()));
            pArgs->Push(static_cast<int>(resource));
            bool bSuccess;
            GameCore::Lua::Utility::CallHook(pScriptSystem, "AdvisorNegativeResourceRate", pArgs, bSuccess);
            pScriptSystem->DestroyArgs(pArgs);
        }
    }
}

// Linux XP2 RVA 0x2b6e310
void Resources::IncrementAccumulatedResources() {
    m_aAccumulatedResourcePerTurn.edit().Reset();
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    GameCore::Reporting::Event::BeginBlock(0x1153df52u);
    (void)m_pPlayer->GetID();

    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
    for (auto * kRes : kResources) {
        const auto * const pkConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(kRes->GetTypeHash());
        if (pkConsumption == nullptr || !pkConsumption->IsAccumulate()) continue;
        const ResourceTypes eResource = static_cast<ResourceTypes>(kRes->GetCollectionIndex());
        (void)IsObsolete(eResource);
        if (GetResourceImportedExtracted(eResource) > 0)
            ChangeResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED,
                GetResourceImportedExtracted(eResource));
        if (GetFreeResourcesExtracted(eResource) > 0)
            ChangeResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED,
                GetFreeResourcesExtracted(eResource));
    }

    GameCore::Player::Cities & kPlayerCities = m_pPlayer->EditCities();
    ResourceTypes eSendResource = ResourceTypes(-1);
    for (auto it = kPlayerCities.Begin(); it != kPlayerCities.End(); ++it) {
        const GameCore::Map::CityPlots & kMapCityPlots = kMap.GetCityPlots();
        ::eastl::vector<int, ::eastl::allocator> kPlots;
        const GameCore::Player::CityID kCityID(m_pPlayer->GetID(), it->GetID());
        kMapCityPlots.GetPurchasedPlots(kCityID, kPlots);
        for (const int iPlot : kPlots) {
            const GameCore::Map::Plot::Instance * const pkPlot = kMap.GetPlot(iPlot);
            if (!pkPlot) continue;
            const ResourceTypes eResource = GetVisibleResource(pkPlot->GetResourceType());
            if (eResource == ResourceTypes(-1)) continue;
            const GameCore::Definition::Resource * const resourceInfo =
                GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(eResource));
            // XP2 reads the visible resource definition before checking its pointer.
            const auto & kConsumptionDefinitions = GameCore::Definitions::GetResource_ConsumptionDefinitions();
            const auto pkConsumption = kConsumptionDefinitions.Find(resourceInfo->GetTypeHash());
            if (!resourceInfo || !pkConsumption || IsObsolete(eResource)) continue;
            if (!pkConsumption->IsAccumulate()) continue;

            int iExtractionRate = pkConsumption->GetBaseExtractionRate();
            bool bCanExtractResource = false;
            const ImprovementTypes eImprovement = pkPlot->GetImprovementType();
            if (eImprovement != ImprovementTypes(-1) && !pkPlot->IsImprovementPillaged()) {
                const GameCore::Definition::Improvement * const improvementInfo =
                    GameCore::Definitions::GetImprovementDefinitions().Find(static_cast<uint>(eImprovement));
                if (improvementInfo != nullptr) {
                    const auto & kValidResources = improvementInfo->GetValidResources();
                    for (const auto& pResource : kValidResources) {
                        if (pResource == nullptr) continue;
                        const auto * const pResourceRef = pResource->GetResourceReference();
                        if (pResourceRef && pResourceRef->GetResourceTypeHash() == resourceInfo->GetResourceTypeHash())
                            bCanExtractResource = true;
                    }
                }
            }
            if (!bCanExtractResource) {
                const GameCore::District::Instance * const pkDistrict =
                    it->GetDistricts().GetDistrictAt(pkPlot->GetIndex());
                if (pkDistrict != nullptr && !pkDistrict->IsPillaged()) bCanExtractResource = true;
            }
            if (bCanExtractResource) {
                iExtractionRate += pkConsumption->GetImprovedExtractionRate();
                int iPlayerExtraAccumulation = GetExtraAccumulationModifier(eResource);
                if (iPlayerExtraAccumulation < 0) iPlayerExtraAccumulation = 0;
                iExtractionRate += iPlayerExtraAccumulation;

                if (it->GetResources().GetExtraAccumulationModifier() > 0)
                    iExtractionRate += it->GetResources().GetExtraAccumulationModifier();
                if (it->GetResources().GetExtraAccumulationSpecificResourceModifier(eResource) > 0)
                    iExtractionRate += it->GetResources().GetExtraAccumulationSpecificResourceModifier(eResource);
                if (it->GetResources().GetExtraAccumulationForStrategicDiversityModifier() > 0) {
                    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
                    for (auto * kRes : kResources) {
                        const auto * const pkConsumption =
                            GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(kRes->GetTypeHash());
                        if (pkConsumption == nullptr || !pkConsumption->IsAccumulate()) continue;
                        const ResourceTypes eResource = static_cast<ResourceTypes>(kRes->GetCollectionIndex());
                        if (it->GetResources().CountLocalResourceTypes(eResource, true) > 0)
                            iExtractionRate += it->GetResources().GetExtraAccumulationForStrategicDiversityModifier();
                    }
                }
            }

            const GameCore::TerrainTypes eTerrainType = pkPlot->GetTerrainType();
            int iTerrainExtraction = 1;
            if (eTerrainType != GameCore::TerrainTypes(-1)) {
                const GameCore::Player::CityID kOwningCityID = pkPlot->GetCityAttributes().GetOwningCity();
                const GameCore::City::Instance * const pkOwningCity = GameCore::City::CManager::GetCity(kOwningCityID);
                if (pkOwningCity != nullptr)
                    iTerrainExtraction = pkOwningCity->GetResources().GetExtraAccumulationTerrainModifier(eTerrainType);
                if (iTerrainExtraction > 0) {
                    const FixedPoint xExtractionRate =
                        FixedPoint(iExtractionRate) * FixedPoint(100 + iTerrainExtraction) / FixedPoint(100);
                    iExtractionRate = xExtractionRate.Ceil();
                }
            }
            if (iExtractionRate == 0) continue;
            ChangeResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, iExtractionRate);
            ChangeAccumulatedResourcesPerTurn(eResource, iExtractionRate);
            eSendResource = eResource;
        }
    }
    GameCore::Reporting::Event::EndBlock(0x1153df52u);
    if (eSendResource != ResourceTypes(-1)) {
        GameCore::Reporting::Event::Send(0x1153df52u,
            static_cast<int>(GetPlayer().GetID()), static_cast<int>(eSendResource));
    }
}

// Linux XP2 RVA 0x2b6f150
void Resources::SupplementCityPowerWithResources() {
    bool bSupplementaryPowerNeeded = false;
    for (auto & kCity : EditPlayer().EditCities()) {
        kCity.EditPower().ResetTemporaryPower();
        if (!kCity.GetPower().IsFullyPowered()) bSupplementaryPowerNeeded = true;
    }
    if (!bSupplementaryPowerNeeded) return;

    using PowerResource = ::eastl::pair<ResourceTypes, int>;
    ::eastl::fixed_vector<PowerResource, 3, true, ::eastl::allocator> vPowerResources;
    for (auto* const pkResourceConsumptionInfo : GameCore::Definitions::GetResource_ConsumptionDefinitions()) {
        if (pkResourceConsumptionInfo == nullptr || pkResourceConsumptionInfo->GetPowerProvided() <= 0) continue;
        const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().Find(
            pkResourceConsumptionInfo->GetResourceTypeHash());
        if (pkResourceInfo == nullptr) continue;
        ResourceTypes eResource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        if (GetResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) <= 0) continue;
        vPowerResources.base_type::push_back(::eastl::make_pair(eResource, pkResourceConsumptionInfo->GetPowerProvided()));
    }
    ::eastl::sort(vPowerResources.begin(), vPowerResources.end(), [this](const PowerResource & lhs, const PowerResource & rhs) {
        if (lhs.second != rhs.second) return lhs.second > rhs.second;
        if (GetResourceAmount(lhs.first, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) ==
            GetResourceAmount(rhs.first, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true)) {
            if (GetResourceAccumulationPerTurn(lhs.first) == GetResourceAccumulationPerTurn(rhs.first))
                return lhs.first > rhs.first;
            if (GetResourceAccumulationPerTurn(lhs.first) > GetResourceAccumulationPerTurn(rhs.first)) return true;
            return false;
        }
        return GetResourceAmount(lhs.first, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) >
            GetResourceAmount(rhs.first, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
    });

    GameCore::Reporting::Event::BeginBlock(0x1153df52u);
    for (const PowerResource & kPowerResource : vPowerResources) {
        ResourceTypes eResource = kPowerResource.first;
        for (auto* const pkBuildingXP2Info : GameCore::Definitions::GetBuilding_XP2Definitions()) {
            if (!pkBuildingXP2Info) continue;
            const auto * const pkBuildingInfo = GameCore::Definitions::GetBuildingDefinitions().Find(
                pkBuildingXP2Info->GetBuildingTypeHash());
            if (pkBuildingInfo == nullptr) continue;
            if (pkBuildingXP2Info->GetResourceTypeConvertedToPowerReference() == nullptr) continue;
            if (static_cast<ResourceTypes>(pkBuildingXP2Info->GetResourceTypeConvertedToPowerReference()->GetCollectionIndex()) != eResource) continue;
            const BuildingTypes eBuilding = static_cast<BuildingTypes>(pkBuildingInfo->GetCollectionIndex());
            for (auto & kCity : EditPlayer().EditCities()) {
                if (!kCity.GetBuildings().HasBuilding(eBuilding) || kCity.GetBuildings().IsPillaged(eBuilding)) continue;
                const GameCore::Map::IInstance * const pkMap = GameCore::Context::Globals::GetMap();
                if (pkMap == nullptr) continue;
                int iTotalResourcesConverted = 0;
                FixedPoint xTotalPowerGenerated(0);
                FixedPoint xExtraPowerAvailable(0);
                const int iPlotIndex = kCity.GetBuildings().GetBuildingLocation(eBuilding);
                const GameCore::Map::Plot::Instance * const pkPlot = pkMap->GetPlot(iPlotIndex);
                if (pkPlot == nullptr) continue;
                const GameCore::District::Instance * const pkPlotDistrict =
                    GameCore::City::CManager::GetDistrict(pkPlot->GetCityAttributes().GetDistrict());
                if (pkPlotDistrict == nullptr) continue;

                GameCore::Player::Resources::ConvertResourceResults kResults = ConvertAvailableResourceToPowerCity(
                    kCity, kCity, pkPlot->GetLocation(), eResource, xExtraPowerAvailable);
                iTotalResourcesConverted = kResults.iNumResourcesConverted;
                xTotalPowerGenerated += kResults.xTotalPowerGenerated;
                xExtraPowerAvailable = kResults.xPowerRemainder;

                int iRegionalRange = pkBuildingInfo->GetRegionalRange();
                if (iRegionalRange > 0) {
                    iRegionalRange += pkPlotDistrict->GetExtraRegionalRange();
                    for (auto & kCityNearby : EditPlayer().EditCities()) {
                        if (kCityNearby.GetComponentID() != kCity.GetComponentID()
                            && pkMap->GetPlotDistance(kCityNearby.GetLocation(), pkPlot->GetLocation()) <= iRegionalRange) {
                            kResults = ConvertAvailableResourceToPowerCity(
                                kCityNearby, kCity, pkPlot->GetLocation(), eResource, xExtraPowerAvailable);
                            iTotalResourcesConverted += kResults.iNumResourcesConverted;
                            xTotalPowerGenerated += kResults.xTotalPowerGenerated;
                            xExtraPowerAvailable = kResults.xPowerRemainder;
                        }
                    }
                }
                if (iTotalResourcesConverted <= 0 || !(xTotalPowerGenerated > FixedPoint(0))) continue;
                if (!GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(
                        pkPlotDistrict->GetLocation())) continue;
                FixedPoint xUsedPower = xTotalPowerGenerated - xExtraPowerAvailable;
                if (!(xUsedPower >= FixedPoint(0))) xUsedPower = 0;
                const auto * const pkResourceInfo =
                    GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(eResource));
                if (pkResourceInfo == nullptr) continue;
                Localization::String szString = Localization::Lookup("LOC_FLOAT_RESOURCE_CONVERTED_TO_POWER");
                String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::Encoding::ASCII> resourceIcon("[ICON_");
                resourceIcon.Append(pkResourceInfo->GetTypeName());
                resourceIcon.AppendLiteral<2>("]");
                szString << iTotalResourcesConverted;
                szString << resourceIcon.c_str();
                szString << xUsedPower.AsInt();
                GameCore::Reporting::Event::Send(
                    0x45b517d6u, kCity.GetComponentID(), pkPlotDistrict->GetLocation(), szString);
            }
        }
    }
    GameCore::Reporting::Event::EndBlock(0x1153df52u);
    if (vPowerResources.size() > 0) {
        GameCore::Reporting::Event::Send(0x37fae0c3u, static_cast<int>(vPowerResources[0].first));
    }
    for (auto & kCity : EditPlayer().EditCities()) kCity.EditPower().CheckNotifications();
}

// Linux XP2 RVA 0x2b6ea90
void Resources::AllocateLuxuries() {
    struct CityHousingLevel {
        uint uiCityID;
        int iPopulation;
        int iAmenitiesWithoutLuxuries;
        int iLuxuryAllocations;
    };
    struct AvailableResource {
        ResourceTypes eResource;
        int iCount;
        int iAmenities;
        bool bNoCap;
    };

    m_aLuxuryAllocations.edit().clear();
    std::vector<CityHousingLevel> aCityHousing;
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator it;
    const GameCore::Player::Cities & kPlayerCities = GetPlayer().GetCities();
    it = kPlayerCities.Begin();
    for (; it != kPlayerCities.End(); ++it) {
        const GameCore::City::Growth & growth = it->GetGrowth();
        CityHousingLevel kThisCitysLevel;
        kThisCitysLevel.uiCityID = it->GetID();
        kThisCitysLevel.iPopulation = it->GetPopulation();
        kThisCitysLevel.iAmenitiesWithoutLuxuries = growth.GetAmenities() - growth.GetAmenitiesFromLuxuries();
        kThisCitysLevel.iLuxuryAllocations = 0;
        aCityHousing.push_back(kThisCitysLevel);
    }
    ASL::StdLib::Sort::sort(aCityHousing.begin(), aCityHousing.end(), [](const CityHousingLevel & lhs, const CityHousingLevel & rhs) {
        return lhs.iAmenitiesWithoutLuxuries - GameCore::Rules::Economic::Get().GetAmenitiesNeeded(lhs.iPopulation) + lhs.iLuxuryAllocations
             < rhs.iAmenitiesWithoutLuxuries - GameCore::Rules::Economic::Get().GetAmenitiesNeeded(rhs.iPopulation) + rhs.iLuxuryAllocations;
    });

    std::vector<AvailableResource> aAvailableResources;
    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
    const int numResources = GameCore::Definitions::GetResourceDefinitions().GetCount();
    const GameCore::EraTypes eCurrentEra = GetPlayer().GetEras().GetEra();
    for (int iI = 0; iI < numResources; ++iI) {
        const ResourceTypes eResource = static_cast<ResourceTypes>(iI);
        if (!GameCore::Map::Resource::Manager::CanAccessResourceForAmenities(GetPlayer(), eResource)) continue;
        int iHappinessThisEra = GameCore::Rules::Economic::Get().GetHappinessInEra(eResource, eCurrentEra);
        const bool bNoCap = IsNoCapResource(eResource);
        int numAvailable = 1;
        if (bNoCap) {
            numAvailable = GetAvailableResourceAmount(eResource, true);
            iHappinessThisEra *= numAvailable;
        }
        if (GameCore::Definition::Utility::IsResourceLuxury(eResource) &&
            HasResource(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED))
            iHappinessThisEra += GetExtraAmenitiesPerOwnedLuxuryResource();
        if (GameCore::Definition::Utility::IsResourceBonus(eResource) &&
            HasResource(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED))
            iHappinessThisEra += GetExtraAmenitiesPerOwnedBonusResource();
        if (iHappinessThisEra > 0) {
            AvailableResource kResource;
            kResource.eResource = eResource;
            kResource.iAmenities = iHappinessThisEra;
            kResource.iCount = numAvailable;
            kResource.bNoCap = bNoCap;
            aAvailableResources.push_back(kResource);
        }
    }
    ASL::StdLib::Sort::sort(aAvailableResources.begin(), aAvailableResources.end(), [](const AvailableResource & lhs, const AvailableResource & rhs) {
        return lhs.iAmenities > rhs.iAmenities;
    });

    for (AvailableResource & resIt : aAvailableResources) {
        auto cityIt = aCityHousing.begin();
        for (int iI = 0; iI < resIt.iAmenities && cityIt != aCityHousing.end(); ++iI) {
            GameCore::Player::CityResource kLuxuryAllocation;
            kLuxuryAllocation.m_cityID = cityIt->uiCityID;
            kLuxuryAllocation.m_eResource = resIt.eResource;
            m_aLuxuryAllocations.edit().push_back(kLuxuryAllocation);
            ++cityIt->iLuxuryAllocations;
            ++cityIt;
            if (resIt.bNoCap && resIt.iCount > 1 && cityIt == aCityHousing.end()) cityIt = aCityHousing.begin();
        }
        ASL::StdLib::Sort::sort(aCityHousing.begin(), aCityHousing.end(), [](const CityHousingLevel & lhs, const CityHousingLevel & rhs) {
            return lhs.iAmenitiesWithoutLuxuries - GameCore::Rules::Economic::Get().GetAmenitiesNeeded(lhs.iPopulation) + lhs.iLuxuryAllocations
                 < rhs.iAmenitiesWithoutLuxuries - GameCore::Rules::Economic::Get().GetAmenitiesNeeded(rhs.iPopulation) + rhs.iLuxuryAllocations;
        });
    }

    GameCore::Reporting::Event::Send(0x3f5e7f8du, static_cast<int>(GetPlayer().GetID()));
}
// Linux XP2 RVA 0x2b6fac0
Resources::ConvertResourceResults Resources::ConvertAvailableResourceToPowerCity(
    GameCore::City::Instance & kCityToPower, GameCore::City::Instance & kCityToConvertResource,
    GameCore::PlotCoord kLocation, ResourceTypes eResource, FixedPoint xExtraPowerAvailable) {
    ConvertResourceResults kResults;
    if (!kCityToPower.GetPower().IsFullyPowered()) {
        const auto * const pkResourceInfo =
            GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(eResource));
        if (pkResourceInfo != nullptr) {
            const auto * const pkResourceConsumptionInfo =
                GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetResourceTypeHash());
            if (pkResourceConsumptionInfo != nullptr && 0 < pkResourceConsumptionInfo->GetPowerProvided()) {
                if (kCityToPower.GetPower().GetMissingPower() > FixedPoint(0) &&
                    xExtraPowerAvailable > FixedPoint(0)) {
                    const FixedPoint xExtraPowerToUse = xExtraPowerAvailable <
                        kCityToPower.GetPower().GetMissingPower()
                        ? xExtraPowerAvailable : kCityToPower.GetPower().GetMissingPower();
                    kCityToPower.EditPower().ChangeTemporaryPower(
                        xExtraPowerToUse, eResource, 0, kCityToConvertResource.GetComponentID(), kLocation);
                    xExtraPowerAvailable -= xExtraPowerToUse;
                }
                if (kCityToPower.GetPower().GetMissingPower() > FixedPoint(0)) {
                    FixedPoint xPowerProvided(pkResourceConsumptionInfo->GetPowerProvided());
                    const GameCore::Player::Instance & kPlayer =
                        GameCore::Context::Globals::GetPlayer(kCityToPower.GetOwner());
                    const GameCore::Player::Governors & kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
                    const GameCore::Governor::Instance * const pkGovernor =
                        kPlayerGovernors.GetAssignedGovernor(&kCityToPower);
                    if (nullptr != pkGovernor)
                        xPowerProvided = xPowerProvided + FixedPoint(pkGovernor->GetResourcePowerProvidedChange());

                    const FixedPoint xResourcesToConvert = kCityToPower.GetPower().GetMissingPower() / xPowerProvided;
                    const int iAvailableResources =
                        GetResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
                    const int iNumResourcesToConvert = iAvailableResources < xResourcesToConvert.Ceil()
                        ? GetResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true)
                        : xResourcesToConvert.Ceil();
                    ChangePowerResourceDemandPerTurn(eResource, iNumResourcesToConvert);
                    ChangeResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED,
                        -iNumResourcesToConvert);
                    GameCore::Game::Climate::Manager::Edit().ConsumeResource(
                        GetPlayer().GetID(), eResource, iNumResourcesToConvert,
                        static_cast<GameCore::ResourceUsageType>(0));

                    if (!(xExtraPowerAvailable == 0)) xExtraPowerAvailable = 0;
                    xExtraPowerAvailable += FixedPoint(xPowerProvided.AsInt() * iNumResourcesToConvert);
                    const FixedPoint xPowerToUse = xExtraPowerAvailable <
                        kCityToPower.GetPower().GetMissingPower()
                        ? xExtraPowerAvailable : kCityToPower.GetPower().GetMissingPower();
                    kCityToPower.EditPower().ChangeTemporaryPower(
                        xPowerToUse, eResource, FixedPoint(iNumResourcesToConvert),
                        kCityToConvertResource.GetComponentID(), kLocation);
                    xExtraPowerAvailable -= xPowerToUse;
                    if (!(xExtraPowerAvailable >= FixedPoint(0))) xExtraPowerAvailable = 0;
                    kResults.iNumResourcesConverted += iNumResourcesToConvert;
                    kResults.xTotalPowerGenerated +=
                        FixedPoint(xPowerProvided.AsInt() * iNumResourcesToConvert);
                }
            }
        }
    }
    kResults.xPowerRemainder = xExtraPowerAvailable;
    return kResults;
}
// Linux XP2 RVA 0x2b6eee0
void Resources::PayResourceMaintenanceCosts() {
    const GameCore::Player::Cities & kPlayerCities = GetPlayer().GetCities();
    for (const auto & kCity : kPlayerCities) {
        const auto & costs = GameCore::Definitions::GetBuilding_ResourceCostDefinitions();
        for (const auto * const pkBuildingResourceCostInfo : costs) {
            if (pkBuildingResourceCostInfo == nullptr) continue;
            if (pkBuildingResourceCostInfo->GetBuildingReference() == nullptr) continue;
            const BuildingTypes eBuilding = static_cast<BuildingTypes>(
                pkBuildingResourceCostInfo->GetBuildingReference()->GetCollectionIndex());
            if (eBuilding == BuildingTypes(-1) || !kCity.GetBuildings().HasBuilding(eBuilding) ||
                kCity.GetBuildings().IsPillaged(eBuilding)) continue;
            if (pkBuildingResourceCostInfo->GetResourceReference() == nullptr) continue;
            if (pkBuildingResourceCostInfo->GetPerTurnMaintenanceCost() <= 0) continue;
            const ResourceTypes eResource = static_cast<ResourceTypes>(
                pkBuildingResourceCostInfo->GetResourceReference()->GetCollectionIndex());
            if (!HasResource(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED)) continue;
            const int iAmountToUse =
                GetResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) <
                    pkBuildingResourceCostInfo->GetPerTurnMaintenanceCost()
                    ? GetResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true)
                    : pkBuildingResourceCostInfo->GetPerTurnMaintenanceCost();
            ChangeResourceAmount(eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -iAmountToUse);
            m_aAccumulatedResourcePerTurn.edit()[static_cast<int>(eResource)] -= FixedPoint(iAmountToUse);
            GameCore::Game::Climate::Manager::Edit().ConsumeResource(
                GetPlayer().GetID(), eResource, iAmountToUse, static_cast<GameCore::ResourceUsageType>(0));
        }
    }
}

// Linux XP2 RVA 0x2b70840
void Resources::OnImprovementConstructed(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & params) {
    if (plot == nullptr || plot->GetOwner() != GetPlayer().GetID()) return;
    const ResourceTypes newResource = GetResourceExtractableAt(plot, params.m_eType);
    const ResourceTypes oldResource = GetResourceExtractableAt(plot, ImprovementTypes(-1));
    HandleResourceChangeOnTile(plot, oldResource, newResource);
}

// Linux XP2 RVA 0x2b708c0
void Resources::HandleResourceChangeOnTile(const GameCore::Map::Plot::Instance * plot, ResourceTypes oldResource, ResourceTypes newResource) {
    if (oldResource == newResource || plot == nullptr || (oldResource != ResourceTypes(-1) && newResource != ResourceTypes(-1))) return;
    if (oldResource == ResourceTypes(-1) && newResource != ResourceTypes(-1)) {
        const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(newResource));
        if (pkResourceInfo == nullptr) return;
        const auto * const pkConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetResourceTypeHash());
        if (pkConsumption != nullptr && pkConsumption->IsAccumulate()) return;
        ChangeResourceAmount(newResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, plot->GetResourceCount());
        return;
    }
    if (oldResource != ResourceTypes(-1) && newResource == ResourceTypes(-1)) {
        const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(oldResource));
        if (pkResourceInfo == nullptr) return;
        const auto * const pkConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetResourceTypeHash());
        if (pkConsumption != nullptr && pkConsumption->IsAccumulate()) return;
        ChangeResourceAmount(oldResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -plot->GetResourceCount());
    }
}

// Linux XP2 RVA 0x2b709c0
void Resources::OnImprovementRepaired(GameCore::Map::Plot::Instance * plot, ImprovementTypes improvement) {
    if (plot == nullptr || plot->GetOwner() != GetPlayer().GetID()) return;
    const ResourceTypes newResource = GetResourceExtractableAt(plot, improvement);
    const ResourceTypes oldResource = GetResourceExtractableAt(plot, ImprovementTypes(-1));
    HandleResourceChangeOnTile(plot, oldResource, newResource);
}

// Linux XP2 RVA 0x2b70a40
void Resources::OnImprovementPillaged(GameCore::Map::Plot::Instance * plot, ImprovementTypes improvement) {
    if (plot == nullptr || plot->GetOwner() != GetPlayer().GetID()) return;
    const ResourceTypes newResource = GetResourceExtractableAt(plot, ImprovementTypes(-1));
    const ResourceTypes oldResource = GetResourceExtractableAt(plot, improvement);
    HandleResourceChangeOnTile(plot, oldResource, newResource);
}

// Linux XP2 RVA 0x2b70b40
void Resources::OnDistrictConstructed(const GameCore::District::Instance * district) {
    if (nullptr == district || district->GetPlot() == nullptr || district->GetDefinition() == nullptr ||
        district->GetOwner() != GetPlayer().GetID() || district->GetDefinition()->IsInternalOnly()) return;
    const ResourceTypes newResource = GetResourceExtractableAt(district->GetPlot(), district->GetType());
    const ResourceTypes oldResource = GetResourceExtractableAt(district->GetPlot(), DistrictTypes(-1));
    if (GameCore::Definition::Utility::IsResourceArtifact(newResource)) {
        GameCore::Map::Resource::Builder & kResourceBuilder = GameCore::Context::Globals::EditMap()->GetResourceBuilder();
        GameCore::Map::Plot::Instance * const mutablePlot = GameCore::Context::Globals::EditMap()->EditPlot(district->GetLocation());
        kResourceBuilder.SetResourceType(mutablePlot, ResourceTypes(-1), 0);
        return;
    }
    HandleResourceChangeOnTile(district->GetPlot(), oldResource, newResource);
}

// Linux XP2 RVA 0x2b70c70
void Resources::OnDistrictRepaired(const GameCore::District::Instance * district) {
    if (district == nullptr || nullptr == district->GetPlot() || district->GetDefinition() == nullptr ||
        district->GetOwner() != GetPlayer().GetID() || district->GetDefinition()->IsInternalOnly()) return;
    const ResourceTypes newResource = GetResourceExtractableAt(district->GetPlot(), district->GetType());
    const ResourceTypes oldResource = GetResourceExtractableAt(district->GetPlot(), DistrictTypes(-1));
    HandleResourceChangeOnTile(district->GetPlot(), oldResource, newResource);
}

// Linux XP2 RVA 0x2b70d40
void Resources::OnDistrictPillaged(const GameCore::District::Instance * district) {
    if (district == nullptr || nullptr == district->GetPlot() || district->GetDefinition() == nullptr ||
        district->GetOwner() != GetPlayer().GetID() || district->GetDefinition()->IsInternalOnly()) return;
    const ResourceTypes newResource = GetResourceExtractableAt(district->GetPlot(), DistrictTypes(-1));
    const ResourceTypes oldResource = GetResourceExtractableAt(district->GetPlot(), district->GetType());
    HandleResourceChangeOnTile(district->GetPlot(), oldResource, newResource);
}

// Linux XP2 RVA 0x2b70e10
void Resources::OnDistrictDestroyed(const GameCore::District::Instance * district) {
    if (district == nullptr || nullptr == district->GetPlot() || district->GetDefinition() == nullptr ||
        district->GetOwner() != GetPlayer().GetID() || district->GetDefinition()->IsInternalOnly()) return;
    const bool bPillaged = district->IsPillaged();
    const bool bComplete = district->IsComplete();
    if (bPillaged || !bComplete) return;
    const ResourceTypes newResource = GetResourceExtractableAt(district->GetPlot(), DistrictTypes(-1));
    const ResourceTypes oldResource = GetResourceExtractableAt(district->GetPlot(), district->GetType());
    HandleResourceChangeOnTile(district->GetPlot(), oldResource, newResource);
}

// Linux XP2 RVA 0x2b70f10
void Resources::OnBuildingConstructed(GameCore::City::Instance * city, BuildingTypes building, int plotIndex, bool originalConstruction) {
    (void)originalConstruction;
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    if (city == nullptr || map == nullptr || city->GetOwner() != GetPlayer().GetID()) return;
    const auto * const buildingInfo = GameCore::Definitions::GetBuildingDefinitions().At(static_cast<uint>(building));
    if (buildingInfo == nullptr || !buildingInfo->IsRequiresPlacement()) return;
    const GameCore::Map::Plot::Instance * const plot = map->GetPlot(plotIndex);
    if (plot == nullptr) return;
    const DistrictTypes cityCenter = static_cast<DistrictTypes>(0x62f1b509u);
    const ResourceTypes newResource = GetResourceExtractableAt(plot, cityCenter);
    const ResourceTypes oldResource = GetResourceExtractableAt(plot, DistrictTypes(-1));
    HandleResourceChangeOnTile(plot, oldResource, newResource);
}

// Linux XP2 RVA 0x2b70fe0
void Resources::OnBuildingDestroyed(GameCore::City::Instance * city, BuildingTypes building, int plotIndex, bool originalConstruction) {
    (void)originalConstruction;
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    if (city == nullptr || map == nullptr || city->GetOwner() != GetPlayer().GetID()) return;
    const auto * const buildingInfo = GameCore::Definitions::GetBuildingDefinitions().At(static_cast<uint>(building));
    if (buildingInfo == nullptr || !buildingInfo->IsRequiresPlacement()) return;
    const GameCore::Map::Plot::Instance * const plot = map->GetPlot(plotIndex);
    if (plot == nullptr) return;
    const DistrictTypes cityCenter = static_cast<DistrictTypes>(0x62f1b509u);
    const ResourceTypes oldResource = GetResourceExtractableAt(plot, DistrictTypes(-1));
    const ResourceTypes newResource = GetResourceExtractableAt(plot, cityCenter);
    HandleResourceChangeOnTile(plot, newResource, oldResource);
}

// Linux XP2 RVA 0x2b704f0
void Resources::OnPlayerTechResearched(GameCore::Player::Instance * pkPlayer, TechTypes tech) {
    if (pkPlayer == nullptr || pkPlayer->GetID() != GetPlayer().GetID()) return;
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr || pkResourceInfo->GetPrereqTech() == nullptr) continue;
        const auto * const pkTechInfo = pkResourceInfo->GetPrereqTechReference();
        if (pkTechInfo == nullptr || static_cast<TechTypes>(pkTechInfo->GetCollectionIndex()) != tech) continue;
        const auto * const pkCivicInfo = pkResourceInfo->GetPrereqCivicReference();
        if (pkCivicInfo != nullptr) {
            const CivicTypes eCivic = static_cast<CivicTypes>(pkCivicInfo->GetCollectionIndex());
            if (!pkPlayer->GetCulture().HasCivic(eCivic)) continue;
        }
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        GameCore::Game::Instance * const pkGame = GameCore::Context::Globals::GetGame();
        if (pkGame != nullptr) pkGame->GetSignals().OnPlayerResourceVisibilityChanged.Dispatch(m_pPlayer.edit(), resource);
        RevealResourceOnVisibleTiles(resource);
    }
}

// Linux XP2 RVA 0x2b70650
void Resources::OnPlayerCivicCulturevated(GameCore::Player::Instance * pkPlayer, CivicTypes civic) {
    if (pkPlayer == nullptr || pkPlayer->GetID() != GetPlayer().GetID()) return;
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr || pkResourceInfo->GetPrereqCivic() == nullptr) continue;
        const auto * const pkCivicInfo = pkResourceInfo->GetPrereqCivicReference();
        if (pkCivicInfo == nullptr || static_cast<CivicTypes>(pkCivicInfo->GetCollectionIndex()) != civic) continue;
        const auto * const pkTechInfo = pkResourceInfo->GetPrereqTechReference();
        if (pkTechInfo != nullptr) {
            const TechTypes eTech = static_cast<TechTypes>(pkTechInfo->GetCollectionIndex());
            if (!pkPlayer->GetTechs().HasTech(eTech)) continue;
        }
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        GameCore::Game::Instance * const pkGame = GameCore::Context::Globals::GetGame();
        if (pkGame != nullptr) pkGame->GetSignals().OnPlayerResourceVisibilityChanged.Dispatch(m_pPlayer.edit(), resource);
        RevealResourceOnVisibleTiles(resource);
    }
}

// Linux XP2 RVA 0x2b707b0
void Resources::OnResourceTraded(ResourceTypes resource, const GameCore::Player::CityID & fromCity, const GameCore::Player::CityID & toCity) {
    if (resource == ResourceTypes(-1)) return;
    if (fromCity.GetOwner() == GetPlayer().GetID())
        ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -1);
    if (toCity.GetOwner() == GetPlayer().GetID())
        ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, 1);
}

// Linux XP2 RVA 0x2b71210
void Resources::ChangeResourceStockpileCapModifier(ResourceTypes resource, int iModifier) {
    if (resource == ResourceTypes(-1)) return;
    const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(resource));
    if (pkResourceInfo == nullptr) return;
    const int iChange = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iModifier);
    m_aiResourceStockpileCapModifier.edit()[static_cast<uint>(resource)] += iChange;
}

// Linux XP2 RVA 0x2b71270
void Resources::GetResourceStockpileCaps(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & caps) const {
    caps.clear();
    caps.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        caps[static_cast<int>(resource)] = GetResourceStockpileCap(resource);
    }
}

} // namespace GameCore::Player
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b6c440
Resources::~Resources() { Uninitialize(); }

// Linux XP2 RVA 0x2b6c640
void Resources::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b6da40
void Resources::ChangeFreeResources(GameCore::ResourceTypes resource, int amount) {
    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, amount);
}

// Linux XP2 RVA 0x2b6cf50
bool Resources::HasResource(GameCore::ResourceTypes resource, GameCore::ResourceOwnershipTypes ownership) const {
    return GetResourceAmount(resource, ownership, true) != 0;
}

// Linux XP2 RVA 0x2b6eeb0
void Resources::DoTurnResourceMaintenance() {
    m_aPowerResourceDemandPerTurn.edit().Reset();
    PayResourceMaintenanceCosts();
    SupplementCityPowerWithResources();
}

// Linux XP2 RVA 0x2b6c8b0
ResourceTypes Resources::GetVisibleResource(ResourceTypes resource) const {
    return IsResourceVisible(resource) ? resource : ResourceTypes(-1);
}

// Linux XP2 RVA 0x2b6cc40
bool Resources::IsResourceExtractableAt(const Map::Plot::Instance * plot) const {
    return GetResourceExtractableAt(plot) != ResourceTypes(-1);
}

// Linux XP2 RVA 0x2b6cf70
int Resources::GetResourceAmount(ResourceTypes resource, ResourceOwnershipTypes ownership, bool bSubtractReserved) const {
    const int index = static_cast<int>(resource);
    const auto kind = static_cast<uint>(ownership);
    if (index < 0) return 0;
    const int count = Definitions::GetResourceDefinitions().GetCount();
    if (kind >= 3 || index >= count) return 0;
    const int amount = m_aResourceOwnership.get()[index][static_cast<int>(ownership)];
    if (kind == 0 && bSubtractReserved && GetReservedResourceAmount(resource) > 0) {
        return static_cast<int>(static_cast<uint>(amount) - GetReservedResourceAmount(resource));
    }
    return amount;
}

// Linux XP2 RVA 0x2b6d030
int Resources::GetAvailableResourceAmount(ResourceTypes resource, bool bSubtractReserved) const {
    const int index = static_cast<int>(resource);
    if (index < 0) return 0;
    if (index >= static_cast<int>(Definitions::GetResourceDefinitions().GetCount())) return 0;
    int owned = GetResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, bSubtractReserved);
    owned += GetResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED, bSubtractReserved);
    return owned;
}

// Linux XP2 RVA 0x2b6d5a0
FixedPoint Resources::GetUnitResourceDemandPerTurn(ResourceTypes resource) const {
    if (resource == ResourceTypes(-1) || static_cast<uint>(resource) >= Definitions::GetResourceDefinitions().size()) return FixedPoint(0);
    return FixedPoint(GetPlayer().GetUnits().GetResourceDemandPerTurn(resource));
}

// Linux XP2 RVA 0x2b6d6c0
void Resources::ChangePowerResourceDemandPerTurn(ResourceTypes resource, int iDelta) {
    m_pPlayer->GetID();
    m_aPowerResourceDemandPerTurn.edit()[static_cast<int>(resource)] += FixedPoint(iDelta);
}

// Linux XP2 RVA 0x2b6da30
void Resources::EndImportResource(ResourceTypes resource, int amount) {
    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_IMPORTED, static_cast<int>(0u - amount));
}

// Linux XP2 RVA 0x2b70350
int Resources::GetLuxuries(const City::Instance * pkCity) const {
    int count = 0;
    for (const auto& row : m_aLuxuryAllocations.get()) if (row.m_cityID == pkCity->GetID()) ++count;
    return count;
}

// Linux XP2 RVA 0x2b70470
void Resources::ChangeExtraAmenitiesPerOwnedLuxuryResource(int iChange) {
    m_iExtraAmenitiesPerOwnedLuxuryResource += iChange;
    AllocateLuxuries();
}

// Linux XP2 RVA 0x2b704b0
void Resources::ChangeExtraAmenitiesPerOwnedBonusResource(int iChange) {
    m_iExtraAmenitiesPerOwnedBonusResource += iChange;
    AllocateLuxuries();
}

// Linux XP2 RVA 0x2b711e0
void Resources::ChangeExtraAccumulationModifier(ResourceTypes eResource, int iDelta) {
    if (eResource == ResourceTypes(-1)) return;
    auto& value = m_aiExtraAccumulationModifier.edit()[static_cast<int>(eResource)];
    value = static_cast<int>(static_cast<uint>(value) + iDelta);
}

// Linux XP2 RVA 0x2b6d7f0
void Resources::BeginExportResource(ResourceTypes resource, int amount) {
    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, static_cast<int>(0u - amount));
    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_EXPORTED, amount);
}

// Linux XP2 RVA 0x2b6d9a0
void Resources::EndExportResource(ResourceTypes resource, int amount) {
    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_EXPORTED, static_cast<int>(0u - amount));
    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, amount);
}

// Linux XP2 RVA 0x2b6d560
int Resources::GetResourceImportedExtracted(ResourceTypes resource) const {
    if (resource != ResourceTypes(-1)) {
        const auto index = Definitions::GetResourceDefinitions().FindIndex(static_cast<uint>(resource));
        return m_iImportResourceExtracted.get()[index];
    }
    return 0;
}

// Linux XP2 RVA 0x2b6dae0
void Resources::ChangeImportResourceExtracted(ResourceTypes resource, int amount) {
    if (resource == ResourceTypes(-1)) return;
    const auto index = Definitions::GetResourceDefinitions().FindIndex(static_cast<uint>(resource));
    auto& value = m_iImportResourceExtracted.edit()[index];
    value = static_cast<int>(static_cast<uint>(value) + amount);
}

// Linux XP2 RVA 0x2b6db80
int Resources::GetFreeResourcesExtracted(ResourceTypes resource) const {
    if (resource != ResourceTypes(-1)) {
        const auto index = Definitions::GetResourceDefinitions().FindIndex(static_cast<uint>(resource));
        return m_iFreeResourcesExtracted.get()[index];
    }
    return 0;
}

// Linux XP2 RVA 0x2b6db30
void Resources::ChangeFreeResourcesExtracted(ResourceTypes resource, int amount) {
    if (resource == ResourceTypes(-1)) return;
    const auto index = Definitions::GetResourceDefinitions().FindIndex(static_cast<uint>(resource));
    auto& value = m_iFreeResourcesExtracted.edit()[index];
    value = static_cast<int>(static_cast<uint>(value) + amount);
}

// Linux XP2 RVA 0x2b710b0
void Resources::ChangeReservedResourceAmount(ResourceTypes eResource, int iDelta) {
    const int index = static_cast<int>(eResource);
    if (index < 0) return;
    if (static_cast<uint>(index) >= m_aiReservedResources.get().size()) return;
    auto& value = m_aiReservedResources.edit()[index];
    value = std::max(0, static_cast<int>(static_cast<uint>(iDelta) + static_cast<uint>(value)));
}

// Linux XP2 RVA 0x2b71100
int Resources::IsBannedResource(ResourceTypes eResource) const {
    const int index = static_cast<int>(eResource);
    if (index < 0) return 0;
    const auto& resources = m_aiBannedResources.get();
    if (static_cast<uint>(index) < resources.size()) return resources[index] > 0;
    return 0;
}

// Linux XP2 RVA 0x2b71140
void Resources::ChangeBannedResource(ResourceTypes eResource, int iDelta) {
    const int index = static_cast<int>(eResource);
    if (index < 0) return;
    if (static_cast<uint>(index) >= m_aiBannedResources.get().size()) return;
    auto& value = m_aiBannedResources.edit()[index];
    value = static_cast<int>(static_cast<uint>(value) + iDelta);
}

// Linux XP2 RVA 0x2b71190
void Resources::ChangeNoCapResource(ResourceTypes eResource, int iDelta) {
    const int index = static_cast<int>(eResource);
    if (index < 0) return;
    if (static_cast<uint>(index) >= m_aiNoCapResources.get().size()) return;
    auto& value = m_aiNoCapResources.edit()[index];
    value = static_cast<int>(static_cast<uint>(value) + iDelta);
}

// Linux XP2 RVA 0x2b6cd30
ResourceTypes Resources::GetResourceExtractableAt(const Map::Plot::Instance * plot, ImprovementTypes assumedImprovement, DistrictTypes assumedDistrict) const {
    if (!plot || plot->GetResourceType() == ResourceTypes(-1) || plot->GetResourceCount() <= 0 ||
        plot->GetOwner() != GetPlayer().GetID()) return ResourceTypes(-1);
    const auto resource = plot->GetResourceType();
    if (!IsResourceVisible(resource)) return ResourceTypes(-1);
    if (assumedDistrict != DistrictTypes(-1)) return resource;
    if (assumedImprovement == ImprovementTypes(-1)) return ResourceTypes(-1);
    const auto* improvement = Definitions::GetImprovementDefinitions().At(static_cast<uint>(assumedImprovement));
    if (improvement) {
        for (const auto* entry : improvement->GetValidResources()) {
            const auto* valid = entry ? entry->GetResourceReference() : nullptr;
            if (valid && resource == ResourceTypes(valid->GetCollectionIndex())) return resource;
        }
    }
    return ResourceTypes(-1);
}

// Linux XP2 RVA 0x2b6cc50
ResourceTypes Resources::GetResourceExtractableAt(const Map::Plot::Instance * plot) const {
    if (!plot) return ResourceTypes(-1);
    auto assumedImprovement = ImprovementTypes(-1);
    if (plot->GetImprovementType() != ImprovementTypes(-1) && !plot->IsImprovementPillaged()) {
        assumedImprovement = plot->GetImprovementType();
    }
    auto assumedDistrict = DistrictTypes(-1);
    if (plot->GetCityAttributes().GetDistrictType() != DistrictTypes(-1) && plot->GetCityAttributes().IsDistrictComplete()) {
        const auto* district = City::CManager::GetDistrictAt(plot->GetLocation());
        if (district && !district->IsPillaged()) assumedDistrict = district->GetType();
    }
    return GetResourceExtractableAt(plot, assumedImprovement, assumedDistrict);
}

// Linux XP2 RVA 0x2b6ce30
ResourceTypes Resources::GetResourceExtractableAt(const Map::Plot::Instance * plot, ImprovementTypes assumedImprovement) const {
    if (plot) {
        auto assumedDistrict = DistrictTypes(-1);
        if (plot->GetCityAttributes().GetDistrictType() != DistrictTypes(-1) && plot->GetCityAttributes().IsDistrictComplete()) {
            const auto* district = City::CManager::GetDistrictAt(plot->GetLocation());
            if (district && !district->IsPillaged()) assumedDistrict = district->GetType();
        }
        return GetResourceExtractableAt(plot, assumedImprovement, assumedDistrict);
    }
    return ResourceTypes(-1);
}

// Linux XP2 RVA 0x2b703c0
int Resources::GetNumOwnedLuxuries() const {
    int count = 0;
    for (const auto* resource : Definitions::GetResourceDefinitions()) {
        if (resource->GetResourceClassTypeHash() == 0xa9f06a65u &&
            HasResource(static_cast<ResourceTypes>(resource->GetCollectionIndex()),
                        ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED))
            ++count;
    }
    return count;
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {

void Resources::OnImprovementDestroyed(GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes previousOwner, ImprovementTypes improvement, bool wasPillaged) {
    (void)previousOwner;
    if (plot == nullptr || plot->GetOwner() != GetPlayer().GetID() || wasPillaged) return;
    const ResourceTypes newResource = GetResourceExtractableAt(plot, ImprovementTypes(-1));
    const ResourceTypes oldResource = GetResourceExtractableAt(plot, improvement);
    HandleResourceChangeOnTile(plot, oldResource, newResource);
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b713f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityResource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"

namespace Serialization {

// Linux XP2 RVA 0x2b6bca0
OStream& operator<<(OStream& stream, const GameCore::Player::CityResource& value) {
    stream << value.m_cityID;
    stream << value.m_eResource;
    return stream;
}

// Linux XP2 RVA 0x2b6bcd0
IStream& operator>>(IStream& stream, GameCore::Player::CityResource& value) {
    stream >> value.m_cityID;
    stream >> value.m_eResource;
    return stream;
}

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2b6bd00
AutoVariableString CityResource::toString() const {
    AutoVariableString text;
    text += "m_cityID: ";
    text << m_cityID;
    text += "m_eResource: ";
    text << m_eResource;
    return text;
}

// Linux XP2 RVA 0x2b6cff0
int Resources::GetReservedResourceAmount(ResourceTypes eResource) const {
    const int index = static_cast<int>(eResource);
    if (index < 0) return 0;
    const auto& resources = m_aiReservedResources.get();
    return static_cast<uint>(index) < resources.size() ? resources[index] : 0;
}

// Linux XP2 RVA 0x2b6d090
void Resources::ChangeAccumulatedResourcesPerTurn(ResourceTypes eResource, int iDelta) {
    if (eResource == ResourceTypes(-1)) return;
    const int index = static_cast<int>(eResource);
    if (index >= static_cast<int>(Definitions::GetResourceDefinitions().GetCount())) return;
    m_aAccumulatedResourcePerTurn.edit()[index] += FixedPoint(iDelta);
}

// Linux XP2 RVA 0x2b6d4b0
void Resources::GetImportedResourcesPerTurn(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & amounts) const {
    amounts.clear();
    amounts.resize(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    for (const auto * const pkResourceInfo : GameCore::Definitions::GetResourceDefinitions()) {
        if (pkResourceInfo == nullptr) continue;
        const ResourceTypes resource = static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex());
        amounts[static_cast<int>(resource)] += GetResourceImportedExtracted(resource);
    }
}

// Linux XP2 RVA 0x2b6da50
void Resources::ChangeExportResourceExtracted(ResourceTypes resource, int amount) {
    if (resource == ResourceTypes(-1)) return;
    const auto index = Definitions::GetResourceDefinitions().FindIndex(static_cast<uint>(resource));
    auto& value = m_iExportResourceExtracted.edit()[index];
    value = static_cast<int>(static_cast<uint>(value) + amount);
}

// Linux XP2 RVA 0x2b6daa0
int Resources::GetResourceExportedExtracted(ResourceTypes resource) const {
    if (resource == ResourceTypes(-1)) return 0;
    const auto index = Definitions::GetResourceDefinitions().FindIndex(static_cast<uint>(resource));
    return m_iExportResourceExtracted.get()[index];
}

// Linux XP2 RVA 0x2b6ffc0
int Resources::IsNoCapResource(ResourceTypes eResource) const {
    const int index = static_cast<int>(eResource);
    if (index < 0) return 0;
    const auto& resources = m_aiNoCapResources.get();
    return static_cast<uint>(index) < resources.size() ? resources[index] > 0 : 0;
}

// Linux XP2 RVA 0x2b70200
bool Resources::IsObsolete(ResourceTypes resource) const {
    if (resource != ResourceTypes(-1)) {
        const auto * const pkResourceInfo = GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(resource));
        if (pkResourceInfo != nullptr) {
            const auto * const pkConsumption = GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetTypeHash());
            if (pkConsumption != nullptr) {
                const GameCore::Definition::Technology * const pkTechInfo = pkConsumption->GetTechnologyReference();
                if (pkTechInfo != nullptr) {
                    const TechTypes eTech = static_cast<TechTypes>(pkTechInfo->GetCollectionIndex());
                    (void)m_pPlayer->GetTechs().HasTech(eTech);
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b70450
int Resources::GetExtraAccumulationModifier(GameCore::ResourceTypes eResource) const {
    return eResource == ResourceTypes::NO_RESOURCE ? 0 : m_aiExtraAccumulationModifier.get()[static_cast<uint>(eResource)];
}

// Linux XP2 RVA 0x2b71320
int Resources::CalculateExcessLuxuries() const {
    int excess = 0;
    const auto& resources = Definitions::GetResourceDefinitions();
    for (auto it = resources.begin(); it != resources.end(); ++it) {
        const auto type = static_cast<ResourceTypes>((*it)->GetCollectionIndex());
        if (Definition::Utility::IsResourceLuxury(type) &&
            Map::Resource::Manager::CanAccessResourceForAmenities(GetPlayer(), type) &&
            GetAvailableResourceAmount(type, true) >= 2)
            excess += GetAvailableResourceAmount(type, true) - 1;
    }
    return excess < 0 ? 0 : excess;
}

} // namespace GameCore::Player
