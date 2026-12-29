#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementAnalysis.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include <algorithm>
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include <functional>
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/EnumerateNeighborhood.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include <cstring>
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplaceBase.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.parts/DistrictReplace.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.auto.inl"
#include "Reconstruction/inc/GameEffects/LexicalConversion/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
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
#include "CivTech/Libs/Types/Types_ptr64.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/CityTradeConnection.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ed790
GameRequirementAnalysis::DataPtr PlotAdjacentToDistrictRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto districtIt = arguments.find("DistrictType");
    if (districtIt == arguments.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        130, 0x33, 0) AdjacentDistrictData;
    const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
    const auto districtType = std::find_if(
        districtDefinitions.begin(), districtDefinitions.end(),
        // Linux XP2 RVA 0x20f2470
        [&districtIt](const Definition::District* const& district) {
            return districtIt->second == district->GetDistrictType();
        });
    if (districtType != districtDefinitions.end()) {
        data->m_district = static_cast<DistrictTypes>(static_cast<int>((*districtType)->GetCollectionIndex()));
    }
    return data;
}

// Linux XP2 RVA 0x20ed8e0
bool PlotAdjacentToDistrictRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const {
    if (analysis.Plot != nullptr && data != nullptr) {
        const auto& map = Context::Globals::GetMap();
        DistrictTypes matchingDistrict =
            static_cast<const AdjacentDistrictData*>(data)->m_district;
        bool hasNeighborDistrict = false;
        // Linux XP2 RVA 0x20f25b0
        auto checkForDistrictFcn =
            [&hasNeighborDistrict, matchingDistrict, &changes](const Map::Plot::Instance* plot) {
                const auto change = std::find_if(changes.begin(), changes.end(),
                    // Linux XP2 RVA 0x20f2650
                    [plot](const AiMapChange& change) {
                        return change.PlotIndex == plot->GetIndex();
                    });
                if (change != changes.end() && change->AddedDistrict == matchingDistrict) {
                    hasNeighborDistrict = true;
                }
                if (plot->GetCityAttributes().GetDistrictType() == matchingDistrict) {
                    hasNeighborDistrict = true;
                }
            };
        map->IterateRing(analysis.Plot, 1, checkForDistrictFcn);
        if (hasNeighborDistrict) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20ed9d0
GameRequirementAnalysis::DataPtr PlotAdjacentToDistrictRequirement::clone(DataPtr data) const {
    // Linux XP2 RVA 0x20f38b0
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        169, 0x33, 0) AdjacentDistrictData;
    copy->m_district = static_cast<const AdjacentDistrictData*>(data)->m_district;
    return copy;
}

} // namespace GameCore::AI

#include "CivTech/Libs/Math/Common/Math_Hex.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20edba0
GameRequirementAnalysis::DataPtr PlotAdjacentToFeatureRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto featureIt = arguments.find("FeatureType");
    if (featureIt == arguments.end()) return nullptr;

    const auto& featureDefinitions = Definitions::GetFeatureDefinitions();
    const auto featureType = std::find_if(featureDefinitions.begin(), featureDefinitions.end(),
        [featureIt](const Definition::Feature* const& feature) {
            return featureIt->second == feature->GetFeatureType();
        });
    if (featureType == featureDefinitions.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        237, 0x33, 0) AdjacentFeatureData;
    data->m_feature = FeatureTypes((*featureType)->GetCollectionIndex());
    return data;
}

// Linux XP2 RVA 0x20edce0
bool PlotAdjacentToFeatureRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Plot != nullptr && data != nullptr) {
        HEXVec_i hexLoc(analysis.Plot->GetX(), analysis.Plot->GetY());
        const auto& map = Context::Globals::GetMap();
        FeatureTypes matchingFeature =
            static_cast<const AdjacentFeatureData*>(data)->m_feature;
        bool hasNeighborFeature = false;
        auto checkForFeatureFcn = [&hasNeighborFeature, matchingFeature](
            const Map::Plot::Instance* plot) {
            if (plot->GetFeature().GetType() == matchingFeature)
                hasNeighborFeature = true;
        };
        map->IterateRing(analysis.Plot, 1, checkForFeatureFcn);
        if (hasNeighborFeature) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20eddb0
GameRequirementAnalysis::DataPtr PlotAdjacentToFeatureRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        268, 0x33, 0) AdjacentFeatureData;
    copy->m_feature = static_cast<const AdjacentFeatureData*>(data)->m_feature;
    return copy;
}

} // namespace GameCore::AI

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee060
GameRequirementAnalysis::DataPtr PlotAdjacentToImprovementRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        321, 0x33, 0) AdjacentImprovementData;
    copy->m_improvement = static_cast<const AdjacentImprovementData*>(data)->m_improvement;
    return copy;
}

// Linux XP2 RVA 0x20ede00
GameRequirementAnalysis::DataPtr PlotAdjacentToImprovementRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto improvementIt = arguments.find("ImprovementType");
    if (improvementIt == arguments.end()) return nullptr;

    const auto& improvementDefinitions = Definitions::GetImprovementDefinitions();
    const auto& improvementType = std::find_if(
        improvementDefinitions.begin(), improvementDefinitions.end(),
        [improvementIt](const Definition::Improvement* const& improvement) {
            return improvementIt->second == improvement->GetImprovementType();
        });
    if (improvementType == improvementDefinitions.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        288, 0x33, 0) AdjacentImprovementData;
    data->m_improvement = static_cast<ImprovementTypes>(
        (*improvementType)->GetCollectionIndex());
    return data;
}

// Linux XP2 RVA 0x20edf40
bool PlotAdjacentToImprovementRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const {
    if (analysis.Plot != nullptr && data != nullptr) {
        HEXVec_i hexLoc(analysis.Plot->GetX(), analysis.Plot->GetY());
        const auto& map = Context::Globals::GetMap();
        ImprovementTypes matchingImprovement =
            static_cast<const AdjacentImprovementData*>(data)->m_improvement;
        bool hasNeighborImprovement = false;
        auto checkForImprovementFcn =
            [&hasNeighborImprovement, matchingImprovement, &changes](
                const Map::Plot::Instance* neighbor) {
                const auto changeIt = std::find_if(
                    changes.begin(), changes.end(),
                    [neighbor](const AiMapChange& change) {
                        return change.PlotIndex == neighbor->GetIndex();
                    });
                if (changeIt != changes.end() &&
                    changeIt->AddedImprovement == matchingImprovement) {
                    hasNeighborImprovement = true;
                }
                if (neighbor->GetImprovementType() == matchingImprovement) {
                    hasNeighborImprovement = true;
                }
            };
        map->IterateRing(analysis.Plot, 1, checkForImprovementFcn);
        if (hasNeighborImprovement) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20ee1f0
GameRequirementAnalysis::DataPtr PlotAdjacentToWonderRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ee200
bool PlotAdjacentToWonderRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges& changes) const {
    if (analysis.Plot) {
        const auto& map = Context::Globals::GetMap();
        bool hasNeighborWonder = false;
        // Linux XP2 RVA 0x20f2c90
        const auto checkForWonderFcn =
            [&hasNeighborWonder, &changes](const Map::Plot::Instance* plot) {
                const auto change = std::find_if(changes.begin(), changes.end(),
                    // Linux XP2 RVA 0x20f2d30
                    [plot](const AiMapChange& change) {
                        return change.PlotIndex == plot->GetIndex();
                    });
                if (change != changes.end() && change->AddedWonder != static_cast<BuildingTypes>(-1)) {
                    hasNeighborWonder = true;
                }
                if (plot->GetCityAttributes().GetWonderType() != static_cast<BuildingTypes>(-1)) {
                    hasNeighborWonder = true;
                }
            };
        map->IterateRing(analysis.Plot, 1, checkForWonderFcn);
        return hasNeighborWonder;
    }
    return false;
}

// Linux XP2 RVA 0x20ee2b0
GameRequirementAnalysis::DataPtr PlotAdjacentToResourceRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    AdjacentResourceData* data = nullptr;
    const auto resourceIt = arguments.find("ResourceClassType");
    if (resourceIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            392, 0x33, 0) AdjacentResourceData;
        data->m_resourceClass = resourceIt->second.c_str();
    }
    return data;
}

