#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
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
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityAIManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include <algorithm>
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldPerEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChangeBonusWithPower.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldsOutsideTerritory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.parts/MutuallyExclusiveBuilding.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/InstanceEstablished.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Economic_Shared.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantMap.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInitializationParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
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
#include "Civ6/Src/GameCore/Core/Common/City_Utility.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.inl"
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
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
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
#include "Civ6/Src/GameCore/Core/Common/City_IInitializationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.parts/Building_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChangeBonusWithPower.parts/Building_YieldChangeBonusWithPower.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldPerEra.parts/Building_YieldPerEra.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldsOutsideTerritory.parts/Improvement_YieldsOutsideTerritory.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.parts/LoyaltyLevel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.parts/MutuallyExclusiveBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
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
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_TurnManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/YieldPerTerrainType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/HappinessModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/TerrainModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/ImprovementValidTerrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/DynamicAdjacencyBonus.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"

namespace Serialization {

static const int CurrentVersion = 51;

// Linux XP2 RVA 0x2890910
OStream& operator<<(OStream& stream, const GameCore::City::DynamicAdjacencyBonus& value) {
    stream << CurrentVersion;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eDistrict), GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eFeatureType), GameCore::Definitions::GetFeatureDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eTerrainType), GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eImprovementType), GameCore::Definitions::GetImprovementDefinitions());
    stream << value.m_bRiver;
    stream << value.m_bAdjacentDistrict;
    stream << value.m_iAppeal;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eYield), GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_iTilesRequired;
    stream << value.m_iAmount;
    stream << value.m_szDescription;
    return stream;
}

// Linux XP2 RVA 0x28909f0
IStream& operator>>(IStream& stream, GameCore::City::DynamicAdjacencyBonus& value) {
    int version;
    stream >> version;
    if (version < 15) {
        stream >> value.m_eDistrict;
        stream >> value.m_eFeatureType;
        stream >> value.m_eTerrainType;
    } else {
        value.m_eDistrict = static_cast<GameCore::DistrictTypes>(ReadHashToIndexVersioned(
            stream, GameCore::Definitions::GetDistrictDefinitions(), version, 15, -1));
        value.m_eFeatureType = static_cast<GameCore::FeatureTypes>(ReadHashToIndexVersioned(
            stream, GameCore::Definitions::GetFeatureDefinitions(), version, 15, -1));
        value.m_eTerrainType = static_cast<GameCore::TerrainTypes>(ReadHashToIndexVersioned(
            stream, GameCore::Definitions::GetTerrainDefinitions(), version, 15, -1));
    }
    value.m_eImprovementType = static_cast<GameCore::ImprovementTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetImprovementDefinitions(), version, 51, -1));
    ReadVersioned(stream, value.m_bRiver, version, 27, false);
    stream >> value.m_bAdjacentDistrict;
    ReadVersioned(stream, value.m_iAppeal, version, 15, -1);
    if (version < 15) {
        stream >> value.m_eYield;
    } else {
        value.m_eYield = static_cast<GameCore::YieldTypes>(ReadHashToIndexVersioned(
            stream, GameCore::Definitions::GetYieldDefinitions(), version, 15, -1));
    }
    ReadVersioned(stream, value.m_iTilesRequired, version, 22, 1);
    stream >> value.m_iAmount;
    stream >> value.m_szDescription;
    return stream;
}

// Linux XP2 RVA 0x2890bf0
OStream& operator<<(OStream& stream, const GameCore::City::YieldPerTerrainType& value) {
    stream << CurrentVersion;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eTerrainType), GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eYieldType), GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_xAmount;
    return stream;
}

// Linux XP2 RVA 0x2890c50
IStream& operator>>(IStream& stream, GameCore::City::YieldPerTerrainType& value) {
    int version;
    stream >> version;
    value.m_eTerrainType = static_cast<GameCore::TerrainTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetTerrainDefinitions(), version, 50, -1));
    value.m_eYieldType = static_cast<GameCore::YieldTypes>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetYieldDefinitions(), version, 50, -1));
    ReadVersioned(stream, value.m_xAmount, version, 50, 0);
    return stream;
}

// Linux XP2 RVA 0x2890d00
OStream& operator<<(OStream& stream, const GameCore::City::HappinessModifiers& value) {
    stream << static_cast<int>(value.m_eHappinessType);
    stream << value.m_eGreatPersonClassType;
    stream << value.m_eYieldType;
    stream << value.iYieldAmount;
    stream << value.iGreatPersonAmount;
    return stream;
}

// Linux XP2 RVA 0x2890f30
OStream& operator<<(OStream& stream, const GameCore::City::Instance& value) {
    stream << CurrentVersion;
    stream << value.m_id;
    stream << value.m_kLocation;
    stream << value.m_eOwner;
    stream << value.m_eOriginalOwner;
    stream << value.m_eOwnerBeforeOccupation;
    stream << value.m_eLiberator;
    stream << value.m_cityAiId;
    stream << value.m_iPopulation;
    stream << value.m_bCapital;
    stream << value.m_bOriginalCapital;
    stream << value.m_eLastTransferType;
    stream << value.m_eJustConqueredFrom;
    stream << value.m_eJustRebelledFrom;
    stream << value.m_iLastBarbarianInvasionTurn;
    stream << value.m_bOccupied;
    stream << value.m_iLastWarmongerPenalty;
    stream << value.m_iProductionUnitChanges;
    stream << value.m_iProductionBuildingChanges;
    stream << value.m_iProductionDistrictChanges;
    stream << value.m_iWonderEnvoy;
    stream << value.m_bDelayedDeath;
    stream << value.m_bTransferring;
    stream << value.m_aYieldModifiers;
    stream << value.m_aFollowerYieldModifiers;
    stream << value.m_aYieldModifiersPerGovernorTitle;
    stream << value.m_aYieldChanges;
    stream << value.m_aYieldPerDistrict;
    stream << value.m_aExtraYieldPerPopulation;
    stream << value.m_aAllowIncomingRegionalStackingCounts;
    stream << value.m_aYieldPerUnitComplete;
    stream << value.m_aYieldPerBuildingComplete;
    stream << value.m_aYieldPerWonderComplete;
    stream << value.m_aYieldPerTerrainClassCities;
    stream << value.m_aProjectYield;
    stream << value.m_aYieldModifierFromFaithCity;
    stream << value.m_aCityHappinessModifierList;
    stream << value.m_aCityTerrainModifierList;
    stream << value.m_aCityImprovementValidTerrainList;
    stream << value.m_aCityYieldPerTerrainClassCitiesImprovementList;
    stream << value.m_uiProjectYieldProjectHash;
    stream << value.m_iHousingPerDistrict;
    stream << value.m_aDynamicBonuses;
    stream << value.m_aYieldPerTerrainType;
    stream << value.m_iMaxUnitLevel;
    stream << value.m_xUnitExperienceModifier;
    stream << value.m_iAttacksPerTurn;
    stream << value.m_iGreatPersonPointBonusPercent;
    stream << value.m_bSettlerConsumePop;
    stream << value.m_aYieldPerFlood;
    stream << value.m_iEspionageDefenseBonus;
    stream << value.m_bProjectProduction;
    stream << value.m_iPreventBypassOuterDefenses;
    stream << value.m_iPreventMeleeAttackOuterDefenses;
    stream << value.m_szName;
    stream << value.m_kAttributes;
    stream << value.m_kDistricts;
    stream << value.m_kCitizens;
    stream << value.m_kCulture;
    stream << value.m_kGold;
    stream << value.m_kGrowth;
    stream << value.m_kReligion;
    stream << value.m_kResources;
    stream << value.m_kBuildQueue;
    stream << value.m_kBuildings;
    stream << value.m_kCombat;
    stream << value.m_kTrade;
    stream << value.m_kCulturalIdentity;
    stream << value.m_kPower;
    value.m_kProperties.get().Serialize(
        stream, Data::VariantSerializationOptions::SaveKeyNames);
    stream << value.m_aiController;
    stream << value.m_iTurnCityFounded;
    stream << value.m_aAllowedImprovements;
    stream << value.m_aPopulationChangeOnCreation;
    stream << value.m_aYieldChangeBonusWithPowerModifier;
    return stream;
}

