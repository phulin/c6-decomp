#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2Maintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/BuildingPower.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/ProjectBuilding.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamDefinition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamRequirement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/CityTradeConnection.auto.inl"

namespace Serialization {

static const int CurrentVersion = 10;

// Linux XP2 RVA 0x28bdf70
OStream& operator<<(OStream& stream, const GameCore::City::FreePowerSource& value) {
    stream << CurrentVersion;
    stream << value.m_xAmount;
    stream << value.m_eSource;
    stream << value.m_iNumUniqueSources;
    stream << value.m_kLocation;
    return stream;
}

// Linux XP2 RVA 0x28be070
OStream& operator<<(OStream& stream, const GameCore::City::TemporaryPowerSource& value) {
    stream << CurrentVersion;
    stream << value.m_xAmount;
    stream << value.m_eSource;
    stream << value.m_kFromCity;
    return stream;
}

// Linux XP2 RVA 0x28be120
OStream& operator<<(OStream& stream, const GameCore::City::RequiredPowerSource& value) {
    stream << CurrentVersion;
    stream << value.m_xAmount;
    stream << value.m_eBuildingSource;
    stream << value.m_eProjectSource;
    return stream;
}

// Linux XP2 RVA 0x28be170
IStream& operator>>(IStream& stream, GameCore::City::RequiredPowerSource& value) {
    int version;
    stream >> version;
    stream >> value.m_xAmount;
    stream >> value.m_eBuildingSource;
    stream >> value.m_eProjectSource;
    return stream;
}

// Linux XP2 RVA 0x28be1c0
OStream& operator<<(OStream& stream, const GameCore::City::GeneratedPowerSource& value) {
    stream << CurrentVersion;
    stream << value.m_xAmount;
    stream << value.m_eSource;
    stream << value.m_xSourceConsumed;
    stream << value.m_kToCity;
    stream << value.m_kLocation;
    return stream;
}

// Linux XP2 RVA 0x28bdfd0
IStream& operator>>(IStream& stream, GameCore::City::FreePowerSource& value) {
    int version;
    stream >> version;
    stream >> value.m_xAmount;
    stream >> value.m_eSource;
    ReadVersioned(stream, value.m_iNumUniqueSources, version, 7, 0);
    ReadVersioned(stream, value.m_kLocation, version, 9, GameCore::PlotCoord());
    return stream;
}

// Linux XP2 RVA 0x28be220
IStream& operator>>(IStream& stream, GameCore::City::GeneratedPowerSource& value) {
    int version;
    stream >> version;
    stream >> value.m_xAmount;
    stream >> value.m_eSource;
    ReadVersioned(stream, value.m_xSourceConsumed, version, 9, 0);
    stream >> value.m_kToCity;
    ReadVersioned(stream, value.m_kLocation, version, 9, GameCore::PlotCoord());
    return stream;
}

// Linux XP2 RVA 0x28be2d0
OStream& operator<<(OStream& stream, const GameCore::City::Power& value) {
    stream << CurrentVersion;
    stream << value.m_xFreePower;
    stream << value.m_xTemporaryPower;
    stream << value.m_xRequiredPowerTotal;
    stream << value.m_xRequiredPowerFromModifiers;
    stream << value.m_bEverGeneratedPower;
    stream << value.m_iTurnLastNotifiedNeedPower;
    stream << value.m_vFreePowerSources;
    stream << value.m_vTemporaryPowerSources;
    stream << value.m_vRequiredPowerSources;
    stream << value.m_vGeneratedPowerSources;
    stream << value.m_iModifiedFreePower;
    return stream;
}

// Linux XP2 RVA 0x28be390
IStream& operator>>(IStream& stream, GameCore::City::Power& value) {
    value.InitializeLists();

    int version;
    stream >> version;
    stream >> value.m_xFreePower;
    stream >> value.m_xTemporaryPower;
    ReadVersioned(stream, value.m_xRequiredPowerTotal, version, 2, 0);
    ReadVersioned(stream, value.m_xRequiredPowerFromModifiers, version, 3, 0);
    ReadVersioned(stream, value.m_bEverGeneratedPower, version, 4, 0);
    ReadVersioned(stream, value.m_iTurnLastNotifiedNeedPower, version, 5, 0);
    ReadVersioned(stream, value.m_vFreePowerSources, version, 6, value.m_vFreePowerSources);
    ReadVersioned(stream, value.m_vTemporaryPowerSources, version, 6, value.m_vTemporaryPowerSources);
    ReadVersioned(stream, value.m_vRequiredPowerSources, version, 6, value.m_vRequiredPowerSources);
    ReadVersioned(stream, value.m_vGeneratedPowerSources, version, 8, value.m_vGeneratedPowerSources);
    ReadVersioned(stream, value.m_iModifiedFreePower, version, 10, 0);
    return stream;
}

} // namespace Serialization