// Linux XP2 RVA 0x20ee3c0
bool PlotAdjacentToResourceRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (baseData && analysis.Plot) {
        const HEXVec_i hexLoc(analysis.Plot->GetX(), analysis.Plot->GetY());
        const GameCore::Map::Instance* const& map = Context::Globals::GetMap();
        const auto& defs = Definitions::GetResourceDefinitions();
        const String::Basic matchingResource =
            static_cast<const AdjacentResourceData*>(baseData)->m_resourceClass;
        bool hasNeighborResource = false;
        auto checkNeighborFcn = [matchingResource, &defs, &map, &hasNeighborResource](
                                    const HEXVec_i& point) {
            const auto* plot = map->GetPlot(point.i, point.j);
            if (!plot) return;

            const GameCore::ResourceTypes resource = plot->GetResourceType();
            if (resource != static_cast<GameCore::ResourceTypes>(-1)) {
                hasNeighborResource |= std::strcmp(
                    matchingResource.c_str(),
                    defs.At(static_cast<unsigned int>(resource))->GetResourceClassType()) == 0;
            }
        };
        Hex::EnumerateNeighborhood(hexLoc, 1, checkNeighborFcn);
        if (hasNeighborResource) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20ee560
GameRequirementAnalysis::DataPtr PlotAdjacentToResourceRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        429, 0x33, 0) AdjacentResourceData;
    copy->m_resourceClass = static_cast<const AdjacentResourceData*>(data)->m_resourceClass;
    return copy;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee650
GameRequirementAnalysis::DataPtr CityHasBuildingRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    BuildingTypeData* data = nullptr;
    const auto classIt = arguments.find("BuildingType");
    if (classIt != arguments.end()) {
        const auto* pBuildingRef = Definitions::GetBuildingDefinitions().Find(
            Utilities::MakeHash(classIt->second.c_str()));
        if (pBuildingRef) {
            data = new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
                471, 0x33, 0) BuildingTypeData;
            data->m_buildingType = BuildingTypes(pBuildingRef->GetCollectionIndex());
        }
    }
    return data;
}

// Linux XP2 RVA 0x20ee750
bool CityHasBuildingRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.City != nullptr && data != nullptr) {
        const auto* const classData = static_cast<const BuildingTypeData*>(data);
        if (Definitions::GetBuildingDefinitions().At(
                static_cast<unsigned>(classData->m_buildingType))->IsIsWonder()) {
            return analysis.City->GetComponentID() == analysis.CityId;
        }
        return analysis.City->GetBuildings().HasBuilding(classData->m_buildingType);
    }
    return false;
}

// Linux XP2 RVA 0x20ee7d0
GameRequirementAnalysis::DataPtr CityHasBuildingRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        496, 0x33, 0) BuildingTypeData;
    copy->m_buildingType = static_cast<const BuildingTypeData*>(data)->m_buildingType;
    return copy;
}

// Linux XP2 RVA 0x20ee820
GameRequirementAnalysis::DataPtr CityHasDistrictRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList& newArguments) const {
    const GameEffects::ArgumentProcessor processor(newArguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        506, 0x33, 0) DistrictTypeData;
    data->m_districtType = DistrictTypes(processor.GetDefinitionIndex(
        "DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX));
    return data;
}

// Linux XP2 RVA 0x20ee9c0
GameRequirementAnalysis::DataPtr CityHasDistrictRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        539, 0x33, 0) DistrictTypeData;
    copy->m_districtType = static_cast<const DistrictTypeData*>(data)->m_districtType;
    return copy;
}

// Linux XP2 RVA 0x20ee8f0
bool CityHasDistrictRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.City != nullptr && data != nullptr) {
        const auto* const classData = static_cast<const DistrictTypeData*>(data);
        if (classData->m_districtType == DistrictTypes::NO_DISTRICT) return false;

        if (analysis.District == classData->m_districtType ||
            analysis.City->GetDistricts().HasDistrict(classData->m_districtType, true, true)) {
            return true;
        }

        for (const auto* const& replaceDistrict : Definitions::GetDistrictDefinitions()
                .At(static_cast<unsigned>(classData->m_districtType))->GetReplacedByCollection()) {
            if (analysis.District == static_cast<DistrictTypes>(
                    replaceDistrict->GetReplacementDistrictReference()->GetCollectionIndex())) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x20eea10
GameRequirementAnalysis::DataPtr CityHasDistrictsRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    NumDistrictsData* data = nullptr;
    const auto numNeeded = arguments.find("Amount");
    if (numNeeded != arguments.end()) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            551, 0x33, 0) NumDistrictsData;
        GameEffects::LexicalConversion::Convert(numNeeded->second, data->m_numDistricts);
    }
    return data;
}

// Linux XP2 RVA 0x20eeb30
GameRequirementAnalysis::DataPtr CityHasDistrictsRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        573, 0x33, 0) NumDistrictsData;
    copy->m_numDistricts = static_cast<const NumDistrictsData*>(data)->m_numDistricts;
    return copy;
}

// Linux XP2 RVA 0x20eeae0
bool CityHasDistrictsRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.City && data) {
        const auto* const classData = static_cast<const NumDistrictsData*>(data);
        if (analysis.City->GetDistricts().GetNumDistricts(true, true, false, true, false) >=
            classData->m_numDistricts) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20eebb0
GameRequirementAnalysis::DataPtr CityHasGovernorRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20eebc0
bool CityHasGovernorRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.City) return false;
    if (analysis.Governor != GameCore::GovernorTypes::NO_GOVERNOR) return true;
    return GameCore::Player::Governors::Get(analysis.City->GetOwner())
        .GetAssignedGovernor(analysis.City) != nullptr;
}

// Linux XP2 RVA 0x20eec00
GameRequirementAnalysis::DataPtr CityHasGoodDistrictRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList& newArguments) const {
    DistrictData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(newArguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    if (yield == UINT32_MAX || district == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        617, 0x33, 0) DistrictData;
    data->m_amount = amount;
    data->m_district = DistrictTypes(district);
    data->m_yield = YieldTypes(yield);
    return data;
}

// Linux XP2 RVA 0x20eedf0
GameRequirementAnalysis::DataPtr CityHasGoodDistrictRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        642, 0x33, 0) DistrictData;
    const auto* info = static_cast<const DistrictData*>(data);
    copy->m_amount = info->m_amount;
    copy->m_district = info->m_district;
    copy->m_yield = info->m_yield;
    return copy;
}