// Linux XP2 RVA 0x28913c0
IStream& operator>>(IStream& stream, GameCore::City::Instance& writeTo) {
    int iVersion;
    stream >> iVersion;
    stream >> writeTo.m_id;
    stream >> writeTo.m_kLocation;
    stream >> writeTo.m_eOwner;
    stream >> writeTo.m_eOriginalOwner;
    ReadVersioned(stream, writeTo.m_eOwnerBeforeOccupation, iVersion, 5,
                  writeTo.m_eOwner);
    ReadVersioned(stream, writeTo.m_eLiberator, iVersion, 31, GameCore::PlayerTypes(-1));
    stream >> writeTo.m_cityAiId;
    stream >> writeTo.m_iPopulation;
    stream >> writeTo.m_bCapital;
    ReadVersioned(stream, writeTo.m_bOriginalCapital, iVersion, 3, false);
    ReadVersioned(stream, writeTo.m_eLastTransferType, iVersion, 28,
                  static_cast<GameCore::CityTransferTypes>(0));

    if (iVersion >= 6) {
        stream >> writeTo.m_eJustConqueredFrom;
    } else if (iVersion >= 2) {
        bool bTemp;
        stream >> bTemp;
        writeTo.m_eJustConqueredFrom = GameCore::PlayerTypes(-1);
    }
    ReadVersioned(stream, writeTo.m_eJustRebelledFrom, iVersion, 29,
                  GameCore::PlayerTypes(-1));
    ReadVersioned(stream, writeTo.m_iLastBarbarianInvasionTurn, iVersion, 9, -1);
    ReadVersioned(stream, writeTo.m_bOccupied, iVersion, 4, false);

    if (iVersion >= 13 && iVersion <= 42) {
        int TempInt;
        stream >> TempInt;
        for (int& Penalty : writeTo.m_iLastWarmongerPenalty.edit())
            Penalty = TempInt;
    }
    ReadVersioned(stream, writeTo.m_iLastWarmongerPenalty.edit(), iVersion, 43,
                  writeTo.m_iLastWarmongerPenalty.get());
    ReadVersioned(stream, writeTo.m_iProductionUnitChanges, iVersion, 7, 0);
    ReadVersioned(stream, writeTo.m_iProductionBuildingChanges, iVersion, 7, 0);
    ReadVersioned(stream, writeTo.m_iProductionDistrictChanges, iVersion, 7, 0);
    ReadVersioned(stream, writeTo.m_iWonderEnvoy, iVersion, 14, 0);
    stream >> writeTo.m_bDelayedDeath;
    if (iVersion >= 12) stream >> writeTo.m_bTransferring;

    using YieldList = GameCore::IndexList<
        int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>,
        &GameCore::Definitions::GetYieldDefinitions, void>;
    using FixedPointYieldList = GameCore::IndexList<
        FixedPointT<8>,
        GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>,
        &GameCore::Definitions::GetYieldDefinitions, void>;

    if (iVersion >= 37 && iVersion <= 44) {
        FixedPointYieldList oldCachedCityYields;
        stream >> oldCachedCityYields;
    }
    GameCore::IndexSerializer::YieldTypes_ReadArray(
        stream, writeTo.m_aYieldModifiers.edit(), false);
    GameCore::IndexSerializer::YieldTypes_ReadArray(
        stream, writeTo.m_aFollowerYieldModifiers.edit(), false);
    if (iVersion >= 34) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldModifiersPerGovernorTitle.edit(), false);
    } else {
        writeTo.m_aYieldModifiersPerGovernorTitle.edit().Reset(FixedPointT<8>(0));
    }
    GameCore::IndexSerializer::YieldTypes_ReadArray(
        stream, writeTo.m_aYieldChanges.edit(), false);
    GameCore::IndexSerializer::YieldTypes_ReadArray(
        stream, writeTo.m_aYieldPerDistrict.edit(), false);

    if (iVersion >= 30) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aExtraYieldPerPopulation.edit(), false);
    } else if (iVersion >= 21) {
        YieldList tempYieldArray;
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, tempYieldArray, false);
        uint i = 0;
        for (int value : tempYieldArray) {
            writeTo.m_aExtraYieldPerPopulation.edit()[i] =
                FixedPointT<8>(value);
            ++i;
        }
    } else {
        writeTo.m_aExtraYieldPerPopulation.edit().Reset(FixedPointT<8>(0));
    }
    if (iVersion >= 26) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aAllowIncomingRegionalStackingCounts.edit(), false);
    } else {
        writeTo.m_aAllowIncomingRegionalStackingCounts.edit().Reset(0);
    }
    if (iVersion >= 16) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldPerUnitComplete.edit(), false);
    } else {
        writeTo.m_aYieldPerUnitComplete.edit().Reset(0);
    }
    if (iVersion >= 47) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldPerBuildingComplete.edit(), false);
    } else {
        writeTo.m_aYieldPerBuildingComplete.edit().Reset(0);
    }
    if (iVersion >= 47) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldPerWonderComplete.edit(), false);
    } else {
        writeTo.m_aYieldPerWonderComplete.edit().Reset(0);
    }
    if (iVersion >= 41) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldPerTerrainClassCities.edit(), false);
    } else {
        writeTo.m_aYieldPerTerrainClassCities.edit().Reset(0);
    }
    if (iVersion >= 10) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aProjectYield.edit(), false);
    } else {
        writeTo.m_aProjectYield.edit().Reset(FixedPointT<8>(0));
    }
    if (iVersion >= 49) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldModifierFromFaithCity.edit(), false);
    } else {
        writeTo.m_aYieldModifierFromFaithCity.edit().Reset(0);
    }

    ReadVersioned(stream, writeTo.m_aCityHappinessModifierList, iVersion, 19,
                  writeTo.m_aCityHappinessModifierList);
    ReadVersioned(stream, writeTo.m_aCityTerrainModifierList, iVersion, 40,
                  writeTo.m_aCityTerrainModifierList);
    ReadVersioned(stream, writeTo.m_aCityImprovementValidTerrainList, iVersion, 42,
                  writeTo.m_aCityImprovementValidTerrainList);
    ReadVersioned(stream, writeTo.m_aCityYieldPerTerrainClassCitiesImprovementList,
                  iVersion, 44, writeTo.m_aCityYieldPerTerrainClassCitiesImprovementList);
    ReadVersioned(stream, writeTo.m_uiProjectYieldProjectHash, iVersion, 11, 0xffffffffu);
    ReadVersioned(stream, writeTo.m_iHousingPerDistrict, iVersion, 20, 0);
    stream >> writeTo.m_aDynamicBonuses;
    ReadVersioned(stream, writeTo.m_aYieldPerTerrainType, iVersion, 50,
                  writeTo.m_aYieldPerTerrainType);
    stream >> writeTo.m_iMaxUnitLevel;
    stream >> writeTo.m_xUnitExperienceModifier;
    ReadVersioned(stream, writeTo.m_iAttacksPerTurn, iVersion, 18, 1);
    ReadVersioned(stream, writeTo.m_iGreatPersonPointBonusPercent, iVersion, 19, 0);
    ReadVersioned(stream, writeTo.m_bSettlerConsumePop, iVersion, 23, true);

    if (iVersion >= 38) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldPerFlood.edit(), false);
    } else {
        writeTo.m_aYieldPerFlood.edit().Reset(0);
    }
    ReadVersioned(stream, writeTo.m_iEspionageDefenseBonus, iVersion, 25, 0);
    ReadVersioned(stream, writeTo.m_bProjectProduction, iVersion, 32, false);
    ReadVersioned(stream, writeTo.m_iPreventBypassOuterDefenses, iVersion, 48, 0);
    ReadVersioned(stream, writeTo.m_iPreventMeleeAttackOuterDefenses, iVersion, 48, 0);

    if (iVersion >= 33 && iVersion <= 34) {
        GameCore::CityTransferTypes oldTransferType;
        stream >> oldTransferType;
    }
    stream >> writeTo.m_szName;
    stream >> writeTo.m_kAttributes;
    stream >> writeTo.m_kDistricts;
    stream >> writeTo.m_kCitizens;
    stream >> writeTo.m_kCulture;
    stream >> writeTo.m_kGold;
    stream >> writeTo.m_kGrowth;
    stream >> writeTo.m_kReligion;
    stream >> writeTo.m_kResources;
    stream >> writeTo.m_kBuildQueue;
    stream >> writeTo.m_kBuildings;
    stream >> writeTo.m_kCombat;
    stream >> writeTo.m_kTrade;
    if (iVersion >= 17) stream >> writeTo.m_kCulturalIdentity;
    if (iVersion >= 36) stream >> writeTo.m_kPower;
    writeTo.m_kProperties.edit().Unserialize(stream, nullptr);
    stream >> writeTo.m_aiController;
    ReadVersioned(stream, writeTo.m_iTurnCityFounded, iVersion, 8, 0);
    if (iVersion >= 24) stream >> writeTo.m_aAllowedImprovements;
    ReadVersioned(stream, writeTo.m_aPopulationChangeOnCreation, iVersion, 39,
                  writeTo.m_aPopulationChangeOnCreation);
    if (iVersion >= 46) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldChangeBonusWithPowerModifier.edit(), false);
    } else {
        writeTo.m_aYieldChangeBonusWithPowerModifier.edit().Reset(0);
    }

    writeTo.m_syncArchive.SetID(writeTo.GetComponentID().GetBits());
    writeTo.ResetCache();
    return stream;
}

} // namespace Serialization

namespace GameCore { extern int NUM_YIELD_TYPES; }
namespace GameCore { extern GameCore::YieldTypes YIELD_PRODUCTION; }
namespace GameCore { extern GameCore::YieldTypes YIELD_SCIENCE; }
namespace GameCore { extern GameCore::YieldTypes YIELD_CULTURE; }
namespace GameCore { extern GameCore::YieldTypes YIELD_GOLD; }
namespace GameCore { extern GameCore::YieldTypes YIELD_FOOD; }