namespace GameCore::City {

// Linux XP2 RVA 0x28be590
Power::Power()
    : m_xFreePower(0),
      m_xTemporaryPower(0),
      m_xRequiredPowerTotal(0),
      m_xRequiredPowerFromModifiers(0),
      m_bEverGeneratedPower(false),
      m_iTurnLastNotifiedNeedPower(0),
      m_iModifiedFreePower(0) {}

// Linux XP2 RVA 0x28be6e0
void Power::DoTurnActivate() {
    RecalculatePower();
}

// Linux XP2 RVA 0x28bec20
bool Power::IsFullyPowered() const {
    if (GetMissingPower() > GameCore::FixedPoint(0)) return IsFullyPoweredByActiveProject();
    return true;
}

// Linux XP2 RVA 0x28bee50
void Power::ChangeFreePower(GameCore::FixedPoint xFreePower,
    GameCore::FreePowerSourceTypes eSource, GameCore::PlotCoord kLocation) {
    if (xFreePower != GameCore::FixedPoint(0)) {
        const int iSource = static_cast<int>(eSource);
        m_xFreePower += xFreePower;
        if (!(m_xFreePower >= GameCore::FixedPoint(0))) {
            m_xFreePower = 0;
        }

        GameCore::City::FreePowerSource * pkFound = eastl::find_if(
            m_vFreePowerSources.begin(), m_vFreePowerSources.end(),
            [iSource, kLocation](GameCore::City::FreePowerSource & kSource) {
                return static_cast<int>(kSource.m_eSource) == iSource
                    && kSource.m_kLocation == kLocation;
            });
        if (pkFound != nullptr && pkFound != m_vFreePowerSources.end()) {
            pkFound->m_xAmount += xFreePower;
            const bool bAddedSource = xFreePower > GameCore::FixedPoint(0);
            const int iUniqueSourceCount = pkFound->m_iNumUniqueSources;
            pkFound->m_iNumUniqueSources = iUniqueSourceCount + 2 * bAddedSource - 1;
            if (!(pkFound->m_xAmount >= GameCore::FixedPoint(0))) {
                pkFound->m_xAmount = 0;
            }
            if (pkFound->m_iNumUniqueSources < 0) {
                pkFound->m_iNumUniqueSources = 0;
            }
        } else {
            GameCore::City::FreePowerSource kNewSource(
                xFreePower, eSource, 1, kLocation);
            if (!(kNewSource.m_xAmount >= GameCore::FixedPoint(0))) {
                kNewSource.m_xAmount = 0;
            }
            if (kNewSource.m_iNumUniqueSources < 0) {
                kNewSource.m_iNumUniqueSources = 0;
            }
            m_vFreePowerSources.push_back(kNewSource);
        }

        RecalculatePower();
    }
    return;
}

// Linux XP2 RVA 0x28bf0a0
void Power::ChangeTemporaryPower(GameCore::FixedPoint xTemporaryPower,
    GameCore::ResourceTypes eSource, GameCore::FixedPoint xSourceConsumed,
    GameCore::Player::CityID kFromCity, GameCore::PlotCoord kFromLocation) {
    if (!kFromCity.IsValid() || !kFromLocation.IsValid()) {
        return;
    }

    if (!(xTemporaryPower != GameCore::FixedPoint(0))) {
        return;
    }

    m_xTemporaryPower += xTemporaryPower;
    if (!(m_xTemporaryPower >= GameCore::FixedPoint(0))) {
        m_xTemporaryPower = 0;
    }

    GameCore::City::TemporaryPowerSource * pkFound = eastl::find_if(
        m_vTemporaryPowerSources.begin(), m_vTemporaryPowerSources.end(),
        [eSource, kFromCity](GameCore::City::TemporaryPowerSource & kSource) {
            return kSource.m_eSource == eSource && kSource.m_kFromCity == kFromCity;
        });
    if (pkFound != nullptr && pkFound != m_vTemporaryPowerSources.end()) {
        pkFound->m_xAmount += xTemporaryPower;
        if (!(pkFound->m_xAmount >= GameCore::FixedPoint(0))) {
            pkFound->m_xAmount = 0;
        }
    } else {
        GameCore::City::TemporaryPowerSource kNewSource(xTemporaryPower, eSource, kFromCity);
        if (!(kNewSource.m_xAmount >= GameCore::FixedPoint(0))) {
            kNewSource.m_xAmount = 0;
        }
        m_vTemporaryPowerSources.push_back(kNewSource);
    }

    GameCore::City::Instance * pkFromCity = GameCore::City::CManager::EditCity(kFromCity);
    if (pkFromCity != nullptr) {
        pkFromCity->EditPower().ChangeGeneratedPower(xTemporaryPower, eSource,
            xSourceConsumed, GetCity().GetComponentID(), kFromLocation);
    }

    RecalculatePower();
    GameCore::Game::Instance * pkGame = GameCore::Context::Globals::EditGame();
    if (pkGame != nullptr) {
        pkGame->GetSignals().OnCityPowerGeneratedFromResource.Dispatch(m_pCity.get(), eSource);
    }
}

// Linux XP2 RVA 0x28bf570
void Power::ResetTemporaryPower() {
    m_xTemporaryPower = 0;
    auto temporaryIt = m_vTemporaryPowerSources.begin();
    const auto temporaryEnd = m_vTemporaryPowerSources.end();
    for (; temporaryIt != temporaryEnd; ++temporaryIt) {
        temporaryIt->m_xAmount = 0;
    }
    auto generatedIt = m_vGeneratedPowerSources.begin();
    const auto generatedEnd = m_vGeneratedPowerSources.end();
    for (; generatedIt != generatedEnd; ++generatedIt) {
        generatedIt->m_xAmount = 0;
        generatedIt->m_xSourceConsumed = 0;
    }
}

// Linux XP2 RVA 0x28bf620
void Power::ChangeRequiredPowerFromModifiers(GameCore::FixedPoint xRequiredPower) {
    if (!(xRequiredPower != GameCore::FixedPoint(0))) {
        return;
    }

    m_xRequiredPowerFromModifiers += xRequiredPower;
    if (!(m_xRequiredPowerFromModifiers >= GameCore::FixedPoint(0))) {
        m_xRequiredPowerFromModifiers = 0;
    }
    RecalculatePower();
}

// Linux XP2 RVA 0x28bf6a0
bool Power::IsFullyPoweredByActiveProject() const {
    const GameCore::ProjectTypes eActiveProject = GetCity().GetBuildQueue().GetCurrentProductionProject();
    if (eActiveProject == static_cast<GameCore::ProjectTypes>(-1)) {
        return false;
    }

    const GameCore::Definition::Project * pkProjectInfo =
        GameCore::Definitions::GetProjectDefinitions().Find(
            static_cast<unsigned int>(eActiveProject));
    if (pkProjectInfo == nullptr) {
        return false;
    }

    const GameCore::Definition::Project_XP2 * pkProjectXP2Info =
        GameCore::Definitions::GetProject_XP2Definitions().Find(pkProjectInfo->GetProjectTypeHash());
    if (pkProjectXP2Info == nullptr) {
        return false;
    }

    if (pkProjectXP2Info->IsFullyPoweredWhileActive().IsValid()) {
        if (pkProjectXP2Info->IsFullyPoweredWhileActive().Get()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x28be6a0
void Power::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
    InitializeLists();
}

// Linux XP2 RVA 0x28bec70
GameCore::FixedPoint Power::GetRequiredPower() const {
    return m_xRequiredPowerTotal;
}

// Linux XP2 RVA 0x28be6f0
void Power::RecalculatePower() {
    ResetRequiredPower();
    const bool bWasMissingPower = GetMissingPower() > GameCore::FixedPoint(0);

    const GameCore::Player::Instance & kPlayer =
        GameCore::Context::Globals::GetPlayer(GetCity().GetOwner());
    if (kPlayer.IsMajor()) {
        const auto & kBuildingDefinitions = GameCore::Definitions::GetBuilding_XP2Definitions();
        for (const auto * pkBuildingXP2Info : kBuildingDefinitions) {
            GameCore::FixedPoint xBuildingRequiredPower(pkBuildingXP2Info->GetRequiredPower());
            if (xBuildingRequiredPower > GameCore::FixedPoint(0)) {
                const unsigned int buildingHash = pkBuildingXP2Info->GetBuildingTypeHash();
                const GameCore::Definition::Building * pkBuildingInfo =
                    GameCore::Definitions::GetBuildingDefinitions().Find(buildingHash);
                if (pkBuildingInfo != nullptr) {
                    const GameCore::BuildingTypes eBuilding = static_cast<GameCore::BuildingTypes>(
                        pkBuildingInfo->GetCollectionIndex());
                    if (GetCity().GetBuildings().HasBuilding(eBuilding)
                        && !GetCity().GetBuildings().IsPillaged(eBuilding)) {
                        ChangeRequiredPower(xBuildingRequiredPower, eBuilding,
                            static_cast<GameCore::ProjectTypes>(-1));
                    }
                }
            }
        }

        const GameCore::ProjectTypes eActiveProject =
            GetCity().GetBuildQueue().GetCurrentProductionProject();
        if (eActiveProject != static_cast<GameCore::ProjectTypes>(-1)) {
            const GameCore::Definition::Project * pkProjectInfo =
                GameCore::Definitions::GetProjectDefinitions().Find(
                    static_cast<unsigned int>(eActiveProject));
            if (pkProjectInfo != nullptr) {
                const GameCore::Definition::Project_XP2 * pkProjectXP2Info =
                    GameCore::Definitions::GetProject_XP2Definitions().Find(
                        pkProjectInfo->GetProjectTypeHash());
                if (pkProjectXP2Info != nullptr) {
                    if (pkProjectXP2Info->GetRequiredPowerWhileActive() != 0) {
                        ChangeRequiredPower(GameCore::FixedPoint(
                            pkProjectXP2Info->GetRequiredPowerWhileActive()),
                            static_cast<GameCore::BuildingTypes>(-1), eActiveProject);
                    }
                }
            }
        }

        if (m_xRequiredPowerFromModifiers != GameCore::FixedPoint(0)) {
            ChangeRequiredPower(m_xRequiredPowerFromModifiers,
                static_cast<GameCore::BuildingTypes>(-1),
                static_cast<GameCore::ProjectTypes>(-1));
        }
    }

    GameCore::Game::Instance * pkGame = GameCore::Context::Globals::EditGame();
    if (pkGame != nullptr) {
        GameCore::Game::Signals & kSignals = pkGame->GetSignals();
        bool bHasPower = false;
        const bool bFirstTime = !m_bEverGeneratedPower;
        if (bFirstTime) {
            bHasPower = GetFreePower() + GetTemporaryPower() > GameCore::FixedPoint(0);
        }
        kSignals.OnCityPowerChanged.Dispatch(m_pCity.get(), bHasPower);
        if (!m_bEverGeneratedPower && bHasPower) {
            m_bEverGeneratedPower = true;
        }
    }

    const bool bMissingPower = GetMissingPower() > GameCore::FixedPoint(0);
    if (bWasMissingPower != bMissingPower) {
        GameCore::Reporting::Event::Send(
            0xd210fbfb, m_pCity->GetComponentID());
    }
}

// Linux XP2 RVA 0x28bea80
void Power::CheckNotifications() {
    if (IsFullyPowered()) {
        return;
    }

    GameCore::Game::Instance * pkGame = GameCore::Context::Globals::GetGame();
    if (pkGame == nullptr) {
        return;
    }

    const int iCurrentTurn = pkGame->GetCurrentGameTurn();
    if (iCurrentTurn < m_iTurnLastNotifiedNeedPower + 10) {
        return;
    }
    m_iTurnLastNotifiedNeedPower = iCurrentTurn;

    Localization::String szMessage = Localization::Lookup(
        "LOC_NOTIFICATION_CITY_UNPOWERED_MESSAGE");
    Localization::String szSummary = Localization::Lookup(
        "LOC_NOTIFICATION_CITY_UNPOWERED_SUMMARY");
    szSummary << GetCity().GetName();
    szSummary << GetRequiredPower().AsInt();
    szSummary << (GetFreePower() + GetTemporaryPower()).AsInt();

    GameCore::Reporting::Notification::Send(GetCity().GetOwner(),
        0xeb589825,
        GetCity().GetComponentID(), szMessage, szSummary);
}

// Linux XP2 RVA 0x28bf890
void Power::ChangeRequiredPower(GameCore::FixedPoint xRequiredPower,
    GameCore::BuildingTypes eBuilding, GameCore::ProjectTypes eProject) {
    if (eBuilding != static_cast<GameCore::BuildingTypes>(-1)
        && eProject != static_cast<GameCore::ProjectTypes>(-1)) {
        return;
    }

    if (!(xRequiredPower != GameCore::FixedPoint(0))) {
        return;
    }

    m_xRequiredPowerTotal += xRequiredPower;
    if (!(m_xRequiredPowerTotal >= GameCore::FixedPoint(0))) {
        m_xRequiredPowerTotal = 0;
    }

    GameCore::City::RequiredPowerSource * pkFound = eastl::find_if(
        m_vRequiredPowerSources.begin(), m_vRequiredPowerSources.end(),
        [eBuilding, eProject](GameCore::City::RequiredPowerSource & kSource) {
            return kSource.m_eBuildingSource == eBuilding
                && kSource.m_eProjectSource == eProject;
        });
    if (pkFound != nullptr && pkFound != m_vRequiredPowerSources.end()) {
        pkFound->m_xAmount += xRequiredPower;
        if (!(pkFound->m_xAmount >= GameCore::FixedPoint(0))) {
            pkFound->m_xAmount = 0;
        }
    } else {
        GameCore::City::RequiredPowerSource kNewRequirement(
            xRequiredPower, eBuilding, eProject);
        if (!(kNewRequirement.m_xAmount >= GameCore::FixedPoint(0))) {
            kNewRequirement.m_xAmount = 0;
        }
        m_vRequiredPowerSources.push_back(kNewRequirement);
    }
}

// Linux XP2 RVA 0x28bf380
void Power::ChangeGeneratedPower(GameCore::FixedPoint xGeneratedPower,
    GameCore::ResourceTypes eSource, GameCore::FixedPoint xSourceConsumed,
    GameCore::Player::CityID kToCity, GameCore::PlotCoord kFromLocation) {
    if (!kToCity.IsValid()) {
        return;
    }

    if (!(xGeneratedPower != GameCore::FixedPoint(0))) {
        return;
    }

    GameCore::City::GeneratedPowerSource * pkFound = eastl::find_if(
        m_vGeneratedPowerSources.begin(), m_vGeneratedPowerSources.end(),
        [eSource, kToCity, kFromLocation](GameCore::City::GeneratedPowerSource & kSource) {
            return kSource.m_eSource == eSource && kSource.m_kToCity == kToCity
                && kSource.m_kLocation == kFromLocation;
        });
    if (pkFound != nullptr && pkFound != m_vGeneratedPowerSources.end()) {
        pkFound->m_xAmount += xGeneratedPower;
        pkFound->m_xSourceConsumed += xSourceConsumed;
        if (!(pkFound->m_xAmount >= GameCore::FixedPoint(0))) {
            pkFound->m_xAmount = 0;
        }
        if (!(pkFound->m_xSourceConsumed >= GameCore::FixedPoint(0))) {
            pkFound->m_xSourceConsumed = 0;
        }
    } else {
        GameCore::City::GeneratedPowerSource kNewSource(xGeneratedPower, eSource,
            xSourceConsumed, kToCity, kFromLocation);
        if (!(kNewSource.m_xAmount >= GameCore::FixedPoint(0))) {
            kNewSource.m_xAmount = 0;
        }
        m_vGeneratedPowerSources.push_back(kNewSource);
    }
}

// Linux XP2 RVA 0x28bf750
AutoVariableString Power::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_xFreePower = %d, m_xTemporaryPower = %d, m_xRequiredPowerTotal = %d, m_xRequiredPowerFromModifiers = %d, m_bEverGeneratedPower = %d, m_iTurnLastNotifiedNeedPower = %d, ",
        m_xFreePower.AsFloat(), m_xTemporaryPower.AsFloat(), m_xRequiredPowerTotal.AsFloat(),
        m_xRequiredPowerFromModifiers.AsFloat(), m_bEverGeneratedPower,
        m_iTurnLastNotifiedNeedPower);
    text.append("m_vFreePowerSources = ");
    text << m_vFreePowerSources;
    text.append("m_vTemporaryPowerSources = ");
    text << m_vTemporaryPowerSources;
    text.append("m_vRequiredPowerSources = ");
    text << m_vRequiredPowerSources;
    text.append("m_vGeneratedPowerSources = ");
    text << m_vGeneratedPowerSources;
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28bfaa0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Power & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::City {
Power::~Power() = default;
}

// Linux XP2 RVA 0x28bfaf0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::FreePowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x28bfb40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::TemporaryPowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x28bfb90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::RequiredPowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x28bfbe0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::GeneratedPowerSource & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Streams of whole containers. The element operators live beside their types.
namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::Operation::TeamDefinition&);
IStream& operator>>(IStream&, GameCore::AI::Operation::TeamDefinition&);
OStream& operator<<(OStream&, const GameCore::AI::Trade::CityTradeConnection&);
IStream& operator>>(IStream&, GameCore::AI::Trade::CityTradeConnection&);
OStream& operator<<(OStream&, const GameCore::City::GreatWorkSlot&);
IStream& operator>>(IStream&, GameCore::City::GreatWorkSlot&);
OStream& operator<<(OStream&, const GameCore::City::YieldChangeFromFeatures&);
IStream& operator>>(IStream&, GameCore::City::YieldChangeFromFeatures&);
OStream& operator<<(OStream&, const GameCore::City::TourismModifier&);
IStream& operator>>(IStream&, GameCore::City::TourismModifier&);
OStream& operator<<(OStream&, const GameCore::City::GreatWorkYieldModifier&);
IStream& operator>>(IStream&, GameCore::City::GreatWorkYieldModifier&);
OStream& operator<<(OStream&, const GameCore::City::FreePowerSource&);
IStream& operator>>(IStream&, GameCore::City::FreePowerSource&);
OStream& operator<<(OStream&, const GameCore::City::TemporaryPowerSource&);
IStream& operator>>(IStream&, GameCore::City::TemporaryPowerSource&);
OStream& operator<<(OStream&, const GameCore::City::RequiredPowerSource&);
IStream& operator>>(IStream&, GameCore::City::RequiredPowerSource&);
OStream& operator<<(OStream&, const GameCore::City::GeneratedPowerSource&);
IStream& operator>>(IStream&, GameCore::City::GeneratedPowerSource&);
OStream& operator<<(OStream&, const GameCore::City::ReligionInCity&);
IStream& operator>>(IStream&, GameCore::City::ReligionInCity&);
} // namespace Serialization