// Linux XP2 RVA 0x20eed80
bool CityHasGoodDistrictRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (analysis.City != nullptr && baseData != nullptr) {
        const auto* const data = static_cast<const DistrictData*>(baseData);
        const auto* const district = analysis.City->GetDistricts().GetDistrict(data->m_district, true);
        if (district != nullptr && district->GetAdjacencyYield(data->m_yield, false) >= data->m_amount) {
            analysis.DistrictInstance = district;
            return true;
        }
    }
    return false;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20eee50
GameRequirementAnalysis::DataPtr CityHasPopulationRequirement::InitializeData(const GameEffects::Arguments&, const GameEffects::ArgumentList& newArguments) const {
    const GameEffects::ArgumentProcessor processor(newArguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount <= 0) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        658, 0x33, 0) PopulationData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20eef80
GameRequirementAnalysis::DataPtr CityHasPopulationRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        679, 0x33, 0) PopulationData;
    copy->m_amount = static_cast<const PopulationData*>(data)->m_amount;
    return copy;
}

// Linux XP2 RVA 0x20eef50
bool CityHasPopulationRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (baseData && analysis.City) {
        const auto* const data = static_cast<const PopulationData*>(baseData);
        if (analysis.City->GetPopulation() >= data->m_amount) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20ef020
GameRequirementAnalysis::DataPtr CityHasReligionRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef030
bool CityHasReligionRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.City) {
        if (analysis.Religion == static_cast<ReligionTypes>(-1) || analysis.City->GetReligion().GetMajorityReligion() == analysis.Religion) return true;
    }
    return false;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef070
GameRequirementAnalysis::DataPtr CityIsOwnerCapitalContinentRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef080
bool CityIsOwnerCapitalContinentRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.City) {
        const GameCore::PlayerTypes ePlayer = analysis.City->GetOwner();
        if (ePlayer != GameCore::PlayerTypes::NO_PLAYER) {
            const GameCore::Player::Instance& OwningPlayer =
                GameCore::Player::Manager::GetInstance().GetPlayer(ePlayer);
            if (!OwningPlayer.GetCities().GetCapitalCity()) return true;
            if (OwningPlayer.GetCapitalContinent() == analysis.City->GetPlot()->GetContinentType())
                return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x20ef0f0
GameRequirementAnalysis::DataPtr CombatTypeMatchesRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    CombatTypeData* data = nullptr;
    const auto combatTypeIt = arguments.find("CombatType");
    if (combatTypeIt != arguments.end()) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            751, 0x33, 0) CombatTypeData;
        data->m_combatType = CombatTypes(Utilities::MakeHash(combatTypeIt->second.c_str()));
    }
    return data;
}

// Linux XP2 RVA 0x20ef1d0
bool CombatTypeMatchesRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Unit1 != UnitTypes::NO_UNIT && data != nullptr) {
        const auto* const classData = static_cast<const CombatTypeData*>(data);
        const auto* const unitDef = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
        if (unitDef) {
            if (classData->m_combatType == CombatTypes::COMBAT_RANGED && unitDef->GetRangedCombat() > 0) {
                return true;
            } else if (classData->m_combatType == CombatTypes::COMBAT_BOMBARD && unitDef->GetBombard() > 0) {
                return true;
            } else if (classData->m_combatType == CombatTypes::COMBAT_MELEE) {
                if (unitDef->GetRangedCombat() == 0 && unitDef->GetBombard() == 0) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x20ef270
GameRequirementAnalysis::DataPtr CombatTypeMatchesRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        789, 0x33, 0) CombatTypeData;
    copy->m_combatType = static_cast<const CombatTypeData*>(data)->m_combatType;
    return copy;
}

// Linux XP2 RVA 0x20ef300
GameRequirementAnalysis::DataPtr HadFriendlyMeetingRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef310
bool HadFriendlyMeetingRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return false;
    return analysis.Player->GetDiplomacy().HadFriendlyMeeting(analysis.Opponent);
}

// Linux XP2 RVA 0x20ef380
GameRequirementAnalysis::DataPtr DistrictMatchesRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto districtIt = arguments.find("DistrictType");
    if (districtIt == arguments.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        843, 0x33, 0) DistrictTypeData;
    const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
    const auto districtType = std::find_if(
        districtDefinitions.begin(), districtDefinitions.end(),
        // Linux XP2 RVA 0x20f2dc0
        [&districtIt](const Definition::District* const& district) {
            return districtIt->second == district->GetDistrictType();
        });
    if (districtType != districtDefinitions.end()) {
        data->m_district = static_cast<DistrictTypes>(static_cast<int>((*districtType)->GetCollectionIndex()));
    }
    return data;
}

// Linux XP2 RVA 0x20ef500
GameRequirementAnalysis::DataPtr DistrictMatchesRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        878, 0x33, 0) DistrictTypeData;
    copy->m_district = static_cast<const DistrictTypeData*>(data)->m_district;
    return copy;
}

// Linux XP2 RVA 0x20ef4d0
bool DistrictMatchesRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data) return false;
    const auto* requirementData = static_cast<const DistrictTypeData*>(data);
    if (analysis.DistrictInstance) {
        return analysis.DistrictInstance->GetType() == requirementData->m_district;
    }
    const auto district = analysis.District;
    if (district != static_cast<DistrictTypes>(-1)) return district == requirementData->m_district;
    return false;
}

} // namespace GameCore::AI

namespace Platform {
long strtol(const char*, char**, int);
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef590
GameRequirementAnalysis::DataPtr NearCultureBorderRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    CultureBorderData* data = nullptr;
    const auto distanceIt = arguments.find("AllowedDistance");
    const auto numberIt = arguments.find("NumUnits");
    if (distanceIt != arguments.end() && numberIt != arguments.end()) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            905, 0x33, 0) CultureBorderData;
        data->m_rangeToBorder = static_cast<int>(
            Platform::strtol(distanceIt->second.c_str(), nullptr, 10));
        data->m_numberNeeded = static_cast<int>(
            Platform::strtol(numberIt->second.c_str(), nullptr, 10));
    }
    return data;
}

// Linux XP2 RVA 0x20ef700
bool NearCultureBorderRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Player != nullptr && analysis.Opponent != PlayerTypes::NO_PLAYER && data != nullptr) {
        int numUnitsInRange = 0;
        const auto* borderData = static_cast<const CultureBorderData*>(data);
        const auto* const map = Context::Globals::GetMap();
        const auto ownerId = analysis.Player->GetID();
        const auto& knownArmy = analysis.Player->GetTargets().GetKnowledgeBase().GetArmyKnowledge(
            analysis.Opponent);
        for (const auto& unitTypeKnowledge : knownArmy) {
            for (const auto& unitKnowledge : unitTypeKnowledge) {
                if (unitKnowledge.TurnsSinceObservation <= 2) {
                    const GameCore::PlotCoord& location = unitKnowledge.Location;
                    HEXVec_i hexLoc(location.x, location.y);
                    bool inRange = false;
                    // Linux XP2 RVA 0x20f2e30
                    auto enumerateNeighborhood = [&inRange, map, ownerId](const HEXVec_i& point) {
                        inRange |= map->GetPlot(point.i, point.j) &&
                            map->GetPlot(point.i, point.j)->GetOwner() == ownerId;
                    };
                    Hex::EnumerateNeighborhood(hexLoc, static_cast<unsigned>(borderData->m_rangeToBorder),
                                               enumerateNeighborhood);
                    if (inRange) ++numUnitsInRange;
                }
            }
        }
        if (numUnitsInRange >= borderData->m_numberNeeded) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20ef9e0
GameRequirementAnalysis::DataPtr NearCultureBorderRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        954, 0x33, 0) CultureBorderData;
    copy->m_rangeToBorder = static_cast<const CultureBorderData*>(data)->m_rangeToBorder;
    copy->m_numberNeeded = static_cast<const CultureBorderData*>(data)->m_numberNeeded;
    return copy;
}

