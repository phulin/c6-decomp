#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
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
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include <numeric>
#include <algorithm>
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledgeOpponent.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Reconstruction/src/Serialization/GameContainers.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/ExplorationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/GreatWorkCollectionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/MilitaryDefense.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamRequirement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/PlayerKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/Shared/Utilities_FixedPointBufferVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"

#ifdef C6_LINUX
// XP2 calls the shared assignment operator from the FixedPoint copy constructor.
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
extern template FixedPointT<8>& FixedPointT<8>::operator=(const FixedPointT<8>&);
#endif

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/FlavorManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/TradeItem.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/StringTable.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotReservationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CitySettleSiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/Homeland.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/Move.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/MoveList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalAiControlCallbacks.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/CityTradeConnection.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitEfficiencyManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.parts/AllowedMove.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/DataEntry.auto.inl"
#include <cstring>

namespace Serialization {

// Linux XP2 RVA 0x1fd2c80
OStream& operator<<(OStream& stream, const GameCore::AI::CityPlotReservationInfo& value) {
    const int version = 1;
    stream << version;
    stream << value.Controller;
    stream << value.Value;
    stream << value.Tag;
    return stream;
}

// Linux XP2 RVA 0x1fd2cd0
IStream& operator>>(IStream& stream, GameCore::AI::CityPlotReservationInfo& value) {
    int version;
    stream >> version;
    stream >> value.Controller;
    stream >> value.Value;
    stream >> value.Tag;
    return stream;
}

// Linux XP2 RVA 0x1fd2f90
OStream& operator<<(OStream& stream, const GameCore::AI::CityBuild& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x1fd3340
IStream& operator>>(IStream& stream, GameCore::AI::CityBuild& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x1ffc7c0
OStream& operator<<(OStream& stream, const GameCore::AI::CityKnowledge& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x1ffc970
IStream& operator>>(IStream& stream, GameCore::AI::CityKnowledge& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x1ffd090
OStream& operator<<(OStream& stream, const GameCore::AI::PlayerKnowledge& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.m_playerId;
    stream << value.m_victoryProgress;
    return stream;
}

// Linux XP2 RVA 0x1ffd0e0
IStream& operator>>(IStream& stream, GameCore::AI::PlayerKnowledge& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_playerId;
    stream >> value.m_victoryProgress;
    return stream;
}

// Linux XP2 RVA 0x1ffd120
OStream& operator<<(OStream& stream, const GameCore::AI::WarKnowledge& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.m_opponent;
    stream << value.m_goalScore;
    stream << value.m_currentTally;
    stream << value.m_isActive;
    return stream;
}

// Linux XP2 RVA 0x1ffd180
IStream& operator>>(IStream& stream, GameCore::AI::WarKnowledge& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_opponent;
    stream >> value.m_goalScore;
    stream >> value.m_currentTally;
    stream >> value.m_isActive;
    return stream;
}

// Linux XP2 RVA 0x1ffd300
OStream& operator<<(OStream& stream, const GameCore::AI::CivKnowledge& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x1ffd410
IStream& operator>>(IStream& stream, GameCore::AI::CivKnowledge& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x2018250
OStream& operator<<(OStream& stream, const GameCore::AI::Control::Handle& value) {
    const int version = 1;
    stream << version;
    stream << value.m_player;
    stream << value.m_id;
    return stream;
}

// Linux XP2 RVA 0x20182a0
IStream& operator>>(IStream& stream, GameCore::AI::Control::Handle& value) {
    int version;
    stream >> version;
    stream >> value.m_player;
    stream >> value.m_id;
    return stream;
}

// Linux XP2 RVA 0x201c890
OStream& operator<<(OStream& stream, const GameCore::AI::Control::Factory& value) {
    const int version = 1;
    stream << version;
    stream << value.m_currentContractId;
    return stream;
}

// Linux XP2 RVA 0x201c8d0
IStream& operator>>(IStream& stream, GameCore::AI::Control::Factory& value) {
    int version;
    stream >> version;
    stream >> value.m_currentContractId;
    return stream;
}

// Linux XP2 RVA 0x201cde0
OStream& operator<<(OStream& stream, const GameCore::AI::Control::Instance& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x201ce50
IStream& operator>>(IStream& stream, GameCore::AI::Control::Instance& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x201cf60
OStream& operator<<(OStream& stream, const GameCore::AI::Control::Manager& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x201d0a0
IStream& operator>>(IStream& stream, GameCore::AI::Control::Manager& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x205b750
OStream& operator<<(OStream& stream, const GameCore::AI::TradeItem& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.GameTurn;
    stream << value.OtherPlayer;
    stream << value.ItemType;
    stream << value.ItemSubType;
    stream << value.ItemValue;
    return stream;
}

// Linux XP2 RVA 0x205b7c0
IStream& operator>>(IStream& stream, GameCore::AI::TradeItem& value) {
    unsigned int version;
    stream >> version;
    stream >> value.GameTurn;
    stream >> value.OtherPlayer;
    stream >> value.ItemType;
    stream >> value.ItemSubType;
    stream >> value.ItemValue;
    return stream;
}

// Linux XP2 RVA 0x2083db0
IStream& operator>>(IStream& stream, GameCore::AI::DiplomaticPreference& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::AI::DiplomaticPreference>(raw);
    return stream;
}

// Linux XP2 RVA 0x20a30f0
OStream& operator<<(OStream& stream, const GameCore::AI::Economic& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x20a3240
IStream& operator>>(IStream& stream, GameCore::AI::Economic& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x20ba5e0
OStream& operator<<(OStream& stream, const GameCore::AI::FlavorManager& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x20ba660
IStream& operator>>(IStream& stream, GameCore::AI::FlavorManager& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x20f4140
OStream& operator<<(OStream& stream, const GameCore::AI::MayhemTracker& value) {
    const int version = 1;
    stream << version;
    stream << value.m_currentMayhem;
    return stream;
}

// Linux XP2 RVA 0x20f4180
IStream& operator>>(IStream& stream, GameCore::AI::MayhemTracker& value) {
    int version;
    stream >> version;
    stream >> value.m_currentMayhem;
    return stream;
}

// Linux XP2 RVA 0x20f41b0
OStream& operator<<(OStream& stream, const GameCore::AI::GlobalAi& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x20f42b0
IStream& operator>>(IStream& stream, GameCore::AI::GlobalAi& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x211e160
OStream& operator<<(OStream& stream, const GameCore::AI::GrandStrategic& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x211e290
IStream& operator>>(IStream& stream, GameCore::AI::GrandStrategic& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x211e900
OStream& operator<<(OStream& stream, const GameCore::AI::CitySettleSiteEvaluation& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.Location;
    stream << value.Score;
    return stream;
}

// Linux XP2 RVA 0x211e950
IStream& operator>>(IStream& stream, GameCore::AI::CitySettleSiteEvaluation& value) {
    unsigned int version;
    stream >> version;
    stream >> value.Location;
    stream >> value.Score;
    return stream;
}

// Linux XP2 RVA 0x2134860
OStream& operator<<(OStream& stream, const GameCore::AI::Homeland& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x21348f0
IStream& operator>>(IStream& stream, GameCore::AI::Homeland& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x215bc20
OStream& operator<<(OStream& stream, const GameCore::AI::Operation::TeamRequirement& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.UnitTagHash;
    stream << value.UnitRequirementHash;
    stream << value.MinUnits;
    stream << value.MaxUnits;
    stream << value.MinPercentage;
    stream << value.MaxPercentage;
    stream << value.ReconsiderUntilReady;
    return stream;
}

// Linux XP2 RVA 0x2183d00
OStream& operator<<(OStream& stream, const GameCore::AI::Research& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2183e20
IStream& operator>>(IStream& stream, GameCore::AI::Research& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x2195460
OStream& operator<<(OStream& stream, const GameCore::AI::Tactical& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x21954f0
IStream& operator>>(IStream& stream, GameCore::AI::Tactical& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x21a78b0
OStream& operator<<(OStream& stream, const GameCore::AI::ExplorationInfo& value) {
    const int version = 1;
    stream << version;
    stream << value.NumCells;
    stream << value.CellsVisible;
    stream << value.CellsRevealed;
    return stream;
}

// Linux XP2 RVA 0x21a7900
IStream& operator>>(IStream& stream, GameCore::AI::ExplorationInfo& value) {
    int version = 1;
    stream >> version;
    stream >> value.NumCells;
    stream >> value.CellsVisible;
    stream >> value.CellsRevealed;
    return stream;
}

// Linux XP2 RVA 0x21b4580
OStream& operator<<(OStream& stream, const GameCore::AI::Trade::CityTradeConnection& value) {
    const int version = 1;
    stream << version;
    stream << value.TradeCity;
    stream << value.RailConnection;
    stream << value.RailValue;
    return stream;
}

// Linux XP2 RVA 0x21b45d0
IStream& operator>>(IStream& stream, GameCore::AI::Trade::CityTradeConnection& value) {
    int version;
    stream >> version;
    stream >> value.TradeCity;
    stream >> value.RailConnection;
    stream >> value.RailValue;
    return stream;
}

// Linux XP2 RVA 0x26b38b0
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::BehaviorTree& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26b3a40
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::BehaviorTree& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x26c3820
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::StringTable& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26c3880
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::StringTable& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x26c38d0
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::Blackboard& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26c39e0
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::Blackboard& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x26e4040
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::Manager& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26e40c0
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::Manager& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x26e9eb0
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::DecisionState& value) {
    const int version = 1;
    stream << version;
    stream << value.FirstChild;
    stream << value.Jump;
    stream << value.LastChild;
    stream << value.Parent;
    stream << value.StartAt;
    return stream;
}

// Linux XP2 RVA 0x26e9f20
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::DecisionState& value) {
    int version;
    stream >> version;
    stream >> value.FirstChild;
    stream >> value.Jump;
    stream >> value.LastChild;
    stream >> value.Parent;
    stream >> value.StartAt;
    return stream;
}

// Linux XP2 RVA 0x2d4fb10
OStream& operator<<(OStream& stream, const GameCore::AI::Control::ControlPriority& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fb40
IStream& operator>>(IStream& stream, GameCore::AI::Control::ControlPriority& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::AI::Control::ControlPriority>(raw);
    return stream;
}

// Linux XP2 RVA 0x1ffcfe0
OStream& operator<<(OStream& stream, const GameCore::AI::BarbarianKnowledge& value) {
    stream << 1u;
    stream << value.m_campLocation;
    stream << value.m_turnsSinceObservation;
    WriteIndexToHash(stream, static_cast<uint>(value.m_guard), GameCore::Definitions::GetUnitDefinitions());
    return stream;
}

// Linux XP2 RVA 0x1ffd040
IStream& operator>>(IStream& stream, GameCore::AI::BarbarianKnowledge& value) {
    uint version;
    stream >> version;
    stream >> value.m_campLocation;
    stream >> value.m_turnsSinceObservation;
    value.m_guard = static_cast<GameCore::UnitTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetUnitDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x215a380
OStream& operator<<(OStream& stream, const GameCore::AI::Move& value) {
    uint version = 2;
    stream << version;
    if (version == 1)
        EnumToStream(stream, value.m_move);
    else
        WriteIndexToHash(stream, static_cast<uint>(value.m_move), GameCore::Definitions::GetAllowedMoveDefinitions());
    stream << value.m_priority;
    return stream;
}

// Linux XP2 RVA 0x215a3f0
IStream& operator>>(IStream& stream, GameCore::AI::Move& value) {
    uint version;
    stream >> version;
    if (version == 1)
        EnumFromStream(stream, value.m_move);
    else
        value.m_move = static_cast<GameCore::AI::MoveType>(
            ReadHashToIndex(stream, GameCore::Definitions::GetAllowedMoveDefinitions()));
    stream >> value.m_priority;
    return stream;
}

// Linux XP2 RVA 0x215a450
OStream& operator<<(OStream& stream, const GameCore::AI::MoveList& value) {
    stream << 1u;
    stream << value.m_baseMoves;
    stream << value.m_moves;
    return stream;
}

// Linux XP2 RVA 0x215a4a0
IStream& operator>>(IStream& stream, GameCore::AI::MoveList& value) {
    uint version;
    stream >> version;
    stream >> value.m_baseMoves;
    stream >> value.m_moves;
    return stream;
}

// Linux XP2 RVA 0x26e9e90
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::ACTION_STATE& state) {
    EnumToStream(stream, state);
    return stream;
}

// Linux XP2 RVA 0x26e9ea0
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::ACTION_STATE& state) {
    EnumFromStream(stream, state);
    return stream;
}

// Linux XP2 RVA 0x26e9f80
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::NodeDefinition& value) {
    const int version = 3;
    stream << version;
    EnumToStream(stream, value.NodeShape);
    WriteIndexToHash(stream, static_cast<uint>(value.NodeType), GameCore::Definitions::GetNodeDefinitionDefinitions());
    value.Data.WriteNodeData(stream, value.NodeType);
    stream << value.NumSharedData;
    return stream;
}

// Linux XP2 RVA 0x26eaf70
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::NodeDefinition& value) {
    int version;
    stream >> version;
    std::memset(&value.Data, 0, sizeof(value.Data));
    EnumFromStream(stream, value.NodeShape);
    if (version < 2) EnumFromStream(stream, value.NodeType);
    value.NodeType = static_cast<GameCore::AI::BehaviorTree::NODE_TYPE>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetNodeDefinitionDefinitions(),
                                 version, 2, static_cast<int>(value.NodeType)));
    value.Data.ReadNodeData(stream, value.NodeType);
    ReadVersioned(stream, value.NumSharedData, version, 3, 0);
    return stream;
}

// Linux XP2 RVA 0x1ffcc40
OStream& operator<<(OStream& stream, const GameCore::AI::UnitInfo& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.UnitId;
    stream << value.KnownDamage;
    EnumToStream(stream, value.MilitaryFormation);
    stream << value.Location;
    stream << value.AreaId;
    stream << value.RegionId;
    stream << value.TurnsSinceObservation;
    return stream;
}

// Linux XP2 RVA 0x1ffccc0
IStream& operator>>(IStream& stream, GameCore::AI::UnitInfo& value) {
    unsigned int first;
    stream >> first;
    unsigned int version = first;
    if (version >= 1 && version <= 2) {
        stream >> value.UnitId;
    } else {
        value.UnitId = version;
        version = 0;
    }
    ReadVersioned(stream, value.KnownDamage, version, 1, 0);
    ReadVersioned(stream, value.MilitaryFormation, version, 2, GameCore::MilitaryFormationTypes(0));
    stream >> value.Location;
    stream >> value.AreaId;
    stream >> value.RegionId;
    stream >> value.TurnsSinceObservation;
    return stream;
}

// Linux XP2 RVA 0x1ffcd90
OStream& operator<<(OStream& stream, const GameCore::AI::DistrictDefenses& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.DistrictId;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.District),
                     GameCore::Definitions::GetDistrictDefinitions());
    stream << value.Location;
    stream << value.GarrisonDefense;
    stream << value.OuterDefense;
    stream << value.AttackStrength;
    return stream;
}

// Linux XP2 RVA 0x1ffce10
IStream& operator>>(IStream& stream, GameCore::AI::DistrictDefenses& value) {
    unsigned int version;
    stream >> version;
    stream >> value.DistrictId;
    value.District = static_cast<GameCore::DistrictTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetDistrictDefinitions()));
    ReadVersioned(stream, value.Location, version, 2, GameCore::PlotCoord{});
    stream >> value.GarrisonDefense;
    stream >> value.OuterDefense;
    stream >> value.AttackStrength;
    return stream;
}

// Linux XP2 RVA 0x1ffcf20
IStream& operator>>(IStream& stream, GameCore::AI::ArmyKnowledge& value) {
    unsigned int version;
    stream >> version;
    bool hasUnits;
    ReadVersioned(stream, hasUnits, version, 4, false);
    if (version <= 2) {
        stream >> value.m_armySize;
        value.m_armySize.resize(GameCore::Definitions::GetUnitDefinitions().GetCount());
    } else if (hasUnits) {
        value.m_armySize.resize(GameCore::Definitions::GetUnitDefinitions().GetCount());
        ReadIndexHashArray(stream, &value.m_armySize.front(), GameCore::Definitions::GetUnitDefinitions());
    }
    return stream;
}

// Linux XP2 RVA 0x1ffd1e0
OStream& operator<<(OStream& stream, const GameCore::AI::TradeKnowledge& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.m_owner;
    stream << value.m_bestTradeCity.m_kFromCity;
    stream << value.m_bestTradeCity.m_kToCity;
    stream << value.m_bestTradeCity.m_kTradeYieldValuesForOriginCity;
    stream << value.m_bestTradeCity.m_kTradeYieldValuesForDestinationCity;
    stream << value.m_bestTradeCity.m_eBestYieldForDestinationCity;
    stream << value.m_bestTradeCity.m_eBestYieldForOriginCity;
    stream << value.m_bestTradeCity.m_xTotalValue;
    return stream;
}

// Linux XP2 RVA 0x1ffd270
IStream& operator>>(IStream& stream, GameCore::AI::TradeKnowledge& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_owner;
    stream >> value.m_bestTradeCity.m_kFromCity;
    stream >> value.m_bestTradeCity.m_kToCity;
    stream >> value.m_bestTradeCity.m_kTradeYieldValuesForOriginCity;
    stream >> value.m_bestTradeCity.m_kTradeYieldValuesForDestinationCity;
    stream >> value.m_bestTradeCity.m_eBestYieldForDestinationCity;
    stream >> value.m_bestTradeCity.m_eBestYieldForOriginCity;
    stream >> value.m_bestTradeCity.m_xTotalValue;
    return stream;
}

} // namespace Serialization

// Linux XP2 RVA 0x1ffd8e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BarbarianKnowledge & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

template bool& ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>::operator[](size_t);

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffeab0
void CityKnowledge::LogCityKnowledge(int gameTurn, PlayerTypes owner, Interfaces::ILogFile1* log) const {
    if (!log) return;
    const int totalYield = std::accumulate(m_expectedYield.begin(), m_expectedYield.end(), 0);
    const int totalResources = std::accumulate(m_ownedResources.begin(), m_ownedResources.end(), 0);
    log->Message("%d, %d, CITY, %d:%d, %d, %d, %d, %3.2f, %d, %d, %d, %d, %d, %s original capital, %s capital",
                 gameTurn, owner, m_location.x, m_location.y, m_turnsSinceObservation, m_population,
                 m_currentLoyalty.AsInt(), m_loyaltyChangePerTurn.AsFloat(), GetNumDefensiveDistricts(),
                 GetNumDefenses(), GetDefense(false), totalYield, totalResources,
                 m_isOriginalCapital ? "Is" : "Not", m_isCapital ? "Is" : "Not");
}

// Linux XP2 RVA 0x1ffe8c0
int CityKnowledge::GetNumWonders() const {
    int numWonders = 0;
    for (unsigned i = 0; i < Definitions::GetBuildingDefinitions().GetCount(); ++i) {
        if ((m_hasBuildings[i] || m_buildingsInProgress[i]) &&
            Definitions::GetBuildingDefinitions().At(i)->IsIsWonder()) {
            ++numWonders;
        }
    }
    return numWonders;
}

// Linux XP2 RVA 0x1ffe7c0
int CityKnowledge::GetNumDefenses() const {
    int numDefenses = 0;
    for (const auto & defense : m_cityDefenses) {
        numDefenses += defense.GarrisonDefense > 0;
        numDefenses += defense.OuterDefense > 0;
    }
    return numDefenses;
}

// Linux XP2 RVA 0x1ffe710
void CityKnowledge::Update(GameCore::BuildingTypes wonder, const GameCore::PlotCoord & location) {
    const auto * plot = Context::Globals::GetMap()->GetPlot(location);
    if (!plot) return;
    const auto * city = GameCore::City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity());
    if (!city) return;
    if (m_turnsSinceObservation != 0) Update(*city);
    if (plot->GetCityAttributes().IsWonderComplete()) {
        m_buildingsInProgress[int(wonder)] = false;
        m_hasBuildings[int(wonder)] = true;
    } else {
        m_buildingsInProgress[int(wonder)] = true;
    }
}

// Linux XP2 RVA 0x1ffe960
int CityKnowledge::GetDefense(bool fullValue) const {
    int bestDefense = 0;
    for (const auto & defense : m_cityDefenses) {
        if (bestDefense <= defense.GarrisonDefense.AsInt() - 10)
            bestDefense = defense.GarrisonDefense.AsInt() - 10;
        if (bestDefense <= defense.OuterDefense.AsInt())
            bestDefense = defense.OuterDefense.AsInt();
    }
    if (!fullValue) return bestDefense;

    GameCore::FixedPoint total(0);
    for (const auto & defense : m_cityDefenses) {
        if (defense.OuterDefense > 0)
            total += bestDefense + 10;
        else
            total += defense.GarrisonDefense;
    }
    return total.AsInt();
}

// Linux XP2 RVA 0x1ffe280
void CityKnowledge::Update(const GameCore::City::Instance & city) {
    m_turnsSinceObservation = 0;
    const auto * plot = city.GetPlot();
    m_population = city.GetPopulation();
    m_location = city.GetLocation();
    m_isOriginalCapital = city.IsOriginalCapital();
    m_isCapital = city.IsCapital();
    m_isOccupied = city.IsOccupied(true);
    m_region = plot->GetRegion() ? plot->GetRegion()->GetID() : GameCore::IDType(-1);
    m_cityReligion = city.GetReligion().GetMajorityReligion();
    m_currentLoyalty = city.GetCulturalIdentity().GetLoyalty();
    m_loyaltyChangePerTurn = city.GetCulturalIdentity().GetLastLoyaltyChnage();
    m_nextCivIdentity = city.GetCulturalIdentity().GetPotentialTransferPlayer();

    const auto yieldCount = Definitions::GetYieldDefinitions().GetCount();
    for (unsigned i = 0; i < yieldCount; ++i)
        m_expectedYield[i] = city.GetYield(GameCore::YieldTypes(i)).AsInt();
}

// Linux XP2 RVA 0x1ffe090
CityKnowledge::CityKnowledge(const GameCore::Player::CityID & id)
    : m_id(id), m_turnsSinceObservation(-1), m_population(0), m_currentLoyalty(0),
      m_loyaltyChangePerTurn(0), m_nextCivIdentity(GameCore::PlayerTypes(-1)) {
    const auto buildingCount = Definitions::GetBuildingDefinitions().GetCount();
    const auto districtCount = Definitions::GetDistrictDefinitions().GetCount();
    const auto yieldCount = Definitions::GetYieldDefinitions().GetCount();
    m_hasBuildings.assign(buildingCount, false);
    m_buildingsInProgress.assign(buildingCount, false);
    m_cityDistricts.assign(districtCount, 0);
    m_expectedYield.assign(yieldCount, 0);
    m_greatWorksInCity.clear();
    m_ownedResources.Reset(0);
}

// Linux XP2 RVA 0x1ffe3f0
void CityKnowledge::Update(const GameCore::District::Instance & district) {
    const auto * city = district.GetCity();
    if (!city) return;
    if (m_turnsSinceObservation != 0) Update(*city);
    m_cityDistricts[int(district.GetType())] = 1;

    ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> > districtBuildings;
    city->GetBuildings().GetBuildingsAtLocation(district.GetPlot()->GetIndex(), districtBuildings);
    for (const GameCore::BuildingTypes bldg : districtBuildings) m_hasBuildings[int(bldg)] = true;

    m_greatWorksInCity.clear();
    const auto & cityBuildings = city->GetBuildings();
    if (cityBuildings.GetNumGreatWorks(GameCore::GreatWorkObjectTypes(-1)) > 0) {
        for (const GameCore::City::GreatWorkBuilding & gwBuilding : cityBuildings.GetGreatWorkBuildings()) {
            for (const GameCore::City::GreatWorkSlot & gwSlot : gwBuilding.m_kSlots) {
                if (int(gwSlot.m_eGreatWorkIndex) != -1)
                    m_greatWorksInCity.push_back(gwSlot.m_eGreatWorkIndex);
            }
        }
    }
    city->GetResources().GetLocalResourceTypes(m_ownedResources.edit(), true);

    if (district.GetMaxDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) <= 0) return;
    auto * defenseInfo = std::find_if(m_cityDefenses.begin(), m_cityDefenses.end(),
        [&district](const DistrictDefenses & defense) {
            return defense.DistrictId == district.GetComponentID();
        });
    if (defenseInfo == m_cityDefenses.end()) {
        m_cityDefenses.push_back();
        defenseInfo = &m_cityDefenses.back();
        defenseInfo->DistrictId = district.GetComponentID();
        defenseInfo->District = district.GetType();
    }
    defenseInfo->Location = district.GetLocation();
    defenseInfo->GarrisonDefense = district.GetDefenseStrength(false);
    defenseInfo->OuterDefense = district.HasWalls() ? defenseInfo->GarrisonDefense : GameCore::FixedPoint(0);
    defenseInfo->AttackStrength = district.GetAttackStrength(false);
}

// Linux XP2 RVA 0x1ffdeb0
CityKnowledge::CityKnowledge()
    : m_turnsSinceObservation(0), m_population(0), m_currentLoyalty(0),
      m_loyaltyChangePerTurn(0), m_nextCivIdentity(static_cast<PlayerTypes>(-1)) {
    const auto buildingCount = Definitions::GetBuildingDefinitions().GetCount();
    const auto districtCount = Definitions::GetDistrictDefinitions().GetCount();
    const auto yieldCount = Definitions::GetYieldDefinitions().GetCount();
    m_hasBuildings.assign(buildingCount, false);
    m_buildingsInProgress.assign(buildingCount, false);
    m_cityDistricts.assign(districtCount, 0);
    m_expectedYield.assign(yieldCount, 0);
    m_greatWorksInCity.clear();
    m_ownedResources.Reset(0);
}

} // namespace GameCore::AI

namespace GameCore::Definition {
// Find comes before At, which uses the same vector access.
template const Unit* DefinitionCollectionWithTypeIndex<Unit>::Find(uint32_t) const;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffec80
void ArmyKnowledge::IncrementTurn() {
    for (auto& units : m_armySize) {
        auto* info = units.begin();
        while (info != units.end()) {
            if (!info) {
                ++info;
            } else if (info->TurnsSinceObservation++ > 20) {
                info = units.erase(info);
            } else {
                ++info;
            }
        }
    }
}

// Linux XP2 RVA 0x1ffed10
void ArmyKnowledge::AddUnit(GameCore::UnitTypes unit, const GameCore::PlotCoord& location,
                            uint damage, GameCore::MilitaryFormationTypes formation,
                            uint unitId) {
    const int unitType = static_cast<int>(unit);
    if (unitType >= static_cast<int>(m_armySize.size())) return;

    const auto* map = Context::Globals::GetMap();
    const auto* plot = map->GetPlot(location);
    const GameCore::IDType plotArea = plot->GetArea()->GetID();
    GameCore::IDType plotRegion;
    if (plot->GetRegion()) plotRegion = plot->GetRegion()->GetID();
    else plotRegion = static_cast<GameCore::IDType>(-1);

    bool foundUnit = false;
    for (auto& it : m_armySize[unitType]) {
        if (it.UnitId != unitId) continue;
        foundUnit = true;
        it.TurnsSinceObservation = 0;
        it.Location = location;
        it.AreaId = plotArea;
        it.RegionId = plotRegion;
        it.KnownDamage = static_cast<int>(damage);
        it.MilitaryFormation = formation;
        break;
    }
    if (foundUnit) return;

    m_armySize[unitType].push_back();
    m_armySize[unitType].back().UnitId = unitId;
    m_armySize[unitType].back().Location = location;
    m_armySize[unitType].back().AreaId = plotArea;
    m_armySize[unitType].back().RegionId = plotRegion;
    m_armySize[unitType].back().KnownDamage = static_cast<int>(damage);
    m_armySize[unitType].back().MilitaryFormation = formation;
    m_armySize[unitType].back().TurnsSinceObservation = 0;
}

// Linux XP2 RVA 0x1ffef20
GameCore::IDType ArmyKnowledge::GetUnit(uint unitType, uint index) const {
    if (unitType < m_armySize.size()) {
        if (index < m_armySize[unitType].size()) return m_armySize[unitType][index].UnitId;
        return static_cast<GameCore::IDType>(-1);
    }
    return static_cast<GameCore::IDType>(-1);
}

// Linux XP2 RVA 0x1fff100
int ArmyKnowledge::UnitsIn(uint index, GameCore::IDType area, GameCore::IDType region,
                           GameCore::AI::ArmyKnowledge::UnitInfoList& info) const {
    if (index >= m_armySize.size()) return 0;
    const auto* map = Context::Globals::GetMap();
    (void)map;
    info.clear();
    for (const auto& unit : m_armySize[index]) {
        if (unit.AreaId == area || unit.RegionId == region) info.push_back(unit);
    }
    return static_cast<int>(info.size());
}

// Linux XP2 RVA 0x1fff270
void ArmyKnowledge::LogArmyKnowledge(int gameTurn, PlayerTypes owner, Interfaces::ILogFile1* log) const {
    if (!log || m_armySize.size() == 0) return;
    ::String::BasicA units("");
    ::String::BasicA text;
    for (size_t i = 0; i < Definitions::GetUnitDefinitions().GetCount(); ++i) {
        if (m_armySize.at(i).size() == 0) continue;
        // Linux XP2 RVA 0x2002370
        const auto newest = std::max_element(m_armySize.at(i).begin(), m_armySize.at(i).end(), [](const UnitInfo& a, const UnitInfo& b) {
            return a.TurnsSinceObservation < b.TurnsSinceObservation;
        });
        const int turnsSince = newest != m_armySize.at(i).end() ? static_cast<int>(newest->TurnsSinceObservation) : -1;
        text.Format("%s %d %d,", Definitions::GetUnitDefinitions().At(static_cast<uint>(i))->GetUnitType(),
                    m_armySize.at(i).size(), turnsSince);
        units += text;
    }
    log->Message("%d, %d, ARMY,, %s", gameTurn, owner, units.c_str());
}

// Linux XP2 RVA 0x1ffeee0
int ArmyKnowledge::operator[](uint index) const {
    return index < m_armySize.size() ? int(m_armySize[index].size()) : 0;
}

// Linux XP2 RVA 0x1ffd7c0
AutoVariableString ArmyKnowledge::toString() const {
    AutoVariableString text;
    int unitType = 0;
    for (auto units = m_armySize.begin(), end = m_armySize.end(); units != end; ++units) {
        text.append_sprintf("Unit %d (%d), ", unitType, units->size());
        for (auto unit = units->begin(), last = units->end(); unit != last; ++unit) {
            text.append_sprintf("ID %d, Last seen %d turns at %d %d, damage %d, Formation %d, region %d area %d, ",
                unit->UnitId, unit->TurnsSinceObservation, unit->Location.x, unit->Location.y,
                unit->KnownDamage, unit->MilitaryFormation, unit->RegionId, unit->AreaId);
        }
        ++unitType;
    }
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x1ffd770
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::ArmyKnowledge & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x1fff9f0
void WarKnowledge::LogWarKnowledge(int gameTurn, PlayerTypes owner, Interfaces::ILogFile1* log) const {
    if (m_opponent != PlayerTypes(-1) && log)
        log->Message("%d, %d, WAR %d, , %s active, %3.2f, %3.2f", gameTurn, owner, m_opponent,
                     m_isActive ? "Is" : "Not", m_currentTally.AsFloat(), m_goalScore.AsFloat());
}

// Linux XP2 RVA 0x1fff8b0
void WarKnowledge::CityAttacked(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool mine) {
    const auto value = ValueManager::CityValue(knowledge, nullptr);
    m_currentTally += value * FixedPointT<8>(mine ? -1 : 1) * FixedPointT<8>(0.02f);
}

// Linux XP2 RVA 0x1fff950
void WarKnowledge::LoseCity(GameCore::Player::CityID city, const GameCore::AI::CityKnowledge & knowledge, bool isMyCity) {
    const auto value = ValueManager::CityValue(knowledge, nullptr);
    m_currentTally += value * FixedPointT<8>(0.3f) * FixedPointT<8>(isMyCity ? -1 : 1);
}

// Linux XP2 RVA 0x1fff6b0
void WarKnowledge::EnemyKilledMyUnit(const GameCore::Unit::Instance * unit) {
    const int baseValue = unit->GetDefinition()->GetCost();
    const int score = (baseValue >> 2) + ((baseValue >> 4) * (unit->GetExperience().GetLevel() - 1));
    m_currentTally -= GameCore::FixedPoint{score};
}

// Linux XP2 RVA 0x1fff720
void WarKnowledge::KilledEnemyUnit(const GameCore::Unit::Instance * unit) {
    const int baseValue = unit->GetDefinition()->GetCost();
    const int score = (baseValue >> 2) + ((baseValue >> 4) * (unit->GetExperience().GetLevel() - 1));
    m_currentTally += GameCore::FixedPoint{score};
}

// Linux XP2 RVA 0x1fffbe0
void CityTradeInfo::Clear() {
    m_kFromCity.Reset();
    m_kToCity.Reset();

    m_kTradeYieldValuesForOriginCity.clear();
    m_kTradeYieldValuesForOriginCity.resize(Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));
    m_kTradeYieldValuesForDestinationCity.clear();
    m_kTradeYieldValuesForDestinationCity.resize(Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));

    m_eBestYieldForOriginCity = static_cast<YieldTypes>(-1);
    m_eBestYieldForDestinationCity = static_cast<YieldTypes>(-1);
    m_xTotalValue = 0;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include <algorithm>
#include <cmath>

template const GameCore::AI::CityKnowledge *
::Types::Vector<GameCore::AI::CityKnowledge, ::Types::LinearAlloc::Default<1, 0>>::begin() const;

namespace GameCore::AI {

// Linux XP2 RVA 0x2000370
CivKnowledge::CivKnowledge()
    : m_owner(static_cast<PlayerTypes>(-1)) {}

// Linux XP2 RVA 0x20004f0
CivKnowledge::~CivKnowledge() {
    Uninitialize();
}

// Linux XP2 RVA 0x2000600
void CivKnowledge::Uninitialize() {
    m_owner = static_cast<PlayerTypes>(-1);
    m_knownCities.deallocate();
    m_yieldAverage.deallocate();
    m_yieldError.deallocate();
    m_barbarians.deallocate();
    m_playerKnowledge.clear();
    m_warKnowledge.clear();

    const auto & pConfiguration = GameCore::Context::Globals::GetConfiguration();
    if (!pConfiguration) return;
    for (GameCore::PlayerTypes ePlayer : pConfiguration->GetParticipantsIDs())
        m_playerArmies[int(ePlayer)].Uninitialize();
}

// Linux XP2 RVA 0x20006c0
void CivKnowledge::Initialize(GameCore::Player::Instance * player) {
    m_owner = static_cast<PlayerTypes>(player->GetID());
    if (!player->IsAlive()) return;

    m_knownCities.reserve(20);
    m_playerKnowledge.resize(64);
    m_warKnowledge.resize(64);
    m_playerKnowledge[int(m_owner)].Initialize(m_owner);
    m_tradeKnowledge.Initialize(m_owner);

    m_totalHostileArmiesOfType.Reset(0);
    m_yieldAverage.assign(GameCore::Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));
    m_yieldError.assign(GameCore::Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));
    InitLogging();

    const auto & pConfiguration = GameCore::Context::Globals::GetConfiguration();
    if (!pConfiguration) return;
    for (GameCore::PlayerTypes ePlayer : pConfiguration->GetParticipantsIDs())
        m_playerArmies[int(ePlayer)].Initialize();
}

// Linux XP2 RVA 0x2000840
void CivKnowledge::InitLogging() {
    GameCore::Context::Globals::GetLogging()->SetLogFileName(
        AI_CIV_KNOWLEDGE, L"AI_Knowledge.csv", 0,
        "Game Turn, Player, KnowledgeType, Location, Other");
    auto * logging = GameCore::Context::Globals::GetLogging();
    logging->SetTypeEnabled(AI_CIV_KNOWLEDGE,
                            GameCore::Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

// Linux XP2 RVA 0x2004570
CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, uint num)
    : UnitType(unit), Num(num) {}

// Linux XP2 RVA 0x1ffd320
void CivKnowledge::Write(Serialization::OStream & stream) const {
    uint version = 7;
    stream << version;
    stream << m_owner;
    stream << m_knownCities;
    stream << m_barbarians;
    stream << m_playerKnowledge;
    stream << m_totalHostileArmiesOfType;
    stream << m_warKnowledge;
    Serialization::WriteArray(stream, m_playerArmies, 64);
    stream << m_tradeKnowledge;
    Serialization::WriteIndexHashArray(stream, m_yieldAverage.data(),
                                       GameCore::Definitions::GetYieldDefinitions());
    Serialization::WriteIndexHashArray(stream, m_yieldError.data(),
                                       GameCore::Definitions::GetYieldDefinitions());
}

// Linux XP2 RVA 0x1ffd430
void CivKnowledge::Read(Serialization::IStream & stream) {
    uint version;
    stream >> version;
    int owner;
    stream >> owner;
    m_owner = static_cast<GameCore::PlayerTypes>(owner);
    stream >> m_knownCities;
    stream >> m_barbarians;

    Serialization::ReadVersioned(stream, m_playerKnowledge, version, 3, m_playerKnowledge);
    m_totalHostileArmiesOfType.Reset(0);
    Serialization::ReadVersioned(stream, m_totalHostileArmiesOfType, version,
                                 7, m_totalHostileArmiesOfType);
    Serialization::ReadVersioned(stream, m_warKnowledge, version, 4, m_warKnowledge);
    Serialization::ReadArray(stream, m_playerArmies, 64);

    if (version >= 6)
        stream >> m_tradeKnowledge;
    else
        m_tradeKnowledge.Initialize(m_owner);

    m_playerKnowledge.resize(64, PlayerKnowledge());
    m_warKnowledge.resize(64, WarKnowledge());

    m_yieldAverage.assign(GameCore::Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));
    m_yieldError.assign(GameCore::Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));

    if (version <= 4) {
        ::Types::Vector<float, ::Types::LinearAlloc::Default<1, 0> > temp;
        temp.assign(GameCore::Definitions::GetYieldDefinitions().GetCount(), 0.0f);
        Serialization::ReadIndexHashArrayVersioned(stream, temp.data(),
                                                   GameCore::Definitions::GetYieldDefinitions(),
                                                   version, 2, 0.0f);
        Serialization::ReadIndexHashArrayVersioned(stream, temp.data(),
                                                   GameCore::Definitions::GetYieldDefinitions(),
                                                   version, 2, 0.0f);
    }
    Serialization::ReadIndexHashArrayVersioned(stream, m_yieldAverage.data(),
                                               GameCore::Definitions::GetYieldDefinitions(),
                                               version, 5, FixedPointT<8>(0));
    Serialization::ReadIndexHashArrayVersioned(stream, m_yieldError.data(),
                                               GameCore::Definitions::GetYieldDefinitions(),
                                               version, 5, FixedPointT<8>(0));
}

// Linux XP2 RVA 0x20008a0
const GameCore::AI::CityKnowledge * CivKnowledge::GetKnownCity(GameCore::Player::CityID id) const {
    const auto it = std::find_if(m_knownCities.begin(), m_knownCities.end(),
                                 [id](const CityKnowledge & city) { return city.GetId() == id; });
    return it == m_knownCities.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2000920
void CivKnowledge::IncrementTurn() {
    for (auto city = m_knownCities.begin(); city != m_knownCities.end(); ++city)
        city->IncrementTurn();
    for (auto army = m_playerArmies; army != m_playerArmies + 64; ++army)
        army->IncrementTurn();
    for (auto & player : m_playerKnowledge) player.Update();

    const auto & gameDiplomacy = GameCore::Game::DiplomaticRelations::Get();
    for (auto & war : m_warKnowledge) {
        if (war.Opponent() != static_cast<GameCore::PlayerTypes>(-1) &&
            !gameDiplomacy.IsAtWar(m_owner, war.Opponent()))
            war.DecayScore();
    }

    const auto & map = GameCore::Context::Globals::GetGame()->GetMap();
    const auto & visibility = GameCore::Context::Globals::GetPlayerVisibility(m_owner);
    for (auto camp = m_barbarians.begin(); camp != m_barbarians.end(); ++camp) {
        if (visibility.IsVisible(camp->m_campLocation) || visibility.IsRevealed(camp->m_campLocation)) {
            const auto * campPlot = map.GetPlot(camp->m_campLocation);
            if (!campPlot || campPlot->GetImprovementType() != map.GetImprovementBuilder().GetBarbarianCampImprovement()) {
                m_barbarians.erase(camp--);
            }
        }
    }

    for (auto city = m_knownCities.begin(); city != m_knownCities.end(); ++city) {
        if (visibility.IsVisible(city->GetLocation()) || visibility.IsRevealed(city->GetLocation())) {
            const auto & cityAttr = map.GetPlot(city->GetLocation())->GetCityAttributes();
            if (!city->OwnedBy(cityAttr.GetPlayer())) m_knownCities.erase(city--);
        }
    }

    m_yieldError.clear();
    m_yieldAverage.clear();
    const uint numYields = GameCore::Definitions::GetYieldDefinitions().GetCount();
    m_yieldAverage.assign(numYields, FixedPointT<8>(0));
    m_yieldError.assign(numYields, FixedPointT<8>(0));
    const uint numCities = m_knownCities.size();
    if (numCities > 1) {
        for (auto city = m_knownCities.begin(); city != m_knownCities.end(); ++city) {
            for (uint i = 0; i < numYields; ++i) {
                m_yieldAverage[i] += FixedPointT<8>(city->m_expectedYield[i]) / FixedPointT<8>(int(numCities));
            }
        }
        for (auto city = m_knownCities.begin(); city != m_knownCities.end(); ++city) {
            for (uint i = 0; i < numYields; ++i) {
                FixedPointT<8> delta = FixedPointT<8>(city->m_expectedYield[i]) - m_yieldAverage[i];
                m_yieldError[i] += delta * delta / FixedPointT<8>(int(numCities - 1));
            }
        }
        for (uint i = 0; i < numYields; ++i) {
            m_yieldError[i] = std::sqrt(m_yieldError[i].AsFloat());
        }
    }

    m_tradeKnowledge.IncrementTurn();
    GenerateCalculatedValues();
}

// Linux XP2 RVA 0x2000e90
void CivKnowledge::GenerateCalculatedValues() {
    const auto & thisPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(m_owner);
    const auto & thisPlayersDiplomacy = thisPlayer.GetDiplomacy();
    for (int eUnitType = 0; eUnitType < int(GameCore::Definitions::GetUnitDefinitions().GetCount()); ++eUnitType) {
        int numUnits = 0;
        for (const GameCore::PlayerTypes otherPlayerID : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
            if (otherPlayerID == m_owner) continue;
            if (thisPlayersDiplomacy.IsAtWarWith(otherPlayerID))
                numUnits += GetArmyKnowledge(otherPlayerID)[unsigned(eUnitType)];
        }
        m_totalHostileArmiesOfType[eUnitType] = numUnits;
    }
}

// Linux XP2 RVA 0x2000fb0
void CivKnowledge::DestroyCity(const GameCore::Player::ComponentID & id) {
    const auto it = std::find_if(m_knownCities.begin(), m_knownCities.end(), [&id](const CityKnowledge & city) {
        return city.m_id == id;
    });
    if (it != m_knownCities.end()) m_knownCities.erase(it);
}

// Linux XP2 RVA 0x2001030
void CivKnowledge::UpdateCity(const GameCore::Player::ComponentID & id) {
    const auto * district = GameCore::City::CManager::GetDistrict(id);
    if (!district) return;

    const GameCore::Player::CityID & cityId = district->GetCity()->GetComponentID();
    const auto it = std::find_if(m_knownCities.begin(), m_knownCities.end(),
                                 [&cityId](const CityKnowledge & city) { return city.m_id == cityId; });
    auto city = it;
    if (city == m_knownCities.end()) {
        city = m_knownCities.get_iterator(m_knownCities.push_back(CityKnowledge(cityId)));
    }
    city->Update(*district);
}

// Linux XP2 RVA 0x2001130
void CivKnowledge::UpdateWonder(GameCore::BuildingTypes wonder, const GameCore::PlotCoord & location) {
    const auto * plot = GameCore::Context::Globals::GetMap()->GetPlot(location);
    const GameCore::Player::CityID & cityId = plot->GetCityAttributes().GetOwningCity();
    const auto it = std::find_if(m_knownCities.begin(), m_knownCities.end(),
                                 [&cityId](const CityKnowledge & city) { return city.m_id == cityId; });
    auto city = it;
    if (city == m_knownCities.end()) {
        city = m_knownCities.get_iterator(m_knownCities.push_back(CityKnowledge(cityId)));
    }
    city->Update(wonder, location);
}

// Linux XP2 RVA 0x2001230
void CivKnowledge::UpdateUnit(GameCore::PlayerTypes owner, GameCore::UnitTypes unit,
                              const GameCore::PlotCoord & location, uint damage,
                              GameCore::MilitaryFormationTypes formation, uint unitId) {
    if (location.IsValid())
        m_playerArmies[int(owner)].AddUnit(unit, location, damage, formation, unitId);
}

// Linux XP2 RVA 0x20012b0
void CivKnowledge::UpdateBarbarianCamp(const GameCore::Map::Plot::Instance & plot) {
    const auto it = std::find_if(m_barbarians.begin(), m_barbarians.end(),
                                 [&plot](const BarbarianKnowledge & camp) {
                                     return camp.m_campLocation == plot.GetLocation();
                                 });
    auto camp = it;
    if (camp == m_barbarians.end()) {
        camp = m_barbarians.get_iterator(m_barbarians.push_back(BarbarianKnowledge(plot)));
    }
    camp->UpdateCamp(plot);
}

// Linux XP2 RVA 0x20013a0
void CivKnowledge::RemovePlayer(GameCore::PlayerTypes player) {
    m_playerArmies[int(player)].Reset();
    const auto last = std::remove_if(m_knownCities.begin(), m_knownCities.end(), [player](const CityKnowledge & city) {
        return city.GetOwner() == player;
    });
    m_knownCities.erase(last, m_knownCities.end());
}

// Linux XP2 RVA 0x2001490
bool CivKnowledge::IsAnyoneBuilding(GameCore::BuildingTypes building, bool onlyConsiderOthers) const {
    for (auto it = m_knownCities.begin(); it != m_knownCities.end(); ++it) {
        const auto & city = *it;
        if ((city.m_buildingsInProgress[int(building)] || city.m_hasBuildings[int(building)]) &&
            (!onlyConsiderOthers || city.m_id.GetOwner() != m_owner))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2001520
int CivKnowledge::GetNumKnownUnits(GameCore::PlayerTypes player, GameCore::UnitTypes unit) const {
    return m_playerArmies[int(player)][unsigned(unit)];
}

// Linux XP2 RVA 0x2001540
int CivKnowledge::GetArmyAt(GameCore::PlayerTypes player, const GameCore::PlotCoord & location,
                            uint range, ArmyInfo & info, int referenceStrength,
                            uint turnsSinceSeen, bool includeCityAttacks) const {
    info.clear();
    uint numUnitTypes = GameCore::Definitions::GetUnitDefinitions().GetCount();
    int armyStrength = 0;
    ::Types::Vector<GameCore::AI::UnitInfo, ::Types::LinearAlloc::Default<1, 0> > units;
    int damageReductionMax = GameCore::Context::Globals::GetParameters()->COMBAT_WOUNDED_DAMAGE_MULTIPLIER();
    int playerCorpsModifier = GameCore::Player::Manager::GetInstance().GetPlayer(player).GetUnits()
                                 .GetModifiedArmyCorpsStrength(true, true);
    int playerArmyModifier = GameCore::Player::Manager::GetInstance().GetPlayer(player).GetUnits()
                                .GetModifiedArmyCorpsStrength(true, false);

    for (uint i = 0; i < numUnitTypes; ++i) {
        int num = m_playerArmies[int(player)].UnitsAt(i, location, range, units, turnsSinceSeen);
        if (num > 0) {
            const auto & unitDef = GameCore::Definitions::GetUnitDefinitions().At(i);
            int combatStrength = std::max(unitDef->GetCombat(), unitDef->GetRangedCombat());
            if (combatStrength >= referenceStrength) {
                armyStrength += combatStrength * num;
                for (const GameCore::AI::UnitInfo & unit : units) {
                    armyStrength -= int(float(unit.KnownDamage * damageReductionMax) * 0.01f);
                    if (int(unit.MilitaryFormation) == 1) {
                        armyStrength += GameCore::Context::Globals::GetParameters()->COMBAT_CORPS_STRENGTH_MODIFIER()
                                        + playerCorpsModifier;
                    } else if (int(unit.MilitaryFormation) == 2) {
                        armyStrength += GameCore::Context::Globals::GetParameters()->COMBAT_ARMY_STRENGTH_MODIFIER()
                                        + playerArmyModifier;
                    }
                }

                info.push_back(ArmyUnitInfo(GameCore::UnitTypes(int(i)), uint(num)));
            }
        }
    }

    if (includeCityAttacks) {
        const auto * map = GameCore::Context::Globals::GetMap();
        for (const GameCore::AI::CityKnowledge & city : m_knownCities) {
            if (city.GetOwner() != player) continue;
            for (const GameCore::AI::DistrictDefenses & defense : city.m_cityDefenses) {
                if (defense.AttackStrength > FixedPointT<8>(0) &&
                    uint(map->GetPlotDistance(defense.Location, location)) <= range)
                    armyStrength += defense.AttackStrength.AsInt();
            }
        }
    }

    return armyStrength;
}

// Linux XP2 RVA 0x20019e0
bool CivKnowledge::GetFullArmyIn(GameCore::PlayerTypes player, const GameCore::Map::Area::Instance * area,
                                 const GameCore::Map::Region::Instance * region, ArmyInfo & info,
                                 uint turnsSinceSeen) const {
    info.clear();
    uint numUnitTypes = GameCore::Definitions::GetUnitDefinitions().GetCount();
    GameCore::IDType regionId = region ? region->GetID() : -1;
    ::Types::Vector<GameCore::AI::UnitInfo, ::Types::LinearAlloc::Default<1, 0> > unitInfo;
    for (uint i = 0; i < numUnitTypes; ++i) {
        int num = m_playerArmies[int(player)].UnitsIn(i, (area ? area->GetID() : -1), regionId, unitInfo);
        for (GameCore::AI::UnitInfo unit : unitInfo) {
            if (unit.TurnsSinceObservation > turnsSinceSeen) continue;
            info.push_back(ArmyUnitInfo(GameCore::UnitTypes(int(i)), unit.Location));
        }
    }
    return info.size() > 0;
}

// Linux XP2 RVA 0x2001b60
int CivKnowledge::GetArmyStrength(GameCore::PlayerTypes player, const GameCore::Map::Area::Instance * area,
                                  const GameCore::Map::Region::Instance * region, uint turnsSinceSeen) const {
    uint numUnitTypes = GameCore::Definitions::GetUnitDefinitions().GetCount();
    GameCore::IDType areaId = area ? area->GetID() : -1;
    int strength = 0;
    GameCore::IDType regionId = region ? region->GetID() : -1;
    ::Types::Vector<GameCore::AI::UnitInfo, ::Types::LinearAlloc::Default<1, 0> > unitInfo;
    for (uint i = 0; i < numUnitTypes; ++i) {
        int num = m_playerArmies[int(player)].UnitsIn(i, areaId, regionId, unitInfo);
        if (num > 0) {
            int unitStrength = GameCore::Definitions::GetUnitDefinitions().At(i)->GetCombat() >
                               GameCore::Definitions::GetUnitDefinitions().At(i)->GetRangedCombat()
                ? GameCore::Definitions::GetUnitDefinitions().At(i)->GetCombat()
                : GameCore::Definitions::GetUnitDefinitions().At(i)->GetRangedCombat();
            for (GameCore::AI::UnitInfo unit : unitInfo) {
                if (unit.TurnsSinceObservation <= turnsSinceSeen) strength += unitStrength;
            }
        }
    }
    return strength;
}

// Linux XP2 RVA 0x2001d20
void CivKnowledge::GetUnseenUnits(GameCore::PlayerTypes playerId, ArmyInfo & info,
                                  int turnsSinceSeen, int allowedRange) const {
    info.clear();
    uint numUnitTypes = GameCore::Definitions::GetUnitDefinitions().GetCount();
    const auto & player = GameCore::Context::Globals::GetPlayer(playerId);
    const auto * map = GameCore::Context::Globals::GetMap();
    ::Types::Vector<GameCore::AI::UnitInfo, ::Types::LinearAlloc::Default<1, 0> > unitInfo;
    for (uint i = 0; i < numUnitTypes; ++i) {
        m_playerArmies[int(playerId)].Units(i, unitInfo);
        for (auto & unit : unitInfo) {
            int num = int(unit.TurnsSinceObservation);
            if (num != turnsSinceSeen) continue;
            const auto * unitInstance = player.GetUnits().Find(unit.UnitId);
            if (!unitInstance || unitInstance->IsDelayedDeath()) continue;
            num = map->GetPlotDistance(unitInstance->GetLocation(), unit.Location);
            if (num > allowedRange) continue;
            info.push_back(ArmyUnitInfo(GameCore::UnitTypes(int(i)), unitInstance->GetLocation()));
            info.back().Num = unit.UnitId;
        }
    }
}

// Linux XP2 RVA 0x2001ed0
void CivKnowledge::StartWar(GameCore::PlayerTypes opponent, GameCore::WarTypes warType,
                            GameCore::FixedPoint goalScore) {
    m_warKnowledge[int(opponent)].Initialize(opponent, warType, goalScore);
}

// Linux XP2 RVA 0x2001fb0
void CivKnowledge::InitializePlayer(GameCore::PlayerTypes player) {
    const int index = GameCore::Player::Manager::GetInstance().GetPlayerToIndex()[int(player)];
    if (index >= int(m_playerKnowledge.size())) return;
    m_playerKnowledge[index].Initialize(player);
    m_tradeKnowledge.Initialize(player);
}

// Linux XP2 RVA 0x2002030
const GameCore::AI::PlayerKnowledge & CivKnowledge::GetPlayerKnowledge(GameCore::PlayerTypes player) const {
    return m_playerKnowledge[GameCore::Player::Manager::GetInstance().GetPlayerToIndex()[int(player)]];
}

// Linux XP2 RVA 0x20045e0
CivKnowledge::ArmyUnitInfo::ArmyUnitInfo(GameCore::UnitTypes unit, const GameCore::PlotCoord & location)
    : UnitType(unit), Num(1), Location(location) {}

// Linux XP2 RVA 0x1ffdbe0
AutoVariableString CivKnowledge::toString() const {
    AutoVariableString text;
    text.sprintf("Player %d, Cities: ", m_owner);
    text << m_knownCities;
    for (int player = 0; player < 64; ++player) {
        text.append_sprintf("Army %d: ", static_cast<int>(player));
        text << m_playerArmies[player];
    }
    for (int player = 0; player < 64; ++player) {
        text.append_sprintf("Player Knowledge %d: %3.1f",
        static_cast<int>(player), m_playerKnowledge[player].VictoryProgress().AsFloat());
        text.append_sprintf("War %d: %3.1f of %3.1f", m_warKnowledge[player].Opponent(),
            m_warKnowledge[player].CurrentWarScore().AsFloat(), m_warKnowledge[player].Goal().AsFloat());
    }
    text.append(" Barbs: ");
    text << m_barbarians;
    text.append("Yields & errors: ");
    text << m_yieldAverage;
    text << m_yieldError;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x1ffdb90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CivKnowledge & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Definition {
// Find comes before At, which uses the same vector access.
template const Yield* DefinitionCollectionWithTypeIndex<Yield>::Find(uint32_t) const;
}

// Emitted first, so that the compiler knows they cannot throw.
// (conversion instantiation removed)
// (conversion instantiation removed)
// (conversion instantiation removed)
template const GameCore::AI::BarbarianKnowledge* ::Types::Vector<GameCore::AI::BarbarianKnowledge, ::Types::LinearAlloc::Default<1, 0>>::begin() const;
template const GameCore::AI::WarKnowledge* ::Types::Vector<GameCore::AI::WarKnowledge, ::Types::LinearAlloc::Default<1, 0>>::begin() const;
template const FixedPointT<8>& ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>::operator[](size_t) const;

namespace GameCore::AI {

// Linux XP2 RVA 0x2002070
void CivKnowledge::LogCivKnowledge() const {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x17115e42u);
    if (!log || !log->IsEnabled()) return;
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    ::String::Basic yields("");
    ::String::Basic text;
    for (size_t i = 0; i < Definitions::GetYieldDefinitions().GetCount(); ++i) {
        text.Format("%s %3.2f +/- %3.2f,", Definitions::GetYieldDefinitions().At(static_cast<uint>(i))->GetYieldType(),
                    m_yieldAverage[i].AsFloat(), m_yieldError[i].AsFloat());
        yields += text;
    }
    log->Message("%d, %d, START LOG, , %s", gameTurn, m_owner, yields.c_str());
    const CityTradeInfo& trade = m_tradeKnowledge.GetBestTradeCity();
    log->Message("%d, %d, TRADE, TO %d, VAL %3.2f", gameTurn, m_owner, trade.m_kToCity.GetPlayer(),
                 trade.m_xTotalValue.AsFloat());
    for (const CityKnowledge& city : m_knownCities) city.LogCityKnowledge(gameTurn, m_owner, log);
    for (const ArmyKnowledge& army : m_playerArmies) army.LogArmyKnowledge(gameTurn, m_owner, log);
    for (const BarbarianKnowledge& camp : m_barbarians) camp.LogBarbarianKnowledge(gameTurn, m_owner, log);
    for (const WarKnowledge& war : m_warKnowledge) war.LogWarKnowledge(gameTurn, m_owner, log);
}

} // namespace GameCore::AI

// Streams of whole containers. The element operators live beside their types.
namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::MilitaryDefense::Assignment&);
IStream& operator>>(IStream&, GameCore::AI::MilitaryDefense::Assignment&);
OStream& operator<<(OStream&, const GameCore::AI::DiplomaticActions&);
IStream& operator>>(IStream&, GameCore::AI::DiplomaticActions&);
OStream& operator<<(OStream&, const GameCore::AI::TriggeredTransition&);
IStream& operator>>(IStream&, GameCore::AI::TriggeredTransition&);
OStream& operator<<(OStream&, const GameCore::AI::DiplomaticTransition&);
IStream& operator>>(IStream&, GameCore::AI::DiplomaticTransition&);
OStream& operator<<(OStream&, const GameCore::AI::SiteEvaluationJob&);
IStream& operator>>(IStream&, GameCore::AI::SiteEvaluationJob&);
OStream& operator<<(OStream&, const GameCore::AI::AiTarget&);
IStream& operator>>(IStream&, GameCore::AI::AiTarget&);
OStream& operator<<(OStream&, const GameCore::AI::BarbarianKnowledge&);
IStream& operator>>(IStream&, GameCore::AI::BarbarianKnowledge&);
OStream& operator<<(OStream&, const GameCore::AI::CityKnowledge&);
IStream& operator>>(IStream&, GameCore::AI::CityKnowledge&);
OStream& operator<<(OStream&, const GameCore::AI::CitySiteEvaluation&);
IStream& operator>>(IStream&, GameCore::AI::CitySiteEvaluation&);
OStream& operator<<(OStream&, const GameCore::AI::DiplomaticActionHandler&);
IStream& operator>>(IStream&, GameCore::AI::DiplomaticActionHandler&);
OStream& operator<<(OStream&, const GameCore::AI::DiplomaticState&);
IStream& operator>>(IStream&, GameCore::AI::DiplomaticState&);
OStream& operator<<(OStream&, const GameCore::AI::ExplorationInfo&);
IStream& operator>>(IStream&, GameCore::AI::ExplorationInfo&);
OStream& operator<<(OStream&, const GameCore::AI::GreatWorkCollectionAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::GreatWorkCollectionAnalysis&);
OStream& operator<<(OStream&, const GameCore::AI::MilitaryDefense&);
IStream& operator>>(IStream&, GameCore::AI::MilitaryDefense&);
OStream& operator<<(OStream&, const GameCore::AI::Operation::TeamRequirement&);
IStream& operator>>(IStream&, GameCore::AI::Operation::TeamRequirement&);
OStream& operator<<(OStream&, const GameCore::AI::PlayerKnowledge&);
IStream& operator>>(IStream&, GameCore::AI::PlayerKnowledge&);
OStream& operator<<(OStream&, const GameCore::AI::UnitInfo&);
IStream& operator>>(IStream&, GameCore::AI::UnitInfo&);
OStream& operator<<(OStream&, const GameCore::AI::WarKnowledge&);
IStream& operator>>(IStream&, GameCore::AI::WarKnowledge&);
} // namespace Serialization

// Linux XP2 RVA 0x21abd50
template Serialization::OStream& Serialization::operator<< <GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2004c90
template Serialization::OStream& Serialization::operator<< <GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2004c30
template Serialization::OStream& Serialization::operator<< <GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x208c410
template Serialization::OStream& Serialization::operator<< <GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> > const&);
// Linux XP2 RVA 0x2096760
template Serialization::OStream& Serialization::operator<< <GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> > const&);
// Linux XP2 RVA 0x214da60
template Serialization::OStream& Serialization::operator<< <GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x21657f0
template Serialization::OStream& Serialization::operator<< <GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2004cf0
template Serialization::OStream& Serialization::operator<< <GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2005500
template Serialization::OStream& Serialization::operator<< <GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2004d90
template Serialization::OStream& Serialization::operator<< <GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x21abe80
template Serialization::OStream& Serialization::operator<< <unsigned int, GameCore::AI::ExplorationInfo>(Serialization::OStream&, eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator> const&);
// Linux XP2 RVA 0x21abdb0
template Serialization::IStream& Serialization::operator>><GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::AiTarget, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x20047d0
template Serialization::IStream& Serialization::operator>><GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x20047c0
template Serialization::IStream& Serialization::operator>><GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2126500
template Serialization::IStream& Serialization::operator>><GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x208c470
template Serialization::IStream& Serialization::operator>><GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >&);
// Linux XP2 RVA 0x20967c0
template Serialization::IStream& Serialization::operator>><GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >&);
// Linux XP2 RVA 0x203d160
template Serialization::IStream& Serialization::operator>><GameCore::AI::GreatWorkCollectionAnalysis, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::GreatWorkCollectionAnalysis, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x214df80
template Serialization::IStream& Serialization::operator>><GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2165850
template Serialization::IStream& Serialization::operator>><GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2008bb0
template Serialization::IStream& Serialization::operator>><GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::PlayerKnowledge, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x20056f0
template Serialization::IStream& Serialization::operator>><GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2008f30
template Serialization::IStream& Serialization::operator>><GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::WarKnowledge, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x20025d0
template Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x21ac090
template Serialization::IStream& Serialization::operator>><unsigned int, GameCore::AI::ExplorationInfo>(Serialization::IStream&, eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator>&);
// Linux XP2 RVA 0x21abf00
template Serialization::IStream& Serialization::operator>><int, 16>(Serialization::IStream&, Types::StaticBitField<int, 16>&);
// Linux XP2 RVA 0x214d6a0
template Serialization::OStream& Serialization::operator<< <GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x214d720
template Serialization::IStream& Serialization::operator>><GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x20967d0
template Serialization::OStream& Serialization::operator<< <GameCore::AI::DiplomaticActions>(Serialization::OStream&, eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&);
// Linux XP2 RVA 0x2096870
template Serialization::IStream& Serialization::operator>><GameCore::AI::DiplomaticActions>(Serialization::IStream&, eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>&);
// Linux XP2 RVA 0x2096950
template Serialization::OStream& Serialization::operator<< <GameCore::AI::TriggeredTransition>(Serialization::OStream&, eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator> const&);
// Linux XP2 RVA 0x2098aa0
template Serialization::IStream& Serialization::operator>><GameCore::AI::TriggeredTransition>(Serialization::IStream&, eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>&);
// Linux XP2 RVA 0x20968f0
template Serialization::OStream& Serialization::operator<< <GameCore::AI::DiplomaticTransition>(Serialization::OStream&, eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator> const&);
// Linux XP2 RVA 0x2098410
template Serialization::IStream& Serialization::operator>><GameCore::AI::DiplomaticTransition>(Serialization::IStream&, eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>&);
// Linux XP2 RVA 0x2133ac0
template Serialization::IStream& Serialization::operator>><GameCore::AI::SiteEvaluationJob, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::SiteEvaluationJob, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2194790
template Serialization::OStream& Serialization::operator<< <GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x21947f0
template Serialization::IStream& Serialization::operator>><GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >&);

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffc7e0
void CityKnowledge::Write(Serialization::OStream & stream) const {
    const uint version = 7;
    stream << version;
    Serialization::EnumToStream(stream, m_id.GetOwner());
    stream << m_id.GetID();
    stream << m_turnsSinceObservation;
    stream << m_population;
    stream << m_location;
    stream << m_region;
    stream << m_isOriginalCapital;
    stream << m_isCapital;
    stream << m_isOccupied;
    stream << m_cityReligion;
    stream << m_currentLoyalty;
    stream << m_loyaltyChangePerTurn;
    stream << m_nextCivIdentity;
    stream << m_cityDefenses;
    Serialization::WriteIndexHashArray(stream, &m_expectedYield.front(),
                                       Definitions::GetYieldDefinitions());
    Serialization::WriteIndexHashArray(stream, &m_hasBuildings.front(),
                                       Definitions::GetBuildingDefinitions());
    Serialization::WriteIndexHashArray(stream, &m_buildingsInProgress.front(),
                                       Definitions::GetBuildingDefinitions());
    Serialization::WriteIndexHashArray(stream, &m_cityDistricts.front(),
                                       Definitions::GetDistrictDefinitions());
    stream << m_greatWorksInCity;
    stream << m_ownedResources;
}

// Linux XP2 RVA 0x1ffc990
void CityKnowledge::Read(Serialization::IStream & stream) {
    uint version;
    stream >> version;
    GameCore::PlayerTypes owner;
    uint id;
    Serialization::EnumFromStream(stream, owner);
    stream >> id;
    m_id = GameCore::Player::CityID(owner, id);
    stream >> m_turnsSinceObservation;
    stream >> m_population;
    stream >> m_location;
    stream >> m_region;
    Serialization::ReadVersioned(stream, m_isOriginalCapital, version, 5, false);
    stream >> m_isCapital;
    Serialization::ReadVersioned(stream, m_isOccupied, version, 4, false);
    Serialization::ReadVersioned(stream, m_cityReligion, version, 2,
                                 GameCore::ReligionTypes(-1));
    Serialization::ReadVersioned(stream, m_currentLoyalty, version, 6,
                                 GameCore::FixedPoint(100));
    Serialization::ReadVersioned(stream, m_loyaltyChangePerTurn, version, 6,
                                 GameCore::FixedPoint(0));
    Serialization::ReadVersioned(stream, m_nextCivIdentity, version, 6,
                                 GameCore::PlayerTypes(-1));
    stream >> m_cityDefenses;
    Serialization::ReadIndexHashArray(stream, &m_expectedYield.front(),
                                      Definitions::GetYieldDefinitions());
    Serialization::ReadIndexHashArray(stream, &m_hasBuildings.front(),
                                      Definitions::GetBuildingDefinitions());
    Serialization::ReadIndexHashArray(stream, &m_buildingsInProgress.front(),
                                      Definitions::GetBuildingDefinitions());
    Serialization::ReadIndexHashArrayVersioned(stream, &m_cityDistricts.front(),
                                               Definitions::GetDistrictDefinitions(), version, 3, 0);
    Serialization::ReadVersioned(stream, m_greatWorksInCity, version, 7, m_greatWorksInCity);
    Serialization::ReadVersioned(stream, m_ownedResources, version, 7, m_ownedResources);
}

// Linux XP2 RVA 0x1ffd9d0
AutoVariableString CityKnowledge::toString() const {
    AutoVariableString text;
    text.sprintf("City %d %d at %d %d, Region %d, %s capital, Pop %d, last seen %d, religion %d, yields: ",
        m_id.GetOwner(), m_id.GetID(), m_location.x, m_location.y, m_region,
        (m_isCapital ? "Is" : "Is not"), m_population, m_turnsSinceObservation, m_cityReligion);
    text << m_expectedYield;
    text.append("Bldgs: ");
    text << m_hasBuildings;
    text << m_buildingsInProgress;
    text.append("Districts: ");
    text << m_cityDistricts;
    text.append_sprintf("Religion %d, Defenses: ", m_cityReligion);
    for (auto defense = m_cityDefenses.begin(), end = m_cityDefenses.end(); defense != end; ++defense) {
        text.append_sprintf("District %d %d type %d Garrison %3.1f, Outer Def %3.1f, Attack %3.1f ",
                defense->DistrictId.GetOwner(), defense->DistrictId.GetID(), defense->District,
                defense->GarrisonDefense.AsFloat(), defense->OuterDefense.AsFloat(), defense->AttackStrength.AsFloat());
    }
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x1ffd980
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityKnowledge & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x1fffad0
void PlayerKnowledge::Update() {
    if (m_playerId == static_cast<GameCore::PlayerTypes>(-1)) {
        return;
    }

    m_victoryProgress = 0;
    const GameCore::Player::Instance & player =
        GameCore::Context::Globals::GetPlayer(m_playerId);
    const GameCore::Game::VictoryManager & victoryManager =
        GameCore::Context::Globals::GetGame()->GetVictoryManager();

    int totalProgress;
    int curProgress;
    for (const auto & victory : victoryManager.GetVictoryRequirements()) {
        if (victory.TeamId != player.GetTeam()) {
            continue;
        }
        if (!victory.RequirementSet) {
            continue;
        }
        if (victory.RequirementSet->GetProgress(curProgress, totalProgress) &&
            totalProgress > 0) {
            const GameCore::FixedPoint progress =
                GameCore::FixedPoint(curProgress) / GameCore::FixedPoint(totalProgress);
            m_victoryProgress = std::max(m_victoryProgress, progress);
        }
    }
}

} // namespace GameCore::AI

// XP2 has the archived player ID accessor before it emits GetID.
template const GameCore::PlayerTypes& FAutoVariable<GameCore::PlayerTypes,GameCore::Player::Instance>::get() const;

namespace GameCore::AI {

// Linux XP2 RVA 0x1fffcf0
void TradeKnowledge::CalculateBestTradeRouteValue() {
    m_bestTradeCity.Clear();
    const GameCore::Player::Instance* player = GameCore::Player::Manager::GetInstance().GetValidPlayer(m_owner);
    if (!player) return;

    uint uiYieldCount = GameCore::Definitions::GetYieldDefinitions().GetCount();
    GameCore::FixedPointBufferVector aTradeRouteOriginYields(
        static_cast<GameCore::FixedPoint*>(
            __builtin_alloca(sizeof(GameCore::FixedPoint) * uiYieldCount)),
        uiYieldCount);
    GameCore::FixedPointBufferVector aTradeRouteDestinationYields(
        static_cast<GameCore::FixedPoint*>(
            __builtin_alloca(sizeof(GameCore::FixedPoint) * uiYieldCount)),
        uiYieldCount);
    GameCore::AI::CityTradeInfo kTemp;

    for (const auto& city : player->GetCities().GetList()) {
        const auto& cityTrade = city.GetCityBuildAI().GetTrade();
        for (const auto& cityKnowledge : player->GetTargets().GetKnowledgeBase().GetKnownCities()) {
            if (!cityTrade.HasTradePathTo(cityKnowledge.GetId())) continue;

            kTemp.Clear();
            GameCore::FixedPoint xValue{0};
            GameCore::FixedPoint xHighestOriginValue{0};
            GameCore::FixedPoint xHighestDestinationValue{0};
            if (cityKnowledge.GetOwner() != player->GetID() &&
                !player->IsAtWarWith(cityKnowledge.GetOwner())) {
                GameCore::Rules::Economic::Get().CalculateTradeRouteOriginYields(
                    city.GetComponentID(), cityKnowledge.GetId(), &aTradeRouteOriginYields,
                    static_cast<GameCore::ResourceTypes>(-1), true);

                for (const auto& yield : GameCore::Definitions::GetYieldDefinitions()) {
                    const auto yieldType = static_cast<GameCore::YieldTypes>(yield->GetCollectionIndex());
                    xValue = GameCore::AI::ValueManager::NormalizeYields(
                        aTradeRouteOriginYields[static_cast<size_t>(yieldType)], yieldType, player);
                    kTemp.m_kTradeYieldValuesForOriginCity[static_cast<unsigned int>(yieldType)] = xValue;
                    kTemp.m_xTotalValue += xValue;
                    if (xValue >= xHighestOriginValue) {
                        xHighestOriginValue = xValue;
                        kTemp.m_eBestYieldForOriginCity = yieldType;
                    }
                }
            } else if (cityKnowledge.GetOwner() == player->GetID()) {
                GameCore::Rules::Economic::Get().CalculateTradeRouteOriginYields(
                    city.GetComponentID(), cityKnowledge.GetId(), &aTradeRouteOriginYields,
                    static_cast<GameCore::ResourceTypes>(-1), true);
                GameCore::Rules::Economic::Get().CalculateTradeRouteDestinationYields(
                    city.GetComponentID(), cityKnowledge.GetId(), &aTradeRouteDestinationYields,
                    static_cast<GameCore::ResourceTypes>(-1), true);

                for (const auto& yield : GameCore::Definitions::GetYieldDefinitions()) {
                    const auto yieldType = static_cast<GameCore::YieldTypes>(yield->GetCollectionIndex());
                    xValue = GameCore::AI::ValueManager::NormalizeYields(
                        aTradeRouteOriginYields[static_cast<size_t>(yieldType)], yieldType, player);
                    kTemp.m_kTradeYieldValuesForOriginCity[static_cast<unsigned int>(yieldType)] = xValue;
                    kTemp.m_xTotalValue += xValue;
                    if (xValue >= xHighestOriginValue) {
                        xHighestOriginValue = xValue;
                        kTemp.m_eBestYieldForOriginCity = yieldType;
                    }

                    xValue = GameCore::AI::ValueManager::NormalizeYields(
                        aTradeRouteDestinationYields[static_cast<size_t>(yieldType)], yieldType, player);
                    kTemp.m_kTradeYieldValuesForDestinationCity[static_cast<unsigned int>(yieldType)] = xValue;
                    kTemp.m_xTotalValue += xValue;
                    if (xValue >= xHighestDestinationValue) {
                        xHighestDestinationValue = xValue;
                        kTemp.m_eBestYieldForDestinationCity = yieldType;
                    }
                }
            }

            if (m_bestTradeCity.m_xTotalValue < kTemp.m_xTotalValue)
                m_bestTradeCity = std::move(kTemp);
        }
    }
}

} // namespace GameCore::AI