namespace GameCore::City {

// Linux XP2 RVA 0x2896bb0
GameCore::FixedPoint ApplyYieldModifiers(
    GameCore::FixedPoint xBuildingYield, GameCore::YieldTypes eYield,
    GameCore::BuildingTypes eBuildingType, const GameCore::City::Buildings& rCityBuildings) {
    xBuildingYield += FixedPoint(rCityBuildings.GetYieldChange(eBuildingType, eYield));
    const int iPlotIndex = rCityBuildings.GetBuildingLocation(eBuildingType);
    const auto* pPlot = Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (pPlot && pPlot->GetFeatureType() != GameCore::FeatureTypes(-1))
        xBuildingYield += FixedPoint(rCityBuildings.GetYieldChangeFromFeature(pPlot->GetFeatureType(), eYield));
    const int iModifier = rCityBuildings.GetYieldModifier(eBuildingType, eYield);
    if (iModifier != 0)
        xBuildingYield = xBuildingYield * FixedPoint(iModifier + 100) / FixedPoint(100);
    xBuildingYield += FixedPoint(rCityBuildings.GetYieldChangeCityStates(eBuildingType, eYield));
    return xBuildingYield;
}

// Linux XP2 RVA 0x2892010
Instance::Instance()
    : m_eOwnerBeforeOccupation(AutoVariableString("m_eOwnerBeforeOccupation"), m_syncArchive),
      m_eLiberator(AutoVariableString("m_eLiberator"), m_syncArchive),
      m_cityAiId(AutoVariableString("m_cityAiId"), m_syncArchive, GameCore::INVALID_ID, false),
      m_iPopulation(AutoVariableString("m_iPopulation"), m_syncArchive),
      m_bCapital(AutoVariableString("m_bCapital"), m_syncArchive, false, false),
      m_bOriginalCapital(AutoVariableString("m_bOriginalCapital"), m_syncArchive, false, false),
      m_bTransferring(AutoVariableString("m_bTransferring"), m_syncArchive, false, false),
      m_eLastTransferType(AutoVariableString("m_eLastTransferType"), m_syncArchive, GameCore::CityTransferTypes(0), false),
      m_eJustConqueredFrom(AutoVariableString("m_eJustConqueredFrom"), m_syncArchive, GameCore::PlayerTypes(-1), false),
      m_eJustRebelledFrom(AutoVariableString("m_eJustRebelledFrom"), m_syncArchive, GameCore::PlayerTypes(-1), false),
      m_iLastBarbarianInvasionTurn(AutoVariableString("m_iLastBarbarianInvasionTurn"), m_syncArchive, -1, false),
      m_bOccupied(AutoVariableString("m_bOccupied"), m_syncArchive, false, false),
      m_iLastWarmongerPenalty(AutoVariableString("m_iLastWarmongerPenalty"), m_syncArchive),
      m_iProductionUnitChanges(AutoVariableString("m_iProductionUnitChanges"), m_syncArchive, 0, false),
      m_iProductionBuildingChanges(AutoVariableString("m_iProductionBuildingChanges"), m_syncArchive, 0, false),
      m_iProductionDistrictChanges(AutoVariableString("m_iProductionDistrictChanges"), m_syncArchive, 0, false),
      m_iWonderEnvoy(AutoVariableString("m_iWonderEnvoy"), m_syncArchive, 0, false),
      m_aYieldModifiers(AutoVariableString("m_aYieldModifiers"), m_syncArchive),
      m_aFollowerYieldModifiers(AutoVariableString("m_aFollowerYieldModifiers"), m_syncArchive),
      m_aYieldModifiersPerGovernorTitle(AutoVariableString("m_aYieldModifiersPerGovernorTitle"), m_syncArchive),
      m_aYieldChanges(AutoVariableString("m_aYieldChanges"), m_syncArchive),
      m_aYieldPerDistrict(AutoVariableString("m_aYieldPerDistrict"), m_syncArchive),
      m_aYieldPerUnitComplete(AutoVariableString("m_aYieldPerUnitComplete"), m_syncArchive),
      m_aYieldPerBuildingComplete(AutoVariableString("m_aYieldPerBuildingComplete"), m_syncArchive),
      m_aYieldPerWonderComplete(AutoVariableString("m_aYieldPerWonderComplete"), m_syncArchive),
      m_aYieldModifierFromFaithCity(AutoVariableString("m_aYieldModifierFromFaithCity"), m_syncArchive),
      m_aYieldPerTerrainClassCities(AutoVariableString("m_aYieldPerTerrainClassCities"), m_syncArchive),
      m_aExtraYieldPerPopulation(AutoVariableString("m_aExtraYieldPerPopulation"), m_syncArchive),
      m_aAllowIncomingRegionalStackingCounts(AutoVariableString("m_aAllowIncomingRegionalStackingCounts"), m_syncArchive),
      m_aProjectYield(AutoVariableString("m_aProjectYield"), m_syncArchive),
      m_aCityHappinessModifierList(AutoVariableString("m_aCityHappinessModifierList"), m_syncArchive),
      m_aCityTerrainModifierList(AutoVariableString("m_aCityTerrainModifierList"), m_syncArchive),
      m_aCityImprovementValidTerrainList(AutoVariableString("m_aCityImprovementValidTerrainList"), m_syncArchive),
      m_aCityYieldPerTerrainClassCitiesImprovementList(AutoVariableString("m_aCityYieldPerTerrainClassCitiesImprovementList"), m_syncArchive),
      m_uiProjectYieldProjectHash(AutoVariableString("m_uiProjectYieldProjectHash"), m_syncArchive),
      m_iHousingPerDistrict(AutoVariableString("m_iHousingPerDistrict"), m_syncArchive),
      m_aDynamicBonuses(AutoVariableString("m_aDynamicBonuses"), m_syncArchive),
      m_aYieldPerTerrainType(AutoVariableString("m_aYieldPerTerrainType"), m_syncArchive),
      m_iMaxUnitLevel(AutoVariableString("m_iMaxUnitLevel"), m_syncArchive),
      m_xUnitExperienceModifier(AutoVariableString("m_xUnitExperienceModifier"), m_syncArchive),
      m_szName(AutoVariableString("m_szName"), m_syncArchive),
      m_kGold(AutoVariableString("m_kGold"), m_syncArchive),
      m_kGrowth(AutoVariableString("m_kGrowth"), m_syncArchive),
      m_kCombat(AutoVariableString("m_kCombat"), m_syncArchive),
      m_kReligion(AutoVariableString("m_kReligion"), m_syncArchive),
      m_kDistricts(AutoVariableString("m_kDistricts"), m_syncArchive),
      m_kCulture(AutoVariableString("m_kCulture"), m_syncArchive),
      m_kCitizens(AutoVariableString("m_kCitizens"), m_syncArchive),
      m_kBuildings(AutoVariableString("m_kBuildings"), m_syncArchive),
      m_kResources(AutoVariableString("m_kResources"), m_syncArchive),
      m_kTrade(AutoVariableString("m_kTrade"), m_syncArchive),
      m_kBuildQueue(AutoVariableString("m_kBuildQueue"), m_syncArchive),
      m_aiController(AutoVariableString("m_aiController"), m_syncArchive, GameCore::IDType(-1), false),
      m_iTurnCityFounded(AutoVariableString("m_iTurnCityFounded"), m_syncArchive),
      m_iAttacksPerTurn(AutoVariableString("m_iAttacksPerTurn"), m_syncArchive),
      m_iGreatPersonPointBonusPercent(AutoVariableString("m_iGreatPersonPointBonusPercent"), m_syncArchive),
      m_bSettlerConsumePop(AutoVariableString("m_bSettlerConsumePop"), m_syncArchive),
      m_aYieldPerFlood(AutoVariableString("m_aYieldPerFlood"), m_syncArchive),
      m_aAllowedImprovements(AutoVariableString("m_aAllowedImprovements"), m_syncArchive),
      m_aPopulationChangeOnCreation(AutoVariableString("m_aPopulationChangeOnCreation"), m_syncArchive),
      m_aYieldChangeBonusWithPowerModifier(AutoVariableString("m_aYieldChangeBonusWithPowerModifier"), m_syncArchive),
      m_iEspionageDefenseBonus(AutoVariableString("m_iEspionageDefenseBonus"), m_syncArchive),
      m_bProjectProduction(AutoVariableString("m_bProjectProduction"), m_syncArchive),
      m_iPreventBypassOuterDefenses(AutoVariableString("m_iPreventBypassOuterDefenses"), m_syncArchive),
      m_iPreventMeleeAttackOuterDefenses(AutoVariableString("m_iPreventMeleeAttackOuterDefenses"), m_syncArchive),
      m_kPower(AutoVariableString("m_kPower"), m_syncArchive),
      m_pCityBuildAI(nullptr) {
    m_kDistricts.edit().Initialize(this);
    m_kGold.edit().Initialize(this);
    m_kGrowth.edit().Initialize(this);
    m_kTurnManager.Initialize(this);
    m_kEventManager.Initialize(this);
    m_kCombat.edit().Initialize(this);
    m_kTrade.edit().Initialize(this);
    m_kCitizens.edit().Initialize(this);
    m_kCulture.edit().Initialize(this);
    m_kResources.edit().Initialize(this);
    m_kBuildQueue.edit().Initialize(this, GameCore::YIELD_PRODUCTION);
    m_kBuildings.edit().Initialize(this);
    m_kReligion.edit().Initialize(this);
    m_kCulturalIdentity.Initialize(this);
    m_kPower.edit().Initialize(this);
    SubscribeToSignals();
    m_syncArchive.getHeader().SetPriority(2);
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x2893ac0
Instance::~Instance() {
    UnsubscribeFromSignals();
    m_kResources.edit().Uninitialize();
    m_kEventManager.Uninitialize();
    m_kReligion.edit().Uninitialize();
    SetModifierObject(GameEffects::ModifierObjectReference());
    GameCore::Game::Instance* pkGame = Context::Globals::GetGame();
    GameEffects::Instance* gameEffects = pkGame->GetGameEffects();
    if (gameEffects) {
        GameEffects::Validation validation(*gameEffects);
        validation.Check_NoCityReferences(this);
    }
    Context::Globals::GetPlayer(m_eOwner.get()).GetCityManager().Destroy(m_pCityBuildAI);
}

// Linux XP2 RVA 0x2894370
bool Instance::IsKindOf(uint uiType) const {
    return uiType == 0;
}

// Linux XP2 RVA 0x2894380
bool Instance::IsFinalKindOf(uint uiType) const {
    return uiType == 0;
}

// Linux XP2 RVA 0x28939b0
void Instance::SubscribeToSignals() {
    GameCore::Game::Instance* pkGame = Context::Globals::GetGame();
    if (!pkGame) return;
    GameCore::Game::Signals& kSignals = pkGame->GetSignals();
    m_kOnPlayerGaveInfluenceTokenHandle = kSignals.OnPlayerGaveInfluenceToken.Subscribe(
        [this](GameCore::Player::Instance* pkFrom, GameCore::Player::Instance* pkTo, int iTokens,
               GameCore::PlayerTypes, bool) {
            if (!pkFrom || !pkTo || pkTo->GetID() != GetOwner()) return;
            EditCulture().OnPlayerGaveInfluenceToken(pkFrom->GetID(), iTokens);
            EditReligion().OnPlayerGaveInfluenceToken(pkFrom->GetID(), iTokens);
        });
    m_kOnGreatPersonActivatedHandle = kSignals.OnGreatPersonActivated.Subscribe(
        [this](GameCore::Unit::Instance* pkUnit, GameCore::GreatPersonIndividualTypes eGreatPerson) {
            if (!pkUnit || pkUnit->GetOwner() != GetOwner()) return;
            EditCulture().OnGreatPersonExpended(pkUnit, eGreatPerson);
        });
}

// Linux XP2 RVA 0x2894b30
const char * Instance::GetName() const {
    return m_szName.get().c_str();
}

// Linux XP2 RVA 0x2894b50
void Instance::SetName(const char* pszName) {
    const bool bNameChanged = m_szName.get().GetLength() != 0 && m_szName.get() != pszName;
    {
        String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> kName(pszName);
        m_szName = std::move(kName);
    }
    if (bNameChanged) Context::Globals::GetGame()->GetSignals().OnCityRenamed.Dispatch(*this);
    if (GetLocation().IsValid())
        Reporting::Event::Send(0xd4820ab3, GetComponentID());
}

// Linux XP2 RVA 0x2898eb0
void Instance::AddCityAllowedImprovement(GameCore::ImprovementTypes eImprovement) {
    m_aAllowedImprovements.edit().push_back(eImprovement);
}

// Linux XP2 RVA 0x2898710
const GameCore::District::Instance & Instance::GetDistrict() const {
    return *m_kDistricts.get().GetDistrictAt(m_kLocation.get());
}

// Linux XP2 RVA 0x2898730
GameCore::District::Instance & Instance::EditDistrict() {
    return *m_kDistricts.edit().EditDistrictAt(m_kLocation.get());
}

// Linux XP2 RVA 0x2899300
GameEffects::ModifierObjectReference Instance::GetModifierObject() const {
    return m_ModifierObject;
}

// Linux XP2 RVA 0x28992e0
bool Instance::IsCityState() const {
    return Context::Globals::GetPlayer(m_eOwner.get()).GetLevel() ==
           CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE;
}

// Linux XP2 RVA 0x2891fc0
void Instance::ResetCache() {
    m_aCachedYields.assign(Definitions::GetYieldDefinitions().GetCount(), CachedValue<FixedPoint>());
}

// Linux XP2 RVA 0x2894950
void Instance::OnGameStateLocked(bool bState) {
    if (bState) for (auto& value : m_aCachedYields) value.Reset();
}

// Linux XP2 RVA 0x2894ea0
GameAttribute Instance::CalculateYield(GameCore::YieldTypes eYield, bool bIncludeSteps) const {
    return CalculateYield(eYield, m_kBuildQueue.get().GetCurrentProductionKind(), bIncludeSteps);
}

// Linux XP2 RVA 0x2894ee0
GameAttribute Instance::CalculateYield(GameCore::YieldTypes eYield,
    GameCore::City::ProductionKind eProductionKind, bool bIncludeSteps) const {
    GameAttribute attr(bIncludeSteps, FixedPoint(0), FixedPoint(0));
    attr.Modifier().SetMinValue(FixedPoint(-100));
    attr.Base().ReserveSteps(16);
    attr.Modifier().ReserveSteps(8);

    attr.Base().AddStep(GetYieldFromTiles(eYield), "LOC_CITY_YIELD_FROM_TILES_SUMMARY_TOOLTIP");
    attr.Base().AddStep(CalculateYieldFromBuildings(eYield, bIncludeSteps),
        "LOC_CITY_YIELD_FROM_BUILDINGS_SUMMARY_TOOLTIP");
    attr.Base().AddStep(GetYieldFromPopulation(eYield), "LOC_CITY_YIELD_FROM_POPULATION_TOOLTIP");
    attr.Base().AddStep(CalculateYieldFromDistricts(eYield, bIncludeSteps),
        "LOC_CITY_YIELD_FROM_DISTRICTS_SUMMARY_TOOLTIP");
    attr.Base().AddStep(GetYieldFromOutgoingTradeRoutes(eYield),
        "LOC_CITY_YIELD_FROM_OUTGOING_TRADE_ROUTES_TOOLTIP");
    attr.Base().AddStep(GetYieldFromIncomingTradeRoutes(eYield),
        "LOC_CITY_YIELD_FROM_INCOMING_TRADE_ROUTES_TOOLTIP");
    attr.Base().AddStep(GetYieldFromMajorTradePartners(eYield),
        "LOC_CITY_YIELD_FROM_MAJOR_TRADE_PARTNERS_TOOLTIP");
    attr.Base().AddStep(GetTrade().GetYieldFromForeignRoutesPassingThrough(eYield),
        "LOC_CITY_YIELD_FROM_PASSING_TRADE_ROUTES_TOOLTIP");
    attr.Base().AddStep(FixedPoint(GetBuildings().GetYieldFromGreatWorks(eYield)),
        "LOC_CITY_YIELD_FROM_GREATWORKS_TOOLTIP");
    attr.Base().AddStep(FixedPoint(GetResources().GetCalculatedResourceYieldByCount(eYield)),
        "LOC_CITY_YIELD_FROM_RESOURCES_TOOLTIP");
    attr.Base().AddStep(FixedPoint(GetResources().GetCalculatedYieldByNumberOfResources(eYield)),
        "LOC_CITY_YIELD_FROM_RESOURCES_TOOLTIP");
    attr.Base().AddStep(FixedPoint(CalculateYieldPerTerrainType(eYield)),
        "LOC_CITY_YIELD_FROM_TERRAIN_TOOLTIP");
    attr.Base().AddStep(FixedPoint(m_aYieldChanges.get()[int(eYield)]),
        "LOC_CITY_YIELD_FROM_GAMEEFFECTS_TOOLTIP");

    const FixedPoint xProjectYield = m_aProjectYield.get()[int(eYield)];
    if (xProjectYield > FixedPoint(0)) {
        const auto* pkProjectInfo = Definitions::GetProjectDefinitions().Find(
            m_uiProjectYieldProjectHash.get());
        if (pkProjectInfo)
            attr.Base().AddStep(xProjectYield, "LOC_CITY_YIELD_FROM_PROJECT_TOOLTIP", pkProjectInfo->GetName());
        else
            attr.Base().AddStep(xProjectYield, "LOC_CITY_YIELD_FROM_PROJECT_TOOLTIP", "LOC_PROJECT_NAME");
    }

    FixedPoint xYieldOffsetFromFaith = Rules::Economic::Get().GetYieldOffsetFromFaith(eYield, *this);
    if (xYieldOffsetFromFaith > FixedPoint(0))
        attr.Base().AddStep(xYieldOffsetFromFaith, "LOC_CITY_YIELD_FROM_FAITH");

    AddProductionSpecificYield(attr, eYield, eProductionKind);
    if (eYield == YIELD_GOLD)
        attr.Base().AddStep(GetGold().GetGoldFromCitizens(), "LOC_CITY_GOLD_FROM_POPULATION");

    const GameCore::ReligionTypes eMajorityReligion = GetReligion().GetMajorityReligion();
    if (eMajorityReligion > GameCore::ReligionTypes::RELIGION_PANTHEON) {
        const GameCore::Game::ReligionData* pkReligion = GameCore::Game::Religion::Get().GetReligion(eMajorityReligion);
        if (pkReligion) {
            const GameCore::PlayerTypes eOwner = GetOwner();
            const GameCore::PlayerTypes eFounder = pkReligion->m_eFounder;
            const GameCore::Player::Instance* pkFoundingPlayer =
                GameCore::Player::Manager::Get().GetValidPlayer(eFounder);
            if (pkFoundingPlayer) {
                const GameCore::Player::Religion& kFoundingPlayerReligion = pkFoundingPlayer->GetReligion();
                const GameCore::City::Buildings& thisCityBuildings = GetBuildings();
                const GameCore::BuildingTypes eBuilding = kFoundingPlayerReligion.GetWorshipBuilding();
                if (eBuilding != GameCore::BuildingTypes(-1) && thisCityBuildings.HasBuilding(eBuilding)) {
                    const FixedPoint fromReligiousBuildings(
                        kFoundingPlayerReligion.GetReligiousBuildingYieldMultiplier(eYield, eOwner == eFounder));
                    attr.Modifier().AddStep(fromReligiousBuildings,
                        "LOC_CITY_YIELD_FROM_RELIGIOUS_BUILDINGS_TOOLTIP");
                }
            }
        }
    }

    int iFollowerModifier = m_aFollowerYieldModifiers.get()[int(eYield)];
    if (iFollowerModifier != 0) {
        int iNumFollowers = GetReligion().GetNumFollowers(eMajorityReligion);
        FixedPoint value(iNumFollowers * iFollowerModifier);
        attr.Modifier().AddStep(value, "LOC_CITY_YIELD_FROM_RELIGIOUS_FOLLOWERS_TOOLTIP", iNumFollowers);
    }

    const FixedPoint xPerGovernorTitleModifier = GetYieldModifierPerGovernorTitle(eYield);
    if (xPerGovernorTitleModifier != FixedPoint(0)) {
        const GameCore::Player::Governors& kPlayerGovernors =
            GameCore::Player::Governors::Get(GetOwner());
        const GameCore::Governor::Instance* const pkGovernor =
            kPlayerGovernors.GetAssignedGovernor(GetComponentID());
        if (pkGovernor && pkGovernor->IsEstablished()) {
            int iNumTitles = pkGovernor->GetNumTitles();
            FixedPoint value = xPerGovernorTitleModifier * FixedPoint(iNumTitles);
            attr.Modifier().AddStep(value,
                "LOC_CITY_YIELD_MODIFIER_PER_GOVERNOR_TITLE_TOOLTIP", iNumTitles);
        }
    }

    FixedPoint xGameEffectModifier(m_aYieldModifiers.get()[int(eYield)]);
    xGameEffectModifier += FixedPoint(Context::Globals::GetPlayer(GetOwner()).GetDiplomacy()
        .GetCurrentDiplomaticYieldModifier(eYield));
    attr.Modifier().AddStep(xGameEffectModifier, "LOC_CITY_YIELD_FROM_MODIFIER_GAMEEFFECTS_TOOLTIP");

    FixedPoint xPowerModifier = Rules::Economic::Get().GetPowerYieldModifier(eYield, *this);
    attr.Modifier().AddStep(xPowerModifier, "LOC_CITY_YIELD_FROM_POWER");
    if (eYield != YIELD_FOOD) {
        FixedPoint xMod = Rules::Economic::Get().GetHappinessNonFoodYieldModifier(
            *this, GetGrowth().GetHappiness(), eYield);
        attr.Modifier().AddStep(xMod, "LOC_CITY_YIELD_FROM_HAPPINESS_TOOLTIP");

        const GameCore::LoyaltyLevels eLoyaltyLevel = GetCulturalIdentity().GetLoyaltyLevel();
        if (eLoyaltyLevel != GameCore::LoyaltyLevels(-1)) {
            const auto& kLoyaltyLevels = Definitions::GetLoyaltyLevelDefinitions();
            FixedPoint xMod(kLoyaltyLevels.At(unsigned(eLoyaltyLevel))->GetYieldChange());
            if (xMod != FixedPoint(0)) {
                const FixedPoint xLoyaltyMod(int(xMod.AsFloat() * 100.0));
                attr.Modifier().AddStep(xLoyaltyMod, "LOC_CITY_YIELD_FROM_LOYALTY_TOOLTIP",
                    kLoyaltyLevels.At(unsigned(eLoyaltyLevel))->GetName());
            }
        }
    }

    attr.Base().ShrinkToFit();
    attr.Modifier().ShrinkToFit();
    return attr;
}

// Linux XP2 RVA 0x2896290
GameCore::FixedPoint Instance::GetYieldFromOutgoingTradeRoutes(GameCore::YieldTypes eYield) const {
    return GameCore::Trade::Manager::Get().CalculateYieldFromOutgoingRoutes(GetComponentID(), eYield);
}

// Linux XP2 RVA 0x2897370
GameCore::FixedPoint Instance::GetYield(GameCore::YieldTypes eYield, GameCore::City::ProductionKind eProductionType) const {
    return CalculateYield(eYield, eProductionType, false).Value();
}

// Linux XP2 RVA 0x28973c0
GameCore::FixedPoint Instance::GetYieldFromBuildings(GameCore::YieldTypes eYield) const {
    return CalculateYieldFromBuildings(eYield, false).Value();
}

// Linux XP2 RVA 0x2895b60
TrackedValue Instance::CalculateYieldFromBuildings(GameCore::YieldTypes eYield, bool bIncludeSteps) const {
    TrackedValue value(bIncludeSteps, FixedPoint(0));
    const auto& rBuildingTypes = Definitions::GetBuildingDefinitions();
    const uint uiNumBuildingTypes = rBuildingTypes.GetCount();
    for (uint uiBuildingType = 0; uiBuildingType < uiNumBuildingTypes; ++uiBuildingType) {
        const GameCore::BuildingTypes eBuildingType = GameCore::BuildingTypes(uiBuildingType);
        const GameCore::Definition::Building* pkBuildingType = Definitions::GetBuildingDefinitions().At(uiBuildingType);
        if (!pkBuildingType) return TrackedValue(bIncludeSteps, FixedPoint(0));
        FixedPoint xYield(0);
        const int iRange = pkBuildingType->GetRegionalRange();
        if (iRange > 0) {
            // Linux XP2 RVA 0x2896d00
            const auto findBestRegionalYield = [this, eYield](
                GameCore::BuildingTypes eBuildingInCategory,
                FixedPoint& xTotalYieldFromRegional) -> FixedPoint {
                FixedPoint xBestYieldFromRegional(0);
                xTotalYieldFromRegional = 0;
                const GameCore::PlotCoord& cityLocation = m_kLocation.get();
                const auto& cities = Context::Globals::GetPlayer(GetOwner()).GetCities();
                for (const GameCore::City::Instance& rCity : cities) {
                    const GameCore::City::Buildings& rCityBuildings = rCity.GetBuildings();
                    if (!rCityBuildings.HasBuilding(eBuildingInCategory) ||
                        rCityBuildings.IsPillaged(eBuildingInCategory)) continue;
                    const int iPlotIndex = rCityBuildings.GetBuildingLocation(eBuildingInCategory);
                    const GameCore::Map::Plot::Instance* pkPlot =
                        Context::Globals::GetMap()->GetPlot(iPlotIndex);
                    const GameCore::District::Instance* pkPlotDistrict =
                        GameCore::City::CManager::GetDistrict(pkPlot->GetCityAttributes().GetDistrict());
                    const GameCore::Definition::Building* const pkBuildingInSameCategoryInfo =
                        Definitions::GetBuildingDefinitions().Find(unsigned(eBuildingInCategory));
                    if (!pkBuildingInSameCategoryInfo) continue;
                    const int iBuildingInSameCategoryRange = pkBuildingInSameCategoryInfo->GetRegionalRange();
                    const int iExtraRegionalRange = pkPlotDistrict ? pkPlotDistrict->GetExtraRegionalRange() : 0;
                    if (Context::Globals::GetMap()->GetPlotDistance(cityLocation, pkPlot->GetLocation()) >
                        iBuildingInSameCategoryRange + iExtraRegionalRange) continue;

                    const GameCore::YieldTypes eYieldFromCapture = eYield;
                    const bool bPowered = rCity.GetPower().IsFullyPowered();
                    FixedPoint xYieldFromRegional = GameCore::City::CalculateYieldFromBuildingType(
                        pkBuildingInSameCategoryInfo, eYieldFromCapture, bPowered,
                        GetYieldChangesBonusWithPowerModifier(eYield));
                    if (&rCity == this) {
                        xYieldFromRegional = GameCore::City::ApplyYieldModifiers(xYieldFromRegional,
                            eYield, eBuildingInCategory, m_kBuildings.get());
                    }
                    if (pkPlotDistrict)
                        xYieldFromRegional += FixedPoint(pkPlotDistrict->GetExtraRegionalYield(eYield));
                    xTotalYieldFromRegional += xYieldFromRegional;
                    if (xYieldFromRegional > xBestYieldFromRegional)
                        xBestYieldFromRegional = xYieldFromRegional;
                }
                return xBestYieldFromRegional;
            };
            GameCore::BuildingTypes eBestBuildingInCategory = eBuildingType;
            FixedPoint xTotalYieldFromRegional(0);
            FixedPoint xBestYieldInCategory =
                findBestRegionalYield(eBuildingType, xTotalYieldFromRegional);
            if (IsAllowIncomingRegionalStacking(eYield)) {
                xBestYieldInCategory = xTotalYieldFromRegional;
            } else {
                for (const auto* const pkMutuallyExclusiveInfo : pkBuildingType->GetMutuallyExclusiveBuildingReference()) {
                    if (!pkMutuallyExclusiveInfo ||
                        !pkMutuallyExclusiveInfo->GetMutuallyExclusiveBuildingReference()) continue;
                    GameCore::BuildingTypes eBuildingInCategory = GameCore::BuildingTypes(
                        pkMutuallyExclusiveInfo->GetMutuallyExclusiveBuildingReference()->GetCollectionIndex());
                    if (eBuildingInCategory == eBuildingType || eBuildingInCategory == GameCore::BuildingTypes(-1))
                        continue;
                    FixedPoint xYieldInCategory =
                        findBestRegionalYield(eBuildingInCategory, xTotalYieldFromRegional);
                    if (xYieldInCategory > xBestYieldInCategory) {
                        eBestBuildingInCategory = eBuildingInCategory;
                        xBestYieldInCategory = xYieldInCategory;
                    } else if (xYieldInCategory == xBestYieldInCategory) {
                        const auto* const pkBuildingInCategoryInfo =
                            Definitions::GetBuildingDefinitions().Find(unsigned(eBuildingInCategory));
                        const auto* const pkBestBuildingInCategoryInfo =
                            Definitions::GetBuildingDefinitions().Find(unsigned(eBestBuildingInCategory));
                        if (pkBuildingInCategoryInfo && pkBestBuildingInCategoryInfo) {
                            if (pkBuildingInCategoryInfo->GetCost() > pkBestBuildingInCategoryInfo->GetCost()) {
                                eBestBuildingInCategory = eBuildingInCategory;
                                xBestYieldInCategory = xYieldInCategory;
                            } else if (pkBuildingInCategoryInfo->GetCost() == pkBestBuildingInCategoryInfo->GetCost()) {
                                if (pkBuildingInCategoryInfo->GetCollectionIndex() >
                                    pkBestBuildingInCategoryInfo->GetCollectionIndex()) {
                                    eBestBuildingInCategory = eBuildingInCategory;
                                    xBestYieldInCategory = xYieldInCategory;
                                }
                            }
                        }
                    }
                }
            }
            if (eBestBuildingInCategory == eBuildingType) xYield += xBestYieldInCategory;
        } else {
            xYield = CalculateYieldFromOwnedBuilding(eBuildingType, eYield);
        }
        if (xYield != FixedPoint(0))
            value.AddStep(xYield, "LOC_CITY_YIELD_FROM_BUILDINGS_TOOLTIP", rBuildingTypes.At(uiBuildingType)->GetName());
    }
    value.ShrinkToFit();
    return value;
}

// Linux XP2 RVA 0x2895950
GameCore::FixedPoint Instance::GetYieldFromTiles(GameCore::YieldTypes eYield) const {
    FixedPoint value(0);
    const int iNumPlotsAroundCity = CityHexspace::GetNumPlots();
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        const GameCore::Map::Plot::Instance* pPlot = CityHexspace::GetPlotFromCityIndex(this, iI);
        if (!pPlot) continue;
        const int iNumWorkers = m_kCitizens.get().GetPlotWorkers(pPlot);
        if (iNumWorkers > 0)
            value += FixedPoint(iNumWorkers * pPlot->GetYield(eYield, m_eOwner.get(), false));
    }
    if (IsCapital()) {
        const auto& yieldDefinitions = Definitions::GetImprovement_YieldsOutsideTerritoryDefinitions();
        auto it = yieldDefinitions.begin();
        const auto end = yieldDefinitions.end();
        for (; it != end; ++it) {
            const auto* pImproveDef = Definitions::GetImprovementDefinitions().Find((*it)->GetImprovementTypeHash());
            if (!pImproveDef) continue;
            const auto& improvements = Context::Globals::GetPlayer(GetOwner()).GetImprovements();
            const auto& improvementPlots = improvements.GetImprovementPlots();
            auto plotIt = improvementPlots.begin();
            const auto plotEnd = improvementPlots.end();
            for (; plotIt != plotEnd; ++plotIt) {
                const auto* pPlot = Context::Globals::GetMap()->GetPlot(*plotIt);
                if (!pPlot || pPlot->GetImprovementType() == GameCore::ImprovementTypes(-1) ||
                    pPlot->GetImprovementType() !=
                        GameCore::ImprovementTypes(pImproveDef->GetCollectionIndex())) continue;
                value += FixedPoint(pPlot->GetYield(eYield, m_eOwner.get(), false));
            }
        }
    }
    return value;
}

// Linux XP2 RVA 0x2895f50
GameCore::FixedPoint Instance::GetYieldFromPopulation(GameCore::YieldTypes eYield) const {
    FixedPoint xPopulationYield(0);
    if (eYield == YIELD_SCIENCE) {
        xPopulationYield += FixedPoint(GetPopulation());
        xPopulationYield = xPopulationYield *
            FixedPoint(Context::Globals::GetParameters()->SCIENCE_PERCENTAGE_YIELD_PER_POP()) / FixedPoint(100);
    } else if (eYield == YIELD_CULTURE) {
        xPopulationYield += FixedPoint(GetPopulation());
        xPopulationYield = xPopulationYield *
            FixedPoint(Context::Globals::GetParameters()->CULTURE_PERCENTAGE_YIELD_PER_POP()) / FixedPoint(100);
    } else if (eYield == YIELD_GOLD) {
        const int iUnassignedCitizens = GetCitizens().GetNumUnassignedCitizens();
        if (iUnassignedCitizens > 0) {
            xPopulationYield += FixedPoint(iUnassignedCitizens);
            xPopulationYield = xPopulationYield *
                FixedPoint(Context::Globals::GetParameters()->GOLD_PERCENTAGE_YIELD_PER_UNASSIGNED_POP()) /
                FixedPoint(100);
        }
    }
    xPopulationYield += GetExtraYieldPerPopulation(eYield) * FixedPoint(GetPopulation());
    return xPopulationYield;
}

// Linux XP2 RVA 0x2896100
TrackedValue Instance::CalculateYieldFromDistricts(GameCore::YieldTypes eYield, bool bIncludeSteps) const {
    TrackedValue tv(bIncludeSteps, FixedPoint(0));
    auto&& r_ = m_kDistricts.get();
    auto it = r_.Begin();
    while (it != r_.End()) {
        const GameCore::District::Instance* pkDistrict = r_.Find(*it);
        if (pkDistrict && pkDistrict->IsComplete()) {
            const int iYield = pkDistrict->GetYield(eYield);
            tv.AddStep(FixedPoint(iYield), "LOC_CITY_YIELD_FROM_DISTRICTS_TOOLTIP", pkDistrict->GetName());
        }
        ++it;
    }
    if (m_aYieldPerDistrict.get()[int(eYield)] > 0) {
        int numDistricts = GetDistricts().GetNumDistricts(true, true, false, true, true);
        FixedPoint fromNumDistricts(m_aYieldPerDistrict.get()[int(eYield)] * numDistricts);
        tv.AddStep(fromNumDistricts, "LOC_CITY_YIELD_FROM_NUM_DISTRICTS_TOOLTIP", numDistricts);
    }
    tv.ShrinkToFit();
    return tv;
}

// Linux XP2 RVA 0x28963f0
int Instance::CalculateYieldPerTerrainType(GameCore::YieldTypes eYield) const {
    auto it = m_aYieldPerTerrainType.get().begin();
    int iReturn = 0;
    for (; it != m_aYieldPerTerrainType.get().end(); ++it) {
        if (it->m_eYieldType != eYield) continue;
        const GameCore::TerrainTypes eTerrainType = it->m_eTerrainType;
        const FixedPoint xMultiplier = it->m_xAmount;
        int iTerrainAmount = 0;
        const int iNumPlotsAroundCity = CityHexspace::GetNumPlots();
        for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
            const GameCore::Map::Plot::Instance* pPlot = CityHexspace::GetPlotFromCityIndex(this, iI);
            if (!pPlot) continue;
            const GameCore::City::Instance* pWorkingCity =
                Context::Globals::GetMap()->GetCityPlots().GetWorkingCity(pPlot->GetLocation());
            if (!pWorkingCity || pWorkingCity->GetID() != GetID()) continue;
            const GameCore::TerrainTypes eTerrain = pPlot->GetTerrainType();
            if (eTerrain != GameCore::TerrainTypes(-1) && eTerrain == eTerrainType) ++iTerrainAmount;
        }
        iReturn += (FixedPoint(iTerrainAmount) * xMultiplier).Floor();
    }
    return iReturn;
}