// Linux XP2 RVA 0x20efac0
GameRequirementAnalysis::DataPtr OpponentPromotionClassRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    PromotionClassData* data = nullptr;
    const auto promotionClassIt = arguments.find("UnitPromotionClass");
    if (promotionClassIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            997, 0x33, 0) PromotionClassData;
        data->m_promotionClass = promotionClassIt->second.c_str();
    }
    return data;
}

// Linux XP2 RVA 0x20efc30
GameRequirementAnalysis::DataPtr OpponentPromotionClassRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1021, 0x33, 0) PromotionClassData;
    copy->m_promotionClass = static_cast<const PromotionClassData*>(data)->m_promotionClass;
    return copy;
}

// Linux XP2 RVA 0x20efbd0
bool OpponentPromotionClassRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data || analysis.Unit1 == static_cast<UnitTypes>(-1)) return false;
    const auto* row = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
    return row && row->GetPromotionClass() == static_cast<const PromotionClassData*>(data)->m_promotionClass;
}

// Linux XP2 RVA 0x20efcc0
GameRequirementAnalysis::DataPtr OpponentUnitTypeRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto typeIt = arguments.find("UnitType");
    if (typeIt == arguments.end()) return nullptr;

    const auto& unitDefinitions = Definitions::GetUnitDefinitions();
    const auto unitDefinition = std::find_if(unitDefinitions.begin(), unitDefinitions.end(),
        [typeIt](const Definition::Unit* const& unit) {
            return typeIt->second == unit->GetUnitType();
        });
    if (unitDefinition == unitDefinitions.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1042, 0x33, 0) UnitTypeData;
    data->m_unitType = UnitTypes((*unitDefinition)->GetCollectionIndex());
    return data;
}

// Linux XP2 RVA 0x20efe00
bool OpponentUnitTypeRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, GameRequirementAnalysis::DataPtr data, AiMapChanges&) const {
    if (data) return analysis.Unit1 == static_cast<const UnitTypeData*>(data)->m_unitType;
    return false;
}

// Linux XP2 RVA 0x20efe20
GameRequirementAnalysis::DataPtr OpponentUnitTypeRequirement::clone(
    GameRequirementAnalysis::DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1061, 0x33, 0) UnitTypeData;
    copy->m_unitType = static_cast<const UnitTypeData*>(data)->m_unitType;
    return copy;
}

// Linux XP2 RVA 0x20efe70
GameRequirementAnalysis::DataPtr OpponentUnitDomainRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    UnitDomainData* data = nullptr;
    const auto domainIt = arguments.find("UnitDomain");
    if (domainIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1073, 0x33, 0) UnitDomainData;
        data->m_domainHash = Utilities::MakeHash(domainIt->second.c_str());
    }
    return data;
}

// Linux XP2 RVA 0x20eff50
bool OpponentUnitDomainRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (data) {
        const auto* row = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
        return row->GetDomainHash() == static_cast<const UnitDomainData*>(data)->m_domainHash;
    }
    return false;
}

// Linux XP2 RVA 0x20eff90
GameRequirementAnalysis::DataPtr OpponentUnitDomainRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1092, 0x33, 0) UnitDomainData;
    copy->m_domainHash = static_cast<const UnitDomainData*>(data)->m_domainHash;
    return copy;
}

// Linux XP2 RVA 0x20f0110
GameRequirementAnalysis::DataPtr PlotDistrictTagRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    DistrictTagData* data = nullptr;
    const auto tagIt = arguments.find("Tag");
    if (tagIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1158, 0x33, 0) DistrictTagData;
        data->m_tag = tagIt->second.c_str();
    }
    return data;
}

// Linux XP2 RVA 0x20f0220
bool PlotDistrictTagRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (!analysis.Plot) return false;

    const auto districtType = analysis.Plot->GetCityAttributes().GetDistrictType();
    if (!baseData || districtType == static_cast<GameCore::DistrictTypes>(-1)) return false;

    const String::Basic& neededTag = static_cast<const DistrictTagData*>(baseData)->m_tag;
    const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
    const auto* district = districtDefinitions.At(
        static_cast<unsigned int>(analysis.Plot->GetCityAttributes().GetDistrictType()));
    const unsigned int districtTypeHash = district->GetTypeHash();
    const auto* tags = Context::Globals::GetTags();
    return tags->HasTag(districtTypeHash, neededTag.c_str());
}

// Linux XP2 RVA 0x20f02c0
GameRequirementAnalysis::DataPtr PlotDistrictTagRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1177, 0x33, 0) DistrictTagData;
    copy->m_tag = static_cast<const DistrictTagData*>(data)->m_tag;
    return copy;
}

// Linux XP2 RVA 0x20f0350
GameRequirementAnalysis::DataPtr PlotDistrictTypeRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto districtIt = arguments.find("DistrictType");
    if (districtIt == arguments.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1189, 0x33, 0) DistrictTypeData;
    const auto& districtDefinitions = GameCore::Definitions::GetDistrictDefinitions();
    const auto districtType = std::find_if(districtDefinitions.begin(), districtDefinitions.end(),
        // Linux XP2 RVA 0x20f2f00
        [&districtIt](const GameCore::Definition::District* const& district) {
            return districtIt->second == district->GetDistrictType();
        });
    if (districtType != districtDefinitions.end())
        data->m_district = static_cast<DistrictTypes>((*districtType)->GetCollectionIndex());
    return data;
}

// Linux XP2 RVA 0x20f0500
GameRequirementAnalysis::DataPtr PlotDistrictTypeRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1216, 0x33, 0) DistrictTypeData;
    copy->m_district = static_cast<const DistrictTypeData*>(data)->m_district;
    return copy;
}

// Linux XP2 RVA 0x20f04a0
bool PlotDistrictTypeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictTypeData*>(baseData);
    if (!analysis.Plot) return false;
    const auto district = analysis.Plot->GetCityAttributes().GetDistrictType();
    return data && district != static_cast<DistrictTypes>(-1) &&
           analysis.Plot->GetCityAttributes().GetDistrictType() == data->m_district;
}

// Linux XP2 RVA 0x20f0550
GameRequirementAnalysis::DataPtr PlotFeatureRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto featureIt = arguments.find("FeatureType");
    if (featureIt == arguments.end()) return nullptr;

    const auto& featureDefinitions = Definitions::GetFeatureDefinitions();
    const auto featureType = std::find_if(featureDefinitions.begin(), featureDefinitions.end(),
        // Linux XP2 RVA 0x20f2f70
        [featureIt](const Definition::Feature* const& feature) {
            return featureIt->second == feature->GetFeatureType();
        });
    if (featureType == featureDefinitions.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1236, 0x33, 0) FeatureData;
    data->m_feature = FeatureTypes((*featureType)->GetCollectionIndex());
    return data;
}