// Linux XP2 RVA 0x2165970
template Serialization::OStream& Serialization::operator<< <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x21b6c10
template Serialization::OStream& Serialization::operator<< <GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2165880
template Serialization::OStream& Serialization::operator<< <GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x2868970
template Serialization::OStream& Serialization::operator<< <GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x28c5190
template Serialization::OStream& Serialization::operator<< <GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> > const&);
// Linux XP2 RVA 0x28bfd20
template Serialization::OStream& Serialization::operator<< <GameCore::City::FreePowerSource>(Serialization::OStream&, eastl::vector<GameCore::City::FreePowerSource, eastl::allocator> const&);
// Linux XP2 RVA 0x2882af0
template Serialization::OStream& Serialization::operator<< <GameCore::City::TourismModifier>(Serialization::OStream&, eastl::vector<GameCore::City::TourismModifier, eastl::allocator> const&);
// Linux XP2 RVA 0x28bfde0
template Serialization::OStream& Serialization::operator<< <GameCore::City::RequiredPowerSource>(Serialization::OStream&, eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator> const&);
// Linux XP2 RVA 0x28bfe40
template Serialization::OStream& Serialization::operator<< <GameCore::City::GeneratedPowerSource>(Serialization::OStream&, eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator> const&);
// Linux XP2 RVA 0x28bfd80
template Serialization::OStream& Serialization::operator<< <GameCore::City::TemporaryPowerSource>(Serialization::OStream&, eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator> const&);
// Linux XP2 RVA 0x2882b50
template Serialization::OStream& Serialization::operator<< <GameCore::City::GreatWorkYieldModifier>(Serialization::OStream&, eastl::vector<GameCore::City::GreatWorkYieldModifier, eastl::allocator> const&);
// Linux XP2 RVA 0x2868a00
template Serialization::OStream& Serialization::operator<< <GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> > const&);
// Linux XP2 RVA 0x28c8910
template Serialization::OStream& Serialization::operator<< <bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> >(Serialization::OStream&, Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> > const&);
// Linux XP2 RVA 0x28a2450
template Serialization::OStream& Serialization::operator<< <int, 64ul>(Serialization::OStream&, Types::StaticArray<int, 64ul> const&);
// Linux XP2 RVA 0x2165a90
template Serialization::IStream& Serialization::operator>><Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x21b6c70
template Serialization::IStream& Serialization::operator>><GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2165900
template Serialization::IStream& Serialization::operator>><GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x2868bd0
template Serialization::IStream& Serialization::operator>><GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x28c51f0
template Serialization::IStream& Serialization::operator>><GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> >&);
// Linux XP2 RVA 0x28c0960
template Serialization::IStream& Serialization::operator>><GameCore::City::FreePowerSource>(Serialization::IStream&, eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>&);
// Linux XP2 RVA 0x28834d0
template Serialization::IStream& Serialization::operator>><GameCore::City::TourismModifier>(Serialization::IStream&, eastl::vector<GameCore::City::TourismModifier, eastl::allocator>&);
// Linux XP2 RVA 0x28c1300
template Serialization::IStream& Serialization::operator>><GameCore::City::RequiredPowerSource>(Serialization::IStream&, eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator>&);
// Linux XP2 RVA 0x28c1810
template Serialization::IStream& Serialization::operator>><GameCore::City::GeneratedPowerSource>(Serialization::IStream&, eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator>&);
// Linux XP2 RVA 0x28c0de0
template Serialization::IStream& Serialization::operator>><GameCore::City::TemporaryPowerSource>(Serialization::IStream&, eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator>&);
// Linux XP2 RVA 0x2883c90
template Serialization::IStream& Serialization::operator>><GameCore::City::GreatWorkYieldModifier>(Serialization::IStream&, eastl::vector<GameCore::City::GreatWorkYieldModifier, eastl::allocator>&);
// Linux XP2 RVA 0x286ae20
template Serialization::IStream& Serialization::operator>><GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> >&);
// Linux XP2 RVA 0x28c8970
template Serialization::IStream& Serialization::operator>><bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> >(Serialization::IStream&, Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64u, 51u, 0u> >&);
// Linux XP2 RVA 0x289d2c0
template Serialization::IStream& Serialization::operator>><int, 64ul>(Serialization::IStream&, Types::StaticArray<int, 64ul>&);