// Linux XP2 RVA 0x2897410
GameCore::FixedPoint Instance::GetYieldFromDistricts(GameCore::YieldTypes eYield) const {
    return CalculateYieldFromDistricts(eYield, false).Value();
}

// Linux XP2 RVA 0x2898d10
void Instance::AddYieldPerTerrainType(GameCore::TerrainTypes eTerrain, GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    YieldPerTerrainType value;
    value.m_eTerrainType = eTerrain;
    value.m_eYieldType = eYield;
    value.m_xAmount = xValue;
    m_aYieldPerTerrainType.edit().push_back(value);
}

// Linux XP2 RVA 0x28949a0
void Instance::SetComponentID(GameCore::PlayerTypes eOwner, GameCore::IDType id) {
    m_id = id;
    m_eOwner = eOwner;
    m_syncArchive.SetID(GetComponentID().GetBits());
}

// Linux XP2 RVA 0x2894a10
bool Instance::IsOccupied(bool ignoreNoPenalty) const {
    if (!ignoreNoPenalty && Context::Globals::GetPlayer(GetOwner()).GetDiplomacy().IsNoOccupationPenalties())
        return false;
    return m_bOccupied.get();
}

// Linux XP2 RVA 0x2894a50
void Instance::SetOccupied(bool bNewValue) {
    const bool old = IsOccupied(true);
    m_bOccupied = bNewValue;
    if (old != m_bOccupied.get()) Reporting::Event::Send(0xde2d2813, GetComponentID());
}