// Linux XP2 RVA 0x20f06d0
GameRequirementAnalysis::DataPtr PlotFeatureRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1255, 0x33, 0) FeatureData;
    copy->m_feature = static_cast<const FeatureData*>(data)->m_feature;
    return copy;
}

// Linux XP2 RVA 0x20f0690
bool PlotFeatureRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Plot != nullptr && data != nullptr) {
        const FeatureTypes& neededFeature = static_cast<const FeatureData*>(data)->m_feature;
        return analysis.Plot->GetFeature().GetType() == neededFeature;
    }
    return false;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0720
GameRequirementAnalysis::DataPtr PlayerGaveInfluenceRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    InfluenceTypeData* data = nullptr;
    const auto tokensIt = arguments.find("MinimumTokens");
    if (tokensIt != arguments.end()) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1267, 0x33, 0) InfluenceTypeData;
        GameEffects::LexicalConversion::Convert(tokensIt->second, data->m_requiredAmount);
    }
    return data;
}

// Linux XP2 RVA 0x20f07f0
bool PlayerGaveInfluenceRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Opponent != GameCore::PlayerTypes::NO_PLAYER && analysis.Player != nullptr && data != nullptr) {
        const int& influenceNeeded = static_cast<const InfluenceTypeData*>(data)->m_requiredAmount;
        const GameCore::Player::Instance& opponent =
            GameCore::Player::Manager::GetInstance().GetPlayer(analysis.Opponent);
        return influenceNeeded <=
            opponent.GetInfluence().GetTokensReceived(analysis.Player->GetID()) + analysis.Count;
    }
    return false;
}

// Linux XP2 RVA 0x20f0860
GameRequirementAnalysis::DataPtr PlayerGaveInfluenceRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1286, 0x33, 0) InfluenceTypeData;
    copy->m_requiredAmount = static_cast<const InfluenceTypeData*>(data)->m_requiredAmount;
    return copy;
}

// Linux XP2 RVA 0x20f0ab0
GameRequirementAnalysis::DataPtr PlotHasImprovement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0ac0
bool PlotHasImprovement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges& changes) const {
    if (analysis.Plot) {
        const int plotIndex = analysis.Plot->GetIndex();
        const auto change = std::find_if(changes.begin(), changes.end(),
            // Linux XP2 RVA 0x20f2ff0
            [plotIndex](const AiMapChange& change) {
                return change.PlotIndex == plotIndex;
            });
        if (change != changes.end() && change->AddedImprovement != static_cast<ImprovementTypes>(-1)) return true;
        return analysis.Plot->GetImprovementType() != static_cast<ImprovementTypes>(-1);
    }
    return false;
}

// Linux XP2 RVA 0x20f0b70
GameRequirementAnalysis::DataPtr PlotImprovementTagRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    ImprovementTagData* data = nullptr;
    const auto tagIt = arguments.find("Tag");
    if (tagIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1382, 0x33, 0) ImprovementTagData;
        data->m_tag = tagIt->second.c_str();
    }
    return data;
}

// Linux XP2 RVA 0x20f0c80
bool PlotImprovementTagRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (!analysis.Plot) return false;

    const auto improvementType = analysis.Plot->GetImprovementType();
    if (!baseData || improvementType == static_cast<GameCore::ImprovementTypes>(-1)) return false;

    const String::Basic& neededTag = static_cast<const ImprovementTagData*>(baseData)->m_tag;
    const auto& improvementDefinitions = Definitions::GetImprovementDefinitions();
    const auto* improvement = improvementDefinitions.At(
        static_cast<unsigned int>(analysis.Plot->GetImprovementType()));
    const unsigned int improvementTypeHash = improvement->GetTypeHash();
    const auto* tags = Context::Globals::GetTags();
    return tags->HasTag(improvementTypeHash, neededTag.c_str());
}

// Linux XP2 RVA 0x20f0d10
GameRequirementAnalysis::DataPtr PlotImprovementTagRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1401, 0x33, 0) ImprovementTagData;
    copy->m_tag = static_cast<const ImprovementTagData*>(data)->m_tag;
    return copy;
}

// Linux XP2 RVA 0x20f0da0
GameRequirementAnalysis::DataPtr PlotImprovementTypeRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto improvementIt = arguments.find("ImprovementType");
    if (improvementIt == arguments.end()) return nullptr;

    const auto& improvementDefinitions = Definitions::GetImprovementDefinitions();
    const auto& improvementType = std::find_if(
        improvementDefinitions.begin(), improvementDefinitions.end(),
        [improvementIt](const Definition::Improvement* const& improvement) {
            return improvementIt->second == improvement->GetImprovementType();
        });
    if (improvementType == improvementDefinitions.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1421, 0x33, 0) ImprovementTypeData;
    data->m_improvement = static_cast<ImprovementTypes>(
        (*improvementType)->GetCollectionIndex());
    return data;
}

// Linux XP2 RVA 0x20f0ee0
bool PlotImprovementTypeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ImprovementTypeData*>(baseData);
    return data && analysis.Plot && analysis.Plot->GetImprovementType() != static_cast<ImprovementTypes>(-1) &&
           analysis.Plot->GetImprovementType() == data->m_improvement;
}

// Linux XP2 RVA 0x20f0f30
GameRequirementAnalysis::DataPtr PlotImprovementTypeRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1440, 0x33, 0) ImprovementTypeData;
    copy->m_improvement = static_cast<const ImprovementTypeData*>(data)->m_improvement;
    return copy;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0f80
GameRequirementAnalysis::DataPtr PlotAppealBetween::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList& newArguments) const {
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1448, 0x33, 0) AppealData;
    const GameEffects::ArgumentProcessor processor(newArguments, {});
    data->m_minAppeal = processor.GetNumericValue("MinimumAppeal", -10).AsInt();
    data->m_maxAppeal = processor.GetNumericValue("MaximumAppeal", 100).AsInt();
    return data;
}

// Linux XP2 RVA 0x20f10c0
bool PlotAppealBetween::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* appealData = static_cast<const AppealData*>(baseData);
    if (!appealData || !analysis.Plot) return false;
    return analysis.Plot->GetAppeal() >= appealData->m_minAppeal &&
           analysis.Plot->GetAppeal() <= appealData->m_maxAppeal;
}

// Linux XP2 RVA 0x20f1110
GameRequirementAnalysis::DataPtr PlotAppealBetween::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1467, 0x33, 0) AppealData;
    copy->m_minAppeal = static_cast<const AppealData*>(data)->m_minAppeal;
    copy->m_maxAppeal = static_cast<const AppealData*>(data)->m_maxAppeal;
    return copy;
}

// Linux XP2 RVA 0x20f11d0
GameRequirementAnalysis::DataPtr PlotResourceClassRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    ResourceClassData* data = nullptr;
    const auto resourceIt = arguments.find("ResourceClassType");
    if (resourceIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1508, 0x33, 0) ResourceClassData;
        data->m_resourceClass = resourceIt->second.c_str();
    }
    return data;
}