namespace Serialization {

// Linux XP2 RVA 0x28be0c0
IStream& operator>>(IStream& stream, GameCore::City::TemporaryPowerSource& value) {
    int version;
    stream >> version;
    stream >> value.m_xAmount;
    stream >> value.m_eSource;
    ReadVersioned(stream, value.m_kFromCity, version, 7, value.m_kFromCity);
    return stream;
}

} // namespace Serialization

namespace GameCore::City {

// Linux XP2 RVA 0x28be540
void Power::InitializeLists() {
    m_vFreePowerSources.clear();
    m_vFreePowerSources.reserve(5);
    m_vTemporaryPowerSources.clear();
    m_vRequiredPowerSources.clear();
    m_vGeneratedPowerSources.clear();
}

// Linux XP2 RVA 0x28bec90
GameCore::FixedPoint Power::GetFreePower() const {
    const int iModifier = GetModifiedFreePower();
    const GameCore::FixedPoint & xFreePower = m_xFreePower;
    if (iModifier > 0) {
        GameCore::FixedPoint xPercentage(GetModifiedFreePower() + 100);
        return xFreePower.ScaleByPercentage(xPercentage, nullptr);
    }
    return xFreePower;
}

// Linux XP2 RVA 0x28bed00
GameCore::FixedPoint Power::GetFreePowerAtPlot(GameCore::PlotCoord kLocation) const {
    if (GetModifiedFreePower() > 0) {
        const GameCore::City::FreePowerSource * pkFound = eastl::find_if(
            m_vFreePowerSources.begin(), m_vFreePowerSources.end(),
            [kLocation](GameCore::City::FreePowerSource kSource) {
                return kSource.m_kLocation == kLocation;
            });
        if (pkFound != nullptr && pkFound != m_vFreePowerSources.end()) {
            const GameCore::FixedPoint xFreePower = pkFound->m_xAmount;
            GameCore::FixedPoint xPercentage(GetModifiedFreePower() + 100);
            return xFreePower.ScaleByPercentage(xPercentage, nullptr);
        }
        return GameCore::FixedPoint(0);
    }
    return GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x28bf870
void Power::ResetRequiredPower() {
    m_xRequiredPowerTotal = 0;
    m_vRequiredPowerSources.clear();
}

} // namespace GameCore::City