// Linux XP2 RVA 0x2896330
GameCore::FixedPoint Instance::GetYieldFromMajorTradePartners(GameCore::YieldTypes eYield) const {
    FixedPoint total(0);
    const auto rate = GetTrade().GetYieldPerMajorTradePartner(eYield);
    if (rate > FixedPoint(0))
        total += rate * FixedPoint(GameCore::Trade::Manager::Get().CountOutgoingMajorTradingPartners(GetComponentID()));
    return total;
}

// Linux XP2 RVA 0x2896ff0
bool Instance::IsAllowIncomingRegionalStacking(GameCore::YieldTypes eYield) const {
    return eYield != YieldTypes::NO_YIELD && int(eYield) < NUM_YIELD_TYPES &&
           m_aAllowIncomingRegionalStackingCounts.get()[int(eYield)] > 0;
}

// Linux XP2 RVA 0x2898800
void Instance::ChangeAllowIncomingRegionalStackingCount(GameCore::YieldTypes eYield, int iDelta) {
    if (eYield == YieldTypes::NO_YIELD || int(eYield) >= NUM_YIELD_TYPES) return;
    auto& count = m_aAllowIncomingRegionalStackingCounts.edit()[int(eYield)];
    count = static_cast<int>(unsigned(count) + iDelta);
}