// Linux XP2 RVA 0x20f12e0
bool PlotResourceClassRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Plot != nullptr && analysis.Plot->GetResourceType() != ResourceTypes::NO_RESOURCE &&
        data != nullptr) {
        const auto& defs = Definitions::GetResourceDefinitions();
        String::Basic matchingResource = static_cast<const ResourceClassData*>(data)->m_resourceClass;
        return std::strcmp(matchingResource.c_str(),
            defs.At(unsigned(analysis.Plot->GetResourceType()))->GetResourceClassType()) == 0;
    }
    return false;
}

// Linux XP2 RVA 0x20f13a0
GameRequirementAnalysis::DataPtr PlotResourceClassRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1528, 0x33, 0) ResourceClassData;
    copy->m_resourceClass = static_cast<const ResourceClassData*>(data)->m_resourceClass;
    return copy;
}

// Linux XP2 RVA 0x20f1430
GameRequirementAnalysis::DataPtr PlotImprovedResourceClassRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    ResourceClassData* data = nullptr;
    const auto resourceIt = arguments.find("ResourceClassType");
    if (resourceIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1540, 0x33, 0) ResourceClassData;
        data->m_resourceClass = resourceIt->second.c_str();
    }
    return data;
}

// Linux XP2 RVA 0x20f1540
bool PlotImprovedResourceClassRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (!analysis.Plot || !analysis.Player) return false;

    const GameCore::ResourceTypes visibleResource = analysis.Player->GetResources().GetVisibleResource(
        analysis.Plot->GetResourceType());
    if (visibleResource == static_cast<GameCore::ResourceTypes>(-1) || !baseData) return false;

    const auto& definitions = GameCore::Definitions::GetResourceDefinitions();
    const String::Basic matchingResource = static_cast<const ResourceClassData*>(baseData)->m_resourceClass;
    return std::strcmp(matchingResource.c_str(),
        definitions.At(static_cast<unsigned int>(analysis.Plot->GetResourceType()))->GetResourceClassType()) == 0;
}

// Linux XP2 RVA 0x20f1620
GameRequirementAnalysis::DataPtr PlotImprovedResourceClassRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1561, 0x33, 0) ResourceClassData;
    copy->m_resourceClass = static_cast<const ResourceClassData*>(data)->m_resourceClass;
    return copy;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20f16b0
GameRequirementAnalysis::DataPtr PlotResourceTagRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    ResourceTagData* data = nullptr;
    const auto tagIt = arguments.find("Tag");
    if (tagIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1573, 0x33, 0) ResourceTagData;
        data->m_tag = tagIt->second.c_str();
    }
    return data;
}

// Linux XP2 RVA 0x20f17c0
bool PlotResourceTagRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (!analysis.Plot) return false;

    const auto resourceType = analysis.Plot->GetResourceType();
    if (!baseData || resourceType == static_cast<GameCore::ResourceTypes>(-1)) return false;

    const String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII>& neededTag =
        static_cast<const ResourceTagData*>(baseData)->m_tag;
    const auto& resourceDefinitions = Definitions::GetResourceDefinitions();
    const auto* resource = resourceDefinitions.At(
        static_cast<unsigned int>(analysis.Plot->GetResourceType()));
    const unsigned int resourceTypeHash = resource->GetTypeHash();
    const auto* tags = Context::Globals::GetTags();
    return tags->HasTag(resourceTypeHash, neededTag.c_str());
}

// Linux XP2 RVA 0x20f1850
GameRequirementAnalysis::DataPtr PlotResourceTagRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1592, 0x33, 0) ResourceTagData;
    copy->m_tag = static_cast<const ResourceTagData*>(data)->m_tag;
    return copy;
}

// Linux XP2 RVA 0x20f18e0
GameRequirementAnalysis::DataPtr PlotResourceTypeRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto resourceIt = arguments.find("ResourceType");
    if (resourceIt == arguments.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1604, 0x33, 0) ResourceTypeData;

    const auto& resourceDefinitions = Definitions::GetResourceDefinitions();
    const auto& resourceType = std::find_if(
        resourceDefinitions.begin(), resourceDefinitions.end(),
        // Linux XP2 RVA 0x20f3070
        [resourceIt](const Definition::Resource* const& resource) {
            return resourceIt->second == resource->GetResourceType();
        });
    if (resourceType != resourceDefinitions.end()) {
        data->m_resource = static_cast<ResourceTypes>((*resourceType)->GetCollectionIndex());
    } else {
        data->m_resource = static_cast<ResourceTypes>(-1);
        if (auto* log = Context::Globals::GetLogging()->GetLogFile(0xfb86ecbfu)) {
            log->Message("PlotResourceTypeRequirement: Could not find definition for resource %s",
                         resourceIt->second.c_str());
        }
    }
    return data;
}

// Linux XP2 RVA 0x20f1ac0
GameRequirementAnalysis::DataPtr PlotResourceTypeRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1639, 0x33, 0) ResourceTypeData;
    copy->m_resource = static_cast<const ResourceTypeData*>(data)->m_resource;
    return copy;
}

// Linux XP2 RVA 0x20f1a70
bool PlotResourceTypeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ResourceTypeData*>(baseData);
    if (!analysis.Plot) return false;
    const auto resource = analysis.Plot->GetResourceType();
    if (data) return resource != static_cast<ResourceTypes>(-1) &&
           analysis.Plot->GetResourceType() == data->m_resource;
    return false;
}

// Linux XP2 RVA 0x20f1b80
GameRequirementAnalysis::DataPtr PlotTerrainMatchRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    TerrainTypeData* data = nullptr;
    const auto terrainIt = arguments.find("TerrainType");
    if (terrainIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1665, 0x33, 0) TerrainTypeData;
        const auto* terrain = Definitions::GetTerrainDefinitions().Find(
            Utilities::MakeHash(terrainIt->second.c_str()));
        data->m_terrain = terrain ? TerrainTypes(terrain->GetCollectionIndex()) : TerrainTypes(-1);
    }
    return data;
}

// Linux XP2 RVA 0x20f1cc0
GameRequirementAnalysis::DataPtr PlotTerrainMatchRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1691, 0x33, 0) TerrainTypeData;
    copy->m_terrain = static_cast<const TerrainTypeData*>(data)->m_terrain;
    return copy;
}

// Linux XP2 RVA 0x20f1c90
bool PlotTerrainMatchRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Plot != nullptr && data != nullptr) {
        const auto* classData = static_cast<const TerrainTypeData*>(data);
        return analysis.Plot->GetTerrainType() == classData->m_terrain;
    }
    return false;
}

// Linux XP2 RVA 0x20f1e10
GameRequirementAnalysis::DataPtr UnitPromotionClassMatchesRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    PromotionClassData* data = nullptr;
    const auto classIt = arguments.find("UnitPromotionClass");
    if (classIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1726, 0x33, 0) PromotionClassData;
        data->m_promotionClass = classIt->second.c_str();
    }
    return data;
}

// Linux XP2 RVA 0x20f1fa0
GameRequirementAnalysis::DataPtr UnitPromotionClassMatchesRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1755, 0x33, 0) PromotionClassData;
    copy->m_promotionClass = static_cast<const PromotionClassData*>(data)->m_promotionClass;
    return copy;
}

// Linux XP2 RVA 0x20f1f20
bool UnitPromotionClassMatchesRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Unit != nullptr && data != nullptr) {
        const auto* const classData = static_cast<const PromotionClassData*>(data);
        const auto* const unitDef = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit->GetType()));
        if (unitDef && classData) {
            return classData->m_promotionClass.Equals(unitDef->GetPromotionClass());
        }
    } else if (analysis.City != nullptr) {
        return true;
    }
    return false;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20f21d0
GameRequirementAnalysis::DataPtr UnitTagRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1791, 0x33, 0) UnitTagData;
    copy->m_tag = static_cast<const UnitTagData*>(data)->m_tag;
    return copy;
}

// Linux XP2 RVA 0x20f2140
bool UnitTagRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Unit != nullptr && data != nullptr) {
        const auto& neededTag = static_cast<const UnitTagData*>(data)->m_tag;
        const auto* const unitDef = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit->GetType()));
        if (unitDef) {
            const unsigned int unitType = unitDef->GetTypeHash();
            return Context::Globals::GetTags()->HasTag(unitType, neededTag.c_str());
        }
    }
    return false;
}

// Linux XP2 RVA 0x20f2030
GameRequirementAnalysis::DataPtr UnitTagRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    UnitTagData* data = nullptr;
    const auto tagIt = arguments.find("Tag");
    if (tagIt != arguments.end()) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            997, 0x33, 0) UnitTagData;
        data->m_tag = tagIt->second.c_str();
    }
    return data;
}

} // namespace GameCore::AI

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f2260
GameRequirementAnalysis::DataPtr UnitTypeRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto typeIt = arguments.find("UnitType");
    if (typeIt != arguments.end()) {
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1604, 0x33, 0) UnitTypeData;
        const auto& unitDefinitions = Definitions::GetUnitDefinitions();
        const auto unitDefinition = std::find_if(unitDefinitions.begin(), unitDefinitions.end(),
            [typeIt](const Definition::Unit* const& unit) {
                return typeIt->second == unit->GetUnitType();
            });
        if (unitDefinition != unitDefinitions.end()) {
            data->m_unit = UnitTypes((*unitDefinition)->GetCollectionIndex());
        } else {
            data->m_unit = UnitTypes(-1);
            if (auto* log = Context::Globals::GetLogging()->GetLogFile(0xfb86ecbfu))
                log->Message("UnitTypeRequirement: Could not find definition for unit %s",
                    typeIt->second.c_str());
        }
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20f2420
GameRequirementAnalysis::DataPtr UnitTypeRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1838, 0x33, 0) UnitTypeData;
    copy->m_unit = static_cast<const UnitTypeData*>(data)->m_unit;
    return copy;
}

// Linux XP2 RVA 0x20f23f0
bool UnitTypeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Unit != nullptr && data != nullptr) {
        const UnitTypes& neededUnit = static_cast<const UnitTypeData*>(data)->m_unit;
        return analysis.Unit->GetType() == neededUnit;
    }
    return false;
}

} // namespace GameCore::AI

namespace Platform { int strcmp(const char*, const char*); }

namespace String {

// Linux XP2 RVA 0x20f2e80
static bool Equals(const char* left, const char* right) { return Platform::strcmp(left, right) == 0; }

// Linux XP2 RVA 0x20f3400
const bool operator==(const Base<ASCII>::CharType* szLhs, const Base<ASCII>& sRhs) {
    // The string's only member is this pointer.
    return szLhs && Equals(szLhs, reinterpret_cast<const Types::ptr64<const char>&>(sRhs));
}

} // namespace String

using StringMap = std::MSVC2012::unordered_map<std::string, std::string, std::MSVC2012::hash<std::string>,
    std::equal_to<std::string>, std::allocator<std::pair<const std::string, std::string>>>;
template std::string& StringMap::operator[](const std::string&);

#ifndef C6_STD_HASH
using StringHash = std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::string, std::string,
    std::MSVC2012::Detail::_Uhash_compare<std::string, std::MSVC2012::hash<std::string>, std::equal_to<std::string>>,
    std::allocator<std::pair<const std::string, std::string>>, false>>;
// Linux XP2 RVA 0x20f3160
template StringHash::const_iterator StringHash::end() const;
// Linux XP2 RVA 0x20f3150
template StringHash::const_iterator StringHash::find(const std::string&) const;
#endif

namespace GameCore::AI {

// Linux XP2 RVA 0x20f3800
GameRequirementAnalysis::DataPtr GameRequirementAnalysis::clone(DataPtr) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f3810
GameRequirementAnalysis::DataPtr AlwaysMetRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f3820
bool AlwaysMetRequirement::MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return true;
}

// Linux XP2 RVA 0x20f3830
GameRequirementAnalysis::DataPtr IsMetRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f3840
bool IsMetRequirement::MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return true;
}

// Linux XP2 RVA 0x20f3850
GameRequirementAnalysis::DataPtr IsNotMetRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f3860
bool IsNotMetRequirement::MeetsRequirement(
    GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return false;
}

// Linux XP2 RVA 0x20f3870
GameRequirementAnalysis::DataPtr NeverMetRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f3880
bool NeverMetRequirement::MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return false;
}

// Linux XP2 RVA 0x20f3890
GameRequirementAnalysis::DataPtr SetIsMetRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f38a0
bool SetIsMetRequirement::MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return true;
}

// Linux XP2 RVA 0x20f1d10
GameRequirementAnalysis::DataPtr AllianceTradeRouteRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f1d20
bool AllianceTradeRouteRequirement::MeetsRequirement(
    GameModifierAnalysis & analysis, GameRequirementAnalysis::DataPtr,
    AiMapChanges &) const {
    if (!analysis.Player || analysis.Opponent == PlayerTypes::NO_PLAYER) return false;

    for (const auto & city : analysis.Player->GetCities()) {
        for (const auto & connectedCityId : city.GetCityBuildAI().GetTrade()) {
            if (connectedCityId.TradeCity.GetOwner() == analysis.Opponent) return true;
        }
    }

    return false;
}

// Linux XP2 RVA 0x20eeb80
GameRequirementAnalysis::DataPtr CityHasGarrisonRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20eeb90
bool CityHasGarrisonRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    // The AI estimate uses population even when no unit occupies the city.
    return analysis.City && analysis.City->GetPopulation() > 8;
}

// Linux XP2 RVA 0x20eefd0
GameRequirementAnalysis::DataPtr CityHasPantheonRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20eefe0
bool CityHasPantheonRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.City && analysis.Player) return analysis.City->GetOwner() == analysis.Player->GetID();
    return false;
}

// Linux XP2 RVA 0x20ef2c0
GameRequirementAnalysis::DataPtr DeclaredFriendRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef2d0
bool DeclaredFriendRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return false;
    return analysis.Player->GetDiplomacy().HasDeclaredFriendship(analysis.Opponent);
}

// Linux XP2 RVA 0x20ef340
GameRequirementAnalysis::DataPtr HasDelegationRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef350
bool HasDelegationRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return false;
    return analysis.Player->GetDiplomacy().HasDelegationAt(analysis.Opponent);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef550
GameRequirementAnalysis::DataPtr HasDenouncedRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef560
bool HasDenouncedRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return false;
    return analysis.Player->GetDiplomacy().HasDenounced(analysis.Opponent);
}

// Linux XP2 RVA 0x20efa40
GameRequirementAnalysis::DataPtr OpponentIsBarbarianRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20efa50
bool OpponentIsBarbarianRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Opponent != GameCore::PlayerTypes::NO_PLAYER) return GameCore::Context::Globals::GetPlayer(analysis.Opponent).IsBarbarian();
    return true;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20efa70