// Linux XP2 RVA 0x28974c0
void Instance::ChangeYieldModifier(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aYieldModifiers.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
    Reporting::Event::Send(0xef1e2348, GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x2897580
void Instance::ChangeFollowerYieldModifier(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aFollowerYieldModifiers.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
    Reporting::Event::Send(0xef1e2348, GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x2897650
void Instance::ChangeYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta) {
    m_aYieldModifiersPerGovernorTitle.edit()[int(eYield)] += xDelta;
    Reporting::Event::Send(0xef1e2348, GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x2897720
void Instance::ChangeYieldChange(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aYieldChanges.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
    Reporting::Event::Send(0xef1e2348, GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x2897cf0
void Instance::AddCityHappinessModifier(GameCore::HappinessTypes eHappiness, GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eGreatPersonClass, int iYieldChange, int iGreatPersonChange) {
    if (iYieldChange > 0 || iGreatPersonChange > 0) {
        HappinessModifiers modifier;
        modifier.m_eHappinessType = eHappiness;
        modifier.m_eYieldType = eYield;
        modifier.m_eGreatPersonClassType = eGreatPersonClass;
        modifier.iYieldAmount = iYieldChange;
        modifier.iGreatPersonAmount = iGreatPersonChange;
        m_aCityHappinessModifierList.edit().push_back(modifier);
    }
}

// Linux XP2 RVA 0x2897d40
void Instance::RemoveCityHappinessModifier(GameCore::HappinessTypes eHappiness, GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eGreatPersonClass, int iYieldChange, int iGreatPersonChange) {
    if (iYieldChange >= 0 && iGreatPersonChange >= 0) return;
    // The first matching key stops the copy of the remaining rows.
    auto previous = m_aCityHappinessModifierList.edit();
    m_aCityHappinessModifierList.edit().clear();
    bool removed = false;
    for (const auto& row : previous) {
        if (removed) continue;
        if (row.m_eHappinessType == eHappiness || row.m_eYieldType == eYield ||
            row.m_eGreatPersonClassType == eGreatPersonClass) {
            removed = true;
            continue;
        }
        if (row.iYieldAmount == iYieldChange || row.iGreatPersonAmount == iGreatPersonChange) continue;
        m_aCityHappinessModifierList.edit().push_back(row);
    }
}

// Linux XP2 RVA 0x2897f90
void Instance::AddCityTerrainModifier(GameCore::TerrainTypes eTerrain, GameCore::ImprovementTypes eAdjacentImprovement, GameCore::YieldTypes eYield, int iYieldChange) {
    if (iYieldChange > 0 && int(eAdjacentImprovement) != -1) {
        TerrainModifiers modifier;
        modifier.m_eTerrainType = eTerrain;
        modifier.m_eYieldType = eYield;
        modifier.m_eAdjacentImprovementType = eAdjacentImprovement;
        modifier.iYieldAmount = iYieldChange;
        m_aCityTerrainModifierList.edit().push_back(modifier);
    }
}

// Linux XP2 RVA 0x2897fd0
void Instance::RemoveCityTerrainModifier(GameCore::TerrainTypes eTerrain, GameCore::ImprovementTypes eAdjacentImprovement, GameCore::YieldTypes eYield, int iYieldChange) {
    if (!(int(eAdjacentImprovement) != -1 && iYieldChange > 0)) return;
    // The first matching key stops the copy of the remaining rows.
    auto previous = m_aCityTerrainModifierList.edit();
    m_aCityTerrainModifierList.edit().clear();
    bool removed = false;
    for (const auto& row : previous) {
        if (removed) continue;
        if (row.m_eTerrainType == eTerrain || row.m_eAdjacentImprovementType == eAdjacentImprovement ||
            row.iYieldAmount == iYieldChange) {
            removed = true;
            continue;
        }
        m_aCityTerrainModifierList.edit().push_back(row);
    }
}

// Linux XP2 RVA 0x28981d0
void Instance::AddCityValidTerrainImprovement(GameCore::ImprovementTypes eImprovement, GameCore::TerrainTypes eTerrain) {
    if (int(eImprovement) != -1 && int(eTerrain) != -1) {
        const ImprovementValidTerrain modifier{eTerrain, eImprovement};
        m_aCityImprovementValidTerrainList.edit().push_back(modifier);
    }
}

// Linux XP2 RVA 0x2898200
void Instance::RemoveCityValidTerrainImprovement(GameCore::ImprovementTypes eImprovement, GameCore::TerrainTypes eTerrain) {
    if (!(int(eImprovement) != -1 && int(eTerrain) != -1)) return;
    // The first matching key stops the copy of the remaining rows.
    auto previous = m_aCityImprovementValidTerrainList.edit();
    m_aCityImprovementValidTerrainList.edit().clear();
    bool removed = false;
    for (const auto& row : previous) {
        if (removed) continue;
        if (row.m_eTerrainType == eTerrain || row.m_eImprovementType == eImprovement) {
            removed = true;
            continue;
        }
        m_aCityImprovementValidTerrainList.edit().push_back(row);
    }
}

// Linux XP2 RVA 0x2898350
void Instance::AddYieldPerTerrainClassCitiesImprovement(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement, int iDelta) {
    if (int(eImprovement) != -1 && int(eYield) != -1) {
        TerrainClassYieldImprovementModifiers modifier;
        modifier.m_eYieldType = eYield;
        modifier.m_eImprovementType = eImprovement;
        modifier.m_iAmount = iDelta;
        m_aCityYieldPerTerrainClassCitiesImprovementList.edit().push_back(modifier);
    }
}

// Linux XP2 RVA 0x2898390
void Instance::RemoveYieldPerTerrainClassCitiesImprovement(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement, int iDelta) {
    if (!(int(eYield) != -1 && int(eImprovement) != -1)) return;
    // The first matching key stops the copy of the remaining rows.
    auto previous = m_aCityYieldPerTerrainClassCitiesImprovementList.edit();
    m_aCityYieldPerTerrainClassCitiesImprovementList.edit().clear();
    bool removed = false;
    for (const auto& row : previous) {
        if (removed) continue;
        if (row.m_eYieldType == eYield || row.m_eImprovementType == eImprovement || row.m_iAmount == iDelta) {
            removed = true;
            continue;
        }
        m_aCityYieldPerTerrainClassCitiesImprovementList.edit().push_back(row);
    }
}

// Linux XP2 RVA 0x2897e70
GameCore::FixedPoint Instance::GetCityHappinessYieldModifier(GameCore::HappinessTypes eHappiness, GameCore::YieldTypes eYield) const {
    FixedPoint total(0);
    for (const auto& row : m_aCityHappinessModifierList.get())
        if (row.m_eHappinessType == eHappiness && row.m_eYieldType == eYield) total += FixedPoint(row.iYieldAmount);
    return total;
}

// Linux XP2 RVA 0x2897f00
GameCore::FixedPoint Instance::GetCityHappinessGreatPersonModifier(GameCore::HappinessTypes eHappiness, GameCore::GreatPersonClassTypes eGreatPerson) const {
    FixedPoint total(0);
    for (const auto& row : m_aCityHappinessModifierList.get())
        if (row.m_eHappinessType == eHappiness && row.m_eGreatPersonClassType == eGreatPerson) total += FixedPoint(row.iGreatPersonAmount);
    return total;
}

// Linux XP2 RVA 0x28980d0
GameCore::FixedPoint Instance::GetCityTerrainAdjacentImprovementModifier(GameCore::TerrainTypes eTerrain, GameCore::ImprovementTypes eAdjacentImprovement, GameCore::YieldTypes eYield) const {
    FixedPoint total(0);
    for (const auto& row : m_aCityTerrainModifierList.get())
        if (row.m_eTerrainType == eTerrain && row.m_eAdjacentImprovementType == eAdjacentImprovement &&
            row.m_eYieldType == eYield) total += FixedPoint(row.iYieldAmount);
    return total;
}

// Linux XP2 RVA 0x2898170
bool Instance::HasCityTerrainAdjacentImprovementModifier(GameCore::TerrainTypes eTerrain, GameCore::YieldTypes eYield) const {
    for (const auto& row : m_aCityTerrainModifierList.get())
        if (row.m_eTerrainType == eTerrain && row.m_eYieldType == eYield) return true;
    return false;
}

// Linux XP2 RVA 0x28982f0
bool Instance::HasCityValidTerrainImprovement(GameCore::ImprovementTypes eImprovement, GameCore::TerrainTypes eTerrain) const {
    for (const auto& row : m_aCityImprovementValidTerrainList.get())
        if (row.m_eTerrainType == eTerrain && row.m_eImprovementType == eImprovement) return true;
    return false;
}

// Linux XP2 RVA 0x2898490
int Instance::GetYieldPerTerrainClassCitiesImprovement(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement) const {
    unsigned total = 0;
    for (const auto& row : m_aCityYieldPerTerrainClassCitiesImprovementList.get())
        if (row.m_eYieldType == eYield && row.m_eImprovementType == eImprovement) total += row.m_iAmount;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2898fb0
bool Instance::GetCityAllowedImprovement(GameCore::ImprovementTypes eImprovement) const {
    auto iter = m_aAllowedImprovements.get().begin();
    while (iter != m_aAllowedImprovements.get().end()) {
        if (*iter == eImprovement) return true;
        ++iter;
    }
    return false;
}

// Linux XP2 RVA 0x2898ed0
void Instance::RemoveCityAllowedImprovement(GameCore::ImprovementTypes eImprovement) {
    ::Types::Vector<ImprovementTypes, ::Types::LinearAlloc::Default<1, 0>> kept;
    bool removed = false;
    auto iter = m_aAllowedImprovements.get().begin();
    while (iter != m_aAllowedImprovements.get().end()) {
        const auto type = *iter;
        if (type == eImprovement && !removed) {
            removed = true;
        } else {
            kept.push_back(type);
        }
        ++iter;
    }
    m_aAllowedImprovements.edit() = kept;
}

// Linux XP2 RVA 0x2898840
void Instance::AddDynamicAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::TerrainTypes eTerrain, GameCore::FeatureTypes eFeature, bool bIsRiver, int iAppeal, bool bAdjacentDistrict, GameCore::YieldTypes eYield, int iTilesRequired, int iValue, GameCore::LocalizationString szString) {
    DynamicAdjacencyBonus bonus;
    bonus.m_eDistrict = eDistrict;
    bonus.m_eTerrainType = eTerrain;
    bonus.m_eFeatureType = eFeature;
    bonus.m_eImprovementType = ImprovementTypes(-1);
    bonus.m_bRiver = bIsRiver;
    bonus.m_iAppeal = iAppeal;
    bonus.m_bAdjacentDistrict = bAdjacentDistrict;
    bonus.m_eYield = eYield;
    bonus.m_iTilesRequired = iTilesRequired;
    bonus.m_iAmount = iValue;
    bonus.m_szDescription = szString;
    m_aDynamicBonuses.edit().push_back(bonus);
}

// Linux XP2 RVA 0x2898a90
void Instance::AddImprovementAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, int iTilesRequired, int iValue, GameCore::LocalizationString szString) {
    DynamicAdjacencyBonus bonus;
    bonus.m_eDistrict = eDistrict;
    bonus.m_eTerrainType = TerrainTypes(-1);
    bonus.m_eFeatureType = FeatureTypes(-1);
    bonus.m_eImprovementType = eImprovement;
    bonus.m_iAppeal = -1;
    bonus.m_eYield = eYield;
    bonus.m_iTilesRequired = iTilesRequired;
    bonus.m_bRiver = false;
    bonus.m_bAdjacentDistrict = false;
    bonus.m_iAmount = iValue;
    bonus.m_szDescription = szString;
    m_aDynamicBonuses.edit().push_back(bonus);
}

// Linux XP2 RVA 0x2898c80
GameCore::City::DynamicBonusList Instance::GetDynamicAdjacencyBonuses(GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield) const {
    DynamicBonusList result;
    const auto& bonuses = m_aDynamicBonuses.get();
    for (auto iter = bonuses.begin(); iter != bonuses.end(); ++iter) {
        const auto& row = *iter;
        if (Rules::Districts::Get().AreSameOrReplacement(row.m_eDistrict, eDistrict) &&
            (eYield == YieldTypes::NO_YIELD || row.m_eYield == eYield))
            result.push_back(row);
    }
    return result;
}

// Linux XP2 RVA 0x2898d70
void Instance::RemoveYieldPerTerrainType(GameCore::TerrainTypes eTerrain, GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    const auto newEnd = std::remove_if(m_aYieldPerTerrainType.edit().begin(), m_aYieldPerTerrainType.edit().end(), [eTerrain, eYield, xValue](const YieldPerTerrainType& row) {
        return row.m_eTerrainType == eTerrain && row.m_xAmount == xValue && row.m_eYieldType == eYield;
    });
    m_aYieldPerTerrainType.edit().erase(newEnd, m_aYieldPerTerrainType.edit().end());
}

// Linux XP2 RVA 0x2898b50
void Instance::RemoveImprovementAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield) {
    auto first = m_aDynamicBonuses.edit().begin();
    auto last = m_aDynamicBonuses.edit().end();
    const auto newEnd = std::remove_if(first, last, [eDistrict, eImprovement, eYield](const DynamicAdjacencyBonus& row) {
        return row.m_eDistrict == eDistrict && row.m_eImprovementType == eImprovement && row.m_eYield == eYield;
    });
    m_aDynamicBonuses.edit().erase(newEnd, m_aDynamicBonuses.edit().end());
}

// Linux XP2 RVA 0x2898910
void Instance::RemoveDynamicAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::TerrainTypes eTerrain, GameCore::FeatureTypes eFeature, bool bIsRiver, int iAppeal, bool bAdjacentDistrict, GameCore::YieldTypes eYield) {
    const auto newEnd = std::remove_if(m_aDynamicBonuses.edit().begin(), m_aDynamicBonuses.edit().end(),
        [eDistrict, eFeature, eTerrain, bIsRiver, iAppeal, bAdjacentDistrict, eYield](const DynamicAdjacencyBonus& row) {
            return row.m_eDistrict == eDistrict && row.m_eFeatureType == eFeature &&
                   row.m_eTerrainType == eTerrain && row.m_bRiver == bIsRiver && row.m_iAppeal == iAppeal &&
                   row.m_bAdjacentDistrict == bAdjacentDistrict && row.m_eYield == eYield;
        });
    m_aDynamicBonuses.edit().erase(newEnd, m_aDynamicBonuses.edit().end());
}

// Linux XP2 RVA 0x2894300
void Instance::SetModifierObject(GameEffects::ModifierObjectReference o) const {
    const_cast<Instance*>(this)->m_ModifierObject = std::move(o);
}

// Linux XP2 RVA 0x2894ac0
bool Instance::CanBuildUnitsOfDomain(GameCore::DomainTypes domain) const {
    if (!m_kDistricts.get().HasDistrictOfMilitaryDomain(domain)) {
        if (domain == DomainTypes::DOMAIN_SEA) {
            const auto* plot = GetPlot();
            if (!plot->HasCityAttributes() ||
                !plot->GetCityAttributes().IsDomainValid(DomainMask::DOMAIN_MASK_SEA))
                return false;
        } else if (domain != DomainTypes::DOMAIN_LAND) {
            return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2894cf0
void Instance::ChangePopulation(int iChange) {
    int population = m_iPopulation.get() + iChange;
    if (population <= 0) return;
    m_iPopulation = static_cast<int>(population);
    EditCitizens().ChangeNumCitizens(iChange);
    EditReligion().DoPopulationChange(iChange);
    Context::Globals::GetGame()->GetSignals().OnCityPopulationChanged.Dispatch(this, iChange);
    Reporting::Event::Send(0x10419f1f, GetComponentID(), m_iPopulation.get());
}

// Linux XP2 RVA 0x2894da0
void Instance::SetAsCapital(bool bNewValue) {
    if (m_bCapital != bNewValue) {
        m_bCapital = bNewValue;
        Context::Globals::GetGame()->GetSignals().OnCapitalCityChanged.Dispatch(this);
        Reporting::Event::Send(0x7bbbe6e0, GetComponentID());
    }
}

// Linux XP2 RVA 0x2894e30
void Instance::SetAsOriginalCapital(bool bNewValue) {
    m_bOriginalCapital = bNewValue;
    Context::Globals::GetGame()->GetSignals().OnCapitalCityChanged.Dispatch(this);
    Reporting::Event::Send(0x7bbbe6e0, GetComponentID());
}

// Linux XP2 RVA 0x28965a0
void Instance::AddProductionSpecificYield(GameAttribute& attr, GameCore::YieldTypes eYield,
    GameCore::City::ProductionKind eProductionKind) const {
    if (eYield != YIELD_PRODUCTION) return;

    if (eProductionKind == GameCore::City::ProductionKind::UNIT) {
        attr.Base().AddStep(FixedPoint(GetUnitProductionBonus()),
            "LOC_CITY_YIELD_FROM_UNIT_PRODUCTION_BONUS");
        if (m_kBuildQueue.get().GetCityUnitProductionModifier() != FixedPoint(1)) {
            const int iAmount = (FixedPoint(100) *
                (m_kBuildQueue.get().GetCityUnitProductionModifier() - FixedPoint(1))).Round();
            attr.Modifier().AddStep(FixedPoint(iAmount), "LOC_CITY_GET_UNIT_PRODUCTION_MODIFIER");
        }
    } else if (eProductionKind == GameCore::City::ProductionKind::DISTRICT) {
        attr.Base().AddStep(FixedPoint(GetDistrictProductionBonus()),
            "LOC_CITY_YIELD_FROM_DISTRICT_PRODUCTION_BONUS");
        if (m_kBuildQueue.get().GetDistrictProductionModifier() != FixedPoint(1)) {
            const int iAmount = (FixedPoint(100) *
                (m_kBuildQueue.get().GetDistrictProductionModifier() - FixedPoint(1))).Round();
            attr.Modifier().AddStep(FixedPoint(iAmount), "LOC_CITY_GET_DISTRICT_PRODUCTION_MODIFIER");
        }
    } else if (eProductionKind == GameCore::City::ProductionKind::BUILDING) {
        attr.Base().AddStep(FixedPoint(GetBuildingProductionBonus()),
            "LOC_CITY_YIELD_FROM_BUILDING_PRODUCTION_BONUS");
        if (m_kBuildQueue.get().GetBuildingProductionModifier() != FixedPoint(1)) {
            const int iAmount = (FixedPoint(100) *
                (m_kBuildQueue.get().GetBuildingProductionModifier() - FixedPoint(1))).Round();
            attr.Modifier().AddStep(FixedPoint(iAmount), "LOC_CITY_GET_BUILDING_PRODUCTION_MODIFIER");
        }
    }
}

// Linux XP2 RVA 0x2894390
void Instance::Initialize(const GameCore::City::IInitializationParameters& kParams) {
    m_kLocation.edit().x = -9999;
    m_kLocation.edit().y = -9999;
    m_iPopulation = 0;
    ResetCache();

    m_aYieldModifiers.edit().Reset(0);
    m_aFollowerYieldModifiers.edit().Reset(0);
    m_aYieldModifiersPerGovernorTitle.edit().Reset(FixedPoint(0));
    m_aYieldChanges.edit().Reset(0);
    m_aYieldPerDistrict.edit().Reset(0);
    m_aExtraYieldPerPopulation.edit().Reset(FixedPoint(0));
    m_aAllowIncomingRegionalStackingCounts.edit().Reset(0);
    m_aYieldPerUnitComplete.edit().Reset(0);
    m_aYieldPerBuildingComplete.edit().Reset(0);
    m_aYieldPerWonderComplete.edit().Reset(0);
    m_aYieldPerTerrainClassCities.edit().Reset(0);
    m_aProjectYield.edit().Reset(FixedPoint(0));
    m_aYieldModifierFromFaithCity.edit().Reset(0);

    m_aCityHappinessModifierList.edit().clear();
    m_aCityTerrainModifierList.edit().clear();
    m_aCityImprovementValidTerrainList.edit().clear();
    m_aCityYieldPerTerrainClassCitiesImprovementList.edit().clear();
    m_uiProjectYieldProjectHash = static_cast<unsigned int>(GameCore::INVALID_ID);
    m_iHousingPerDistrict = 0;
    m_aDynamicBonuses.edit().clear();
    m_aYieldPerTerrainType.edit().clear();
    m_iMaxUnitLevel = 2;
    m_xUnitExperienceModifier = FixedPoint(0);

    m_iAttacksPerTurn = 1;
    m_iGreatPersonPointBonusPercent = 0;
    m_bSettlerConsumePop = true;
    m_aYieldPerFlood.edit().Reset(0);
    m_aAllowedImprovements.edit().clear();
    int iUnitCount = Definitions::GetUnitDefinitions().GetCount();
    m_aPopulationChangeOnCreation.edit().clear();
    m_aPopulationChangeOnCreation.edit().resize(iUnitCount, 0);
    m_aYieldChangeBonusWithPowerModifier.edit().Reset(0);
    m_iEspionageDefenseBonus = 0;
    m_bProjectProduction = false;
    m_iPreventBypassOuterDefenses = 0;
    m_iPreventMeleeAttackOuterDefenses = 0;
    SetLastTransferType(kParams.m_eTransferType);

    m_szName = ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>("");

    const GameCore::PlayerTypes& eCurrentOwner = m_eOwner.get();
    CopyAssignment(m_eOwnerBeforeOccupation, eCurrentOwner);
    m_eLiberator = GameCore::PlayerTypes(-1);
    m_eJustConqueredFrom = GameCore::PlayerTypes(-1);
    m_eJustRebelledFrom = GameCore::PlayerTypes(-1);
    m_iLastBarbarianInvasionTurn = -1;
    m_iWonderEnvoy = 0;

    GameCore::Player::Instance& player = Context::Globals::GetPlayer(m_eOwner.get());
    m_pCityBuildAI = player.GetCityManager().Create();
    if (m_pCityBuildAI) {
        m_pCityBuildAI->Initialize(this, false);
        m_cityAiId = m_pCityBuildAI->GetComponentID().GetID();
    } else {
        m_cityAiId = GameCore::INVALID_ID;
    }

    const int iTurnCityFounded =
        static_cast<const GameCore::City::InitializationParameters&>(kParams).m_iTurnCityFounded;
    if (iTurnCityFounded >= 0) {
        SetTurnCityFounded(iTurnCityFounded);
    } else {
        SetTurnCityFounded(Context::Globals::GetGame()->GetCurrentGameTurn());
    }

    for (int& WarmongerPenalty : m_iLastWarmongerPenalty.edit()) WarmongerPenalty = 0;
}

// Linux XP2 RVA 0x2897270
GameCore::FixedPoint Instance::GetYield(GameCore::YieldTypes eYield) const {
    const auto index = Types::GetIndex(eYield);
    if (index == YieldTypes::NO_YIELD) return FixedPoint(0);
    if (!IsStateLocked()) {
        GameAttribute attr = CalculateYield(index, false);
        return attr.Value();
    }
    const auto& cached = m_aCachedYields[int(index)];
    return cached.IsCached()
        ? cached.Get()
        : cached.Set(CalculateYield(index, false).Value());
}

// Linux XP2 RVA 0x2897780
void Instance::GetCityYields(GameCore::City::Instance::CityYieldsArray & yields) const {
    yields.resize(Definitions::GetYieldDefinitions().GetCount());
    for (std::size_t i = 0; i < yields.size(); ++i)
        yields[i] = CalculateYield(YieldTypes(i), true);
}

// Linux XP2 RVA 0x2899050
bool Instance::GetManagedPlots(GameCore::City::Commands::ResultsType* pkResults) const {
    int iNumPlotsAroundCity = CityHexspace::GetNumPlots();
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1u, 0u>> aTargetPlots;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1u, 0u>> aTargetCitizens;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1u, 0u>> aTargetMaxCitizens;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1u, 0u>> aTargetLockedCitizens;
    for (int iI = 0; iI < iNumPlotsAroundCity; ++iI) {
        const GameCore::Map::Plot::Instance* pPlot = CityHexspace::GetPlotFromCityIndex(this, iI);
        if (GetCitizens().CanWork(pPlot) || pPlot == GetPlot()) {
            aTargetPlots.push_back(pPlot->GetIndex());
            aTargetCitizens.push_back(GetCitizens().GetPlotWorkers(pPlot));
            aTargetMaxCitizens.push_back(GetCitizens().GetPlotWorkerCapacity(pPlot));
            aTargetLockedCitizens.push_back(GetCitizens().GetPlotForcedWorkers(pPlot));
        }
    }
    bool bHasManagedPlots = false;
    if (aTargetPlots.size() != 0) {
        bHasManagedPlots = true;
        if (pkResults) {
            pkResults->SetVariant(0x7341ab55u, &aTargetPlots.front(), aTargetPlots.size());
            pkResults->SetVariant(0xe0f3226cu, &aTargetCitizens.front(), aTargetCitizens.size());
            pkResults->SetVariant(0x21864f9fu, &aTargetMaxCitizens.front(), aTargetMaxCitizens.size());
            pkResults->SetVariant(0x1e46e15eu, &aTargetLockedCitizens.front(), aTargetLockedCitizens.size());
        }
    }
    return bHasManagedPlots;
}

// Linux XP2 RVA 0x2898780
void Instance::PostAutoArchiveCreate() {
    m_syncArchive.SetID(GetComponentID().GetBits());
    m_pCityBuildAI = Context::Globals::GetPlayer(m_eOwner.get()).GetCityManager().Find(m_cityAiId.get());
    if (m_pCityBuildAI) m_pCityBuildAI->m_pCity = this;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2894b40
const GameCore::LocalizationString& GameCore::City::Instance::GetLocalizedName() const {
    return m_szName.get();
}

// Linux XP2 RVA 0x2898500
bool GameCore::City::Instance::RestoreVisualState() {
    Reporting::Event::Send(0xfa5b1159u, GetComponentID(), GetLocation());
    const int state = static_cast<int>(Context::Globals::GetLocalPlayerVisibility().GetRevealedState(GetLocation()));
    if (state == true)
        Reporting::Event::Send(0x1d355e83u, GetComponentID(), state);
    EditGrowth().RestoreVisualState();
    auto& districts = EditDistricts();
    bool success = true;
    for (auto it = districts.Begin(); it != districts.End(); ++it) {
        if (auto* district = districts.EditDistrictByID(*it))
            success &= district->RestoreVisualState();
    }
    EditBuildQueue().RestoreVisualState();
    EditBuildings().RestoreVisualState();
    return success;
}

// Linux XP2 RVA 0x2898630
bool GameCore::City::Instance::RestoreVisibility() {
    const int state = static_cast<int>(Context::Globals::GetLocalPlayerVisibility().GetRevealedState(GetLocation()));
    Reporting::Event::Send(0x1d355e83u, GetComponentID(), state);
    auto& districts = EditDistricts();
    bool success = true;
    for (auto it = districts.Begin(); it != districts.End(); ++it) {
        if (auto* district = districts.EditDistrictByID(*it))
            success &= district->RestoreVisibility();
    }
    EditBuildQueue().RestoreVisibility();
    EditBuildings().RestoreVisibility();
    return success;
}

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::City {

bool Instance::HasDistrict() const {
    return m_kDistricts.get().GetDistrictAt(m_kLocation.get()) != nullptr;
}

} // namespace GameCore::City

namespace GameCore { extern int NUM_YIELD_TYPES; }

namespace GameCore::City {

// Linux XP2 RVA 0x2897840
void Instance::GetCityBuildingYields(GameCore::City::Instance::CityBuildingYieldsArray& rOut) const {
    const uint uiNumBuildingTypes = Definitions::GetBuildingDefinitions().GetCount();
    rOut.clear();
    rOut.reserve(uiNumBuildingTypes);
    for (uint uiBuildingType = 0; uiBuildingType < uiNumBuildingTypes; ++uiBuildingType) {
        const GameCore::BuildingTypes eBuildingType = GameCore::BuildingTypes(uiBuildingType);
        if (!m_kBuildings.get().HasBuilding(eBuildingType)) continue;
        rOut.emplace_back();
        GameCore::City::Instance::BuildingYields& rBuildingYields = rOut.back();
        rBuildingYields.m_eBuildingType = eBuildingType;
        rBuildingYields.m_axYields.Reset(FixedPoint(0));
        for (int uiYield = 0; uiYield < GameCore::NUM_YIELD_TYPES; ++uiYield) {
            rBuildingYields.m_axYields[uiYield] =
                CalculateYieldFromOwnedBuilding(eBuildingType, GameCore::YieldTypes(uiYield));
        }
    }
    rOut.shrink_to_fit();
}

// Linux XP2 RVA 0x28979d0
void Instance::GetCityBuildingPotentialYields(
    GameCore::City::Instance::CityBuildingYieldsArray& rOut, bool bWithCityPower) const {
    const uint uiNumBuildingTypes = Definitions::GetBuildingDefinitions().GetCount();
    rOut.clear();
    rOut.reserve(uiNumBuildingTypes);
    for (uint uiBuildingType = 0; uiNumBuildingTypes > uiBuildingType; ++uiBuildingType) {
        rOut.emplace_back();
        GameCore::City::Instance::BuildingYields& rBuildingYields = rOut.back();
        const GameCore::BuildingTypes eBuildingType = GameCore::BuildingTypes(uiBuildingType);
        rBuildingYields.m_eBuildingType = eBuildingType;
        rBuildingYields.m_axYields.Reset(FixedPoint(0));
        const GameCore::Definition::Building* const pkBuildingType =
            Definitions::GetBuildingDefinitions().At(uiBuildingType);
        if (!pkBuildingType) continue;

        const GameCore::District::Instance* pkRegionalYieldDistrict = nullptr;
        if (pkBuildingType->GetRegionalRange() > 0) {
            const GameCore::Definition::DistrictReference pkDistrictType =
                pkBuildingType->GetPrereqDistrictReference();
            if (pkDistrictType) {
                const GameCore::DistrictTypes eDistrictType =
                    GameCore::DistrictTypes(pkDistrictType->GetCollectionIndex());
                pkRegionalYieldDistrict = m_kDistricts.get().GetDistrict(eDistrictType, false);
            }
        }
        if (pkRegionalYieldDistrict) {
            for (int uiYield = 0; uiYield < GameCore::NUM_YIELD_TYPES; ++uiYield) {
                const GameCore::YieldTypes eYield = GameCore::YieldTypes(uiYield);
                int iPowerYield = (bWithCityPower) ? GetYieldChangesBonusWithPowerModifier(eYield) : 0;
                const FixedPoint xBaseYield = GameCore::City::CalculateYieldFromBuildingType(
                    pkBuildingType, eYield, bWithCityPower, iPowerYield);
                const FixedPoint xBuildingYield = GameCore::City::ApplyYieldModifiers(
                    xBaseYield, eYield, eBuildingType, m_kBuildings.get());
                rBuildingYields.m_axYields[uiYield] = xBuildingYield +
                    FixedPoint(pkRegionalYieldDistrict->GetExtraRegionalYield(eYield));
            }
        } else {
            for (int uiYield = 0; uiYield < GameCore::NUM_YIELD_TYPES; ++uiYield) {
                const GameCore::YieldTypes eYield = GameCore::YieldTypes(uiYield);
                int iPowerYield = (bWithCityPower) ? GetYieldChangesBonusWithPowerModifier(eYield) : 0;
                const FixedPoint xBaseYield = GameCore::City::CalculateYieldFromBuildingType(
                    pkBuildingType, eYield, bWithCityPower, iPowerYield);
                rBuildingYields.m_axYields[uiYield] = GameCore::City::ApplyYieldModifiers(
                    xBaseYield, eYield, eBuildingType, m_kBuildings.get());
            }
        }
    }
    rOut.shrink_to_fit();
}

// Linux XP2 RVA 0x28969f0
GameCore::FixedPoint CalculateYieldFromBuildingType(
    const GameCore::Definition::BuildingReference& pkBuildingType,
    GameCore::YieldTypes eYield, bool bCityIsPowered, int iModifiedPowerYield) {
    if (!pkBuildingType) return FixedPoint(0);

    FixedPoint xYield(0);

    for (const auto* pkYieldChange : pkBuildingType->GetYieldChanges()) {
        if (pkYieldChange && pkYieldChange->GetYieldReference()->GetCollectionIndex() == int(eYield)) {
            xYield += FixedPoint(pkYieldChange->GetYieldChange());
        }
    }
    if (bCityIsPowered) {
        for (auto* const pkYieldChange : Definitions::GetBuilding_YieldChangeBonusWithPowerDefinitions()) {
            if (pkYieldChange->GetBuildingTypeHash() == pkBuildingType->GetBuildingTypeHash() &&
                pkYieldChange->GetYieldReference()) {
                const GameCore::YieldTypes ePoweredYieldType = static_cast<GameCore::YieldTypes>(
                    pkYieldChange->GetYieldReference()->GetCollectionIndex());
                if (ePoweredYieldType != GameCore::YieldTypes(-1) && ePoweredYieldType == eYield) {
                    xYield += FixedPoint(pkYieldChange->GetYieldChange());
                    xYield += FixedPoint(iModifiedPowerYield);
                }
            }
        }
    }
    return xYield;
}

// Linux XP2 RVA 0x2897020
GameCore::FixedPoint Instance::CalculateYieldFromOwnedBuilding(
    GameCore::BuildingTypes eBuildingType, GameCore::YieldTypes eYield) const {
    if (m_kBuildings.get().HasBuilding(eBuildingType) &&
        !m_kBuildings.get().IsPillaged(eBuildingType)) {
        const auto* const pkBuildingType = Definitions::GetBuildingDefinitions().At(unsigned(eBuildingType));
        if (pkBuildingType) {
            const int iPowerYield = GetYieldChangesBonusWithPowerModifier(eYield);
            FixedPoint xBaseYield = GameCore::City::CalculateYieldFromBuildingType(
                pkBuildingType, eYield, GetPower().IsFullyPowered(), iPowerYield);
            const GameCore::City::Buildings& thisCityBuildings = GetBuildings();
            int iErasSinceConstruction = int(GameCore::Game::Eras::Get().GetCurrentEra()) -
                int(thisCityBuildings.GetEraCreated(eBuildingType));
            if (iErasSinceConstruction > 0) {
                const auto& kBuildingDefs = Definitions::GetBuildingDefinitions();
                const auto& kEraDefs = Definitions::GetBuilding_YieldPerEraDefinitions();
                for (auto* kDef : kEraDefs) {
                    if (!kBuildingDefs.Find(kDef->GetBuildingTypeHash()) ||
                        kBuildingDefs.Find(kDef->GetBuildingTypeHash())->GetCollectionIndex() != int(eBuildingType)) continue;
                    const GameCore::YieldTypes eLoopYield =
                        GameCore::Definition::Utility::NameToYieldType(kDef->GetYieldTypeHash());
                    if (eLoopYield != eYield) continue;
                    const int iYieldPerEra = kDef->GetYieldChange() * iErasSinceConstruction;
                    xBaseYield = xBaseYield + FixedPoint(iYieldPerEra);
                }
            }
            FixedPoint xBuildingYield = GameCore::City::ApplyYieldModifiers(
                xBaseYield, eYield, eBuildingType, m_kBuildings.get());
            if (pkBuildingType->GetRegionalRange() > 0) {
                const int iPlotIndex = m_kBuildings.get().GetBuildingLocation(eBuildingType);
                const GameCore::District::Instance* pkPlotDistrict = GameCore::City::CManager::GetDistrictAt(iPlotIndex);
                if (pkPlotDistrict) xBuildingYield += FixedPoint(pkPlotDistrict->GetExtraRegionalYield(eYield));
            }
            return xBuildingYield;
        }
    }
    return FixedPoint(0);
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2899380
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::YieldPerTerrainType & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x28993d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::HappinessModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2899420
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::TerrainModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2899470
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::ImprovementValidTerrain & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/TerrainClassYieldImprovementModifiers.auto.inl"

// Linux XP2 RVA 0x28994c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::TerrainClassYieldImprovementModifiers & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2899330
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::DynamicAdjacencyBonus & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace Serialization {

// Linux XP2 RVA 0x2890d60
IStream& operator>>(IStream& stream, GameCore::City::HappinessModifiers& value) {
    stream >> value.m_eHappinessType;
    stream >> value.m_eGreatPersonClassType;
    stream >> value.m_eYieldType;
    stream >> value.iYieldAmount;
    stream >> value.iGreatPersonAmount;
    return stream;
}

// Linux XP2 RVA 0x2890db0
OStream& operator<<(OStream& stream, const GameCore::City::TerrainModifiers& value) {
    stream << value.m_eTerrainType;
    stream << value.m_eAdjacentImprovementType;
    stream << value.m_eYieldType;
    stream << value.iYieldAmount;
    return stream;
}

// Linux XP2 RVA 0x2890e00
IStream& operator>>(IStream& stream, GameCore::City::TerrainModifiers& value) {
    stream >> value.m_eTerrainType;
    stream >> value.m_eAdjacentImprovementType;
    stream >> value.m_eYieldType;
    stream >> value.iYieldAmount;
    return stream;
}

// Linux XP2 RVA 0x2890e50
OStream& operator<<(OStream& stream, const GameCore::City::ImprovementValidTerrain& value) {
    stream << value.m_eTerrainType;
    stream << value.m_eImprovementType;
    return stream;
}

// Linux XP2 RVA 0x2890e80
IStream& operator>>(IStream& stream, GameCore::City::ImprovementValidTerrain& value) {
    stream >> value.m_eTerrainType;
    stream >> value.m_eImprovementType;
    return stream;
}

// Linux XP2 RVA 0x2890eb0
OStream& operator<<(OStream& stream, const GameCore::City::TerrainClassYieldImprovementModifiers& value) {
    stream << value.m_eImprovementType;
    stream << value.m_eYieldType;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2890ef0
IStream& operator>>(IStream& stream, GameCore::City::TerrainClassYieldImprovementModifiers& value) {
    stream >> value.m_eImprovementType;
    stream >> value.m_eYieldType;
    stream >> value.m_iAmount;
    return stream;
}

} // namespace Serialization

namespace GameCore::City {

// Linux XP2 RVA 0x28942c0
void Instance::UnsubscribeFromSignals() {
    if (!Context::Globals::GetGame()) return;
    m_kOnPlayerGaveInfluenceTokenHandle.Unsubscribe();
    m_kOnGreatPersonActivatedHandle.Unsubscribe();
    m_kOnBuildingConstructedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2894940
bool Instance::IsStateLocked() const {
    return Game::GetInstance().IsGameStateLocked();
}

// Linux XP2 RVA 0x2894c30
void Instance::SetLocalizedName(const GameCore::LocalizationString & szName) {
    const bool renamed = m_szName.get().GetLength() && m_szName.get() != szName;
    CopyAssignment(m_szName, szName);
    if (renamed) Context::Globals::GetGame()->GetSignals().OnCityRenamed.Dispatch(*this);
    if (GetLocation().IsValid())
        Reporting::Event::Send(0xd4820ab3, GetComponentID());
}

// Linux XP2 RVA 0x28962e0
GameCore::FixedPoint Instance::GetYieldFromIncomingTradeRoutes(GameCore::YieldTypes eYield) const {
    return GameCore::Trade::Manager::Get().CalculateYieldFromIncomingRoutes(GetComponentID(), eYield);
}

// Linux XP2 RVA 0x28968f0
GameAttribute Instance::CalculateProductionSpecificYield(GameCore::YieldTypes eYield, GameCore::City::ProductionKind eProductionKind, bool bIncludeSteps) const {
    GameAttribute attr(bIncludeSteps, FixedPoint(0), FixedPoint(0));
    attr.Modifier().SetMinValue(FixedPoint(-100));
    attr.Base().ReserveSteps(4);
    attr.Modifier().ReserveSteps(4);
    AddProductionSpecificYield(attr, eYield, eProductionKind);
    attr.Base().ShrinkToFit();
    attr.Modifier().ShrinkToFit();
    return attr;
}

// Linux XP2 RVA 0x2897460
void Instance::SetYieldModifier(GameCore::YieldTypes eYield, int iValue) {
    m_aYieldModifiers.edit()[int(eYield)] = iValue;
    Reporting::Event::Send(0xef1e2348, GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x2897520
void Instance::SetFollowerYieldModifier(GameCore::YieldTypes eYield, int iValue) {
    m_aFollowerYieldModifiers.edit()[int(eYield)] = iValue;
    Reporting::Event::Send(0xef1e2348, GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x28975e0
void Instance::SetYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield, GameCore::FixedPoint xValue) {
    m_aYieldModifiersPerGovernorTitle.edit()[int(eYield)] = xValue;
    Reporting::Event::Send(0xef1e2348, GetComponentID(), int(eYield));
}

// Linux XP2 RVA 0x28976c0
void Instance::SetYieldChange(GameCore::YieldTypes eYield, int iValue) {
    m_aYieldChanges.edit()[int(eYield)] = iValue;
    Reporting::Event::Send(0xef1e2348, GetComponentID(), int(eYield));
}

} // namespace GameCore::City