GameRequirementAnalysis::DataPtr OpponentIsDistrictRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20efa80
bool OpponentIsDistrictRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.DistrictInstance != nullptr;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20efa90
GameRequirementAnalysis::DataPtr OpponentIsFortifiedRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20efaa0
bool OpponentIsFortifiedRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Unit && analysis.Unit->GetFortifyTurns() > 0;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0000
GameRequirementAnalysis::DataPtr PlayerAtPeaceRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0010
bool PlayerAtPeaceRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return false;
    return !analysis.Player->GetDiplomacy().IsAtWarWith(analysis.Opponent);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20effe0
GameRequirementAnalysis::DataPtr PlayerAttackingRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20efff0
bool PlayerAttackingRequirement::MeetsRequirement(GameModifierAnalysis&, DataPtr, AiMapChanges&) const {
    return true;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20f08b0
GameRequirementAnalysis::DataPtr PlayerGaveMostInfluenceRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f08c0
bool PlayerGaveMostInfluenceRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Opponent == GameCore::PlayerTypes::NO_PLAYER || !analysis.Player) return false;
    const GameCore::Player::Instance& opponent =
        GameCore::Player::Manager::GetInstance().GetPlayer(analysis.Opponent);
    return opponent.GetInfluence().GetMostTokensReceived() <
        opponent.GetInfluence().GetTokensReceived(analysis.Player->GetID()) + analysis.Count;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20f09b0
GameRequirementAnalysis::DataPtr PlayerHasPantheonRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f09c0
bool PlayerHasPantheonRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Player) return analysis.Player->GetID() == analysis.Opponent;
    return false;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0940
GameRequirementAnalysis::DataPtr PlayerInGoldenAgeRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0950
bool PlayerInGoldenAgeRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player) return false;
    const GameCore::Game::Eras& gameEras = GameCore::Game::Eras::Get();
    return gameEras.HasGoldenAge(analysis.Player->GetID()) ||
        gameEras.HasHeroicGoldenAge(analysis.Player->GetID());
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0040
GameRequirementAnalysis::DataPtr PlayerIsBarbarianRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0050
bool PlayerIsBarbarianRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Player && analysis.Player->IsBarbarian();
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0070
GameRequirementAnalysis::DataPtr PlayerIsMinorCivRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0080
bool PlayerIsMinorCivRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Player && !analysis.Player->IsMajor() && !analysis.Player->IsBarbarian();
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f00b0
GameRequirementAnalysis::DataPtr PlayerIsReligionFounderRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f00c0
bool PlayerIsReligionFounderRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Religion == GameCore::ReligionTypes::NO_RELIGION) return true;
    if (!analysis.Player) return false;
    return analysis.Player->GetReligion().IsReligionCreatedBy(
        analysis.Religion, analysis.Player->GetID());
}

} // namespace GameCore::AI

#include <functional>

namespace GameCore::AI {

// Linux XP2 RVA 0x20eda20
GameRequirementAnalysis::DataPtr PlotAdjacentToCoastRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20eda30
bool PlotAdjacentToCoastRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Plot) {
        const auto& map = Context::Globals::GetMap();
        bool hasNeighborCoast = false;
        // Linux XP2 RVA 0x20f2740
        const auto checkForDistrictFcn =
            [&hasNeighborCoast](const Map::Plot::Instance* plot) {
                if (plot->IsShallowWater()) hasNeighborCoast = true;
            };
        map->IterateRing(analysis.Plot, 1, checkForDistrictFcn);
        if (hasNeighborCoast) return true;
    }
    return false;
}

} // namespace GameCore::AI

#include <functional>

namespace GameCore::AI {

// Linux XP2 RVA 0x20edae0
GameRequirementAnalysis::DataPtr PlotAdjacentToLakeRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20edaf0
bool PlotAdjacentToLakeRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Plot) {
        const auto& map = Context::Globals::GetMap();
        bool hasNeighborLake = false;
        // Linux XP2 RVA 0x20f2830
        const auto checkForDistrictFcn =
            [&hasNeighborLake](const Map::Plot::Instance* plot) {
                if (plot->IsLake()) hasNeighborLake = true;
            };
        map->IterateRing(analysis.Plot, 1, checkForDistrictFcn);
        if (hasNeighborLake) return true;
    }
    return false;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee0b0
GameRequirementAnalysis::DataPtr PlotAdjacentToOwnerRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ee0c0
bool PlotAdjacentToOwnerRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Player && analysis.Unit) {
        if (analysis.Unit1 != static_cast<GameCore::UnitTypes>(-1)) {
            const auto& units = analysis.Player->GetUnits();
            for (const auto& unit : units) {
                if (unit.GetType() == analysis.Unit1 && unit.GetAiController() == -1) {
                    return false;
                }
            }
        }

        if (analysis.Unit->GetAiController() != -1) {
            const auto* controllingTree = analysis.Player->GetBehaviorTreeManager().FindById(
                analysis.Unit->GetAiController());
            if (controllingTree && controllingTree->GetOperation()) return true;
        }
    }
    return analysis.Player != nullptr;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee5f0
GameRequirementAnalysis::DataPtr PlotAdjacentToRiverRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ee600
bool PlotAdjacentToRiverRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Plot) return analysis.Plot->IsRiver();

    if (analysis.DistrictInstance) {
        const auto* pkPlot = analysis.DistrictInstance->GetPlot();
        if (pkPlot) return pkPlot->IsRiver();
    } else if (analysis.City) {
        const auto* pkPlot = analysis.City->GetPlot();
        if (pkPlot) return pkPlot->IsRiver();
    }
    return false;
}

// Linux XP2 RVA 0x20f09f0
GameRequirementAnalysis::DataPtr PlotHasDistrict::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0a00
bool PlotHasDistrict::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges& changes) const {
    if (analysis.Plot) {
        const int plotIndex = analysis.Plot->GetIndex();
        const auto change = std::find_if(changes.begin(), changes.end(),
            // Linux XP2 RVA 0x20f2fe0
            [plotIndex](const AiMapChange& change) {
                return change.PlotIndex == plotIndex;
            });
        if (change != changes.end() && change->AddedDistrict != static_cast<DistrictTypes>(-1)) return true;
        return analysis.Plot->GetCityAttributes().GetDistrictType() != static_cast<DistrictTypes>(-1);
    }
    return false;
}

// Linux XP2 RVA 0x20f1170
GameRequirementAnalysis::DataPtr PlotIsCoastRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f1180
bool PlotIsCoastRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Plot && analysis.Plot->IsShallowWater();
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20f11a0
GameRequirementAnalysis::DataPtr PlotIsHillsRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f11b0
bool PlotIsHillsRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Plot && analysis.Plot->IsHills();
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1b10
GameRequirementAnalysis::DataPtr PlotResourceVisibleRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f1b20
bool PlotResourceVisibleRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Plot || !analysis.Player) return false;

    return Context::Globals::GetMap()->GetPlayerVisibility().GetRevealedResourceType(analysis.Player->GetID(), analysis.Plot->GetIndex()) !=
           static_cast<GameCore::ResourceTypes>(0);
}

} // namespace GameCore::AI
