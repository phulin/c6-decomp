#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include <cstring>
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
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
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/GameCore/Interfaces/IEngineUtility1.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::Cache::City {

static constexpr auto BuildOperation = static_cast<GameCore::City::Operations::Types::TypeHash>(0x2c0f4a46u);

// Linux XP2 RVA 0x27096e0
BuildQueue::BuildQueue(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27096f0
void BuildQueue::Initialize(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bInitailizeChildObjects) {
    Update(pkCityBuildQueue, false, false);
}

// Linux XP2 RVA 0x2709700
void BuildQueue::Update(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkCityBuildQueue, m_kValues);
    Fill(pkCityBuildQueue, m_kValues);
}

// Linux XP2 RVA 0x2709de0
void BuildQueue::Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEntry, bool bUpdateChildObjects) {
    m_kValues = kEntry.m_kValues;
}

// Linux XP2 RVA 0x2709df0
const GameCore::Cache::City::BuildQueueNode * BuildQueue::GetAt(uint uiIndex) const {
    return uiIndex < m_kValues.m_kQueue.GetSize() ? m_kValues.m_kQueue.GetAt(uiIndex) : nullptr;
}

// Linux XP2 RVA 0x2709e30
uint BuildQueue::GetSize() const {
    return m_kValues.m_kQueue.GetSize();
}

// Linux XP2 RVA 0x2709e40
GameCore::Cache::City::Instance * BuildQueue::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x2709f40
int BuildQueue::GetUnitProgress(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitProgress[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x2709f60
int BuildQueue::GetDistrictProgress(GameCore::DistrictTypes eDistrict) const {
    return m_kValues.m_aiDistrictProgress[static_cast<int>(eDistrict)];
}

// Linux XP2 RVA 0x2709f80
int BuildQueue::GetBuildingProgress(GameCore::BuildingTypes eBuilding) const {
    return m_kValues.m_aiBuildingProgress[static_cast<int>(eBuilding)];
}

// Linux XP2 RVA 0x2709fa0
int BuildQueue::GetProjectProgress(GameCore::ProjectTypes eProject) const {
    return m_kValues.m_aiProjectProgress[static_cast<int>(eProject)];
}

// Linux XP2 RVA 0x2709fc0
int BuildQueue::GetUnitCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitCost[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x2709fe0
int BuildQueue::GetUnitCorpsCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitCorpsCost[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x270a000
int BuildQueue::GetUnitArmyCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitArmyCost[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x270a020
int BuildQueue::GetUnitResourceCost(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    const auto& cost = m_kValues.m_aiUnitResourceCost[static_cast<int>(eUnit)];
    if (eMilitaryFormation == MilitaryFormationTypes(1)) return GetUnitCorpsResourceCost(eUnit);
    if (eMilitaryFormation == MilitaryFormationTypes(2)) return GetUnitArmyResourceCost(eUnit);
    return cost;
}

// Linux XP2 RVA 0x270a0b0
int BuildQueue::GetBuildingCost(GameCore::BuildingTypes eBuilding) const {
    return m_kValues.m_aiBuildingCost[static_cast<int>(eBuilding)];
}

// Linux XP2 RVA 0x270a0d0
int BuildQueue::GetDistrictCost(GameCore::DistrictTypes eDistrict) const {
    return m_kValues.m_aiDistrictCost[static_cast<int>(eDistrict)];
}

// Linux XP2 RVA 0x270a0f0
int BuildQueue::GetProjectCost(GameCore::ProjectTypes eProject) const {
    return m_kValues.m_aiProjectCost[static_cast<int>(eProject)];
}

// Linux XP2 RVA 0x270a110
uint32 BuildQueue::GetPreviousProductionTypeHash() const {
    return m_kValues.m_uiPreviousProductionTypeHash;
}

// Linux XP2 RVA 0x270a350
uint32 BuildQueue::GetCurrentProductionTypeModifier() const {
    return m_kValues.m_uiCurrentProductionTypeModifier;
}

// Linux XP2 RVA 0x270a9e0
bool BuildQueue::HasProductionProgress(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitProgress[static_cast<int>(eUnit)] > 0;
}

// Linux XP2 RVA 0x270aa00
bool BuildQueue::HasProductionProgress(GameCore::DistrictTypes eDistrict) const {
    return m_kValues.m_aiDistrictProgress[static_cast<int>(eDistrict)] > 0;
}

// Linux XP2 RVA 0x270aa20
bool BuildQueue::HasProductionProgress(GameCore::BuildingTypes eBuilding) const {
    return m_kValues.m_aiBuildingProgress[static_cast<int>(eBuilding)] > 0;
}

// Linux XP2 RVA 0x270aa40
bool BuildQueue::HasProductionProgress(GameCore::ProjectTypes eProject) const {
    return m_kValues.m_aiProjectProgress[static_cast<int>(eProject)] > 0;
}

// Linux XP2 RVA 0x270b210
uint BuildQueue::GetConstructionLocationListSize() const {
    return m_kValues.m_aiConstructionLoc.size();
}

// Linux XP2 RVA 0x270b220
uint BuildQueue::GetConstructionLocationList(short * pkBuffer, uint uiBufferSize) const {
    const auto& plots = m_kValues.m_aiConstructionLoc;
    if (pkBuffer) {
        uint count = uiBufferSize;
        if (plots.size() <= uiBufferSize) count = plots.size();
        if (count) std::memcpy(pkBuffer, plots.data(), count * sizeof(short));
        return count;
    }
    return plots.size();
}

// Linux XP2 RVA 0x270b530
uint BuildQueue::GetBuildingListSize() const {
    return m_kValues.m_aiBuildingProgress.size();
}

// Linux XP2 RVA 0x270b600
uint BuildQueue::GetDistrictListSize() const {
    return m_kValues.m_aiDistrictProgress.size();
}

// Linux XP2 RVA 0x270b6d0
uint BuildQueue::GetProjectListSize() const {
    return m_kValues.m_aiProjectProgress.size();
}

// Linux XP2 RVA 0x270aa60
bool BuildQueue::HasBeenPlaced(GameCore::BuildingTypes eBuilding) const {
    const int index = static_cast<int>(GameCore::Types::GetIndex(eBuilding));
    const auto& plots = m_kValues.m_aiConstructionLoc;
    return index < plots.size() && plots[index] >= 0;
}

// Linux XP2 RVA 0x270b1a0
int BuildQueue::GetConstructionPlot(GameCore::BuildingTypes eBuilding) const {
    const int index = static_cast<int>(GameCore::Types::GetIndex(eBuilding));
    const auto& plots = m_kValues.m_aiConstructionLoc;
    if (index >= plots.size()) return -1;
    return plots[index];
}

// Linux XP2 RVA 0x270b290
void BuildQueue::GetUnitsProgress(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitProgress;
    const uint count = std::min(values.size(), uiBufferSize);
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b2f0
void BuildQueue::GetUnitsCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitCost;
    const uint count = std::min(values.size(), uiBufferSize);
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b540
void BuildQueue::GetBuildingsProgress(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiBuildingProgress;
    const uint count = std::min(values.size(), uiBufferSize);
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b5a0
void BuildQueue::GetBuildingsCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiBuildingCost;
    const uint count = std::min(values.size(), uiBufferSize);
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b610
void BuildQueue::GetDistrictsProgress(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiDistrictProgress;
    const uint count = std::min(values.size(), uiBufferSize);
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b670
void BuildQueue::GetDistrictsCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiDistrictCost;
    const uint count = std::min(values.size(), uiBufferSize);
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b6e0
void BuildQueue::GetProjectsProgress(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiProjectProgress;
    const uint count = std::min(values.size(), uiBufferSize);
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b740
void BuildQueue::GetProjectsCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiProjectCost;
    const uint count = std::min(values.size(), uiBufferSize);
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270ab90
int BuildQueue::NumEntries(GameCore::UnitTypes eUnit) const {
    const auto index = GameCore::Types::GetIndex(eUnit);
    if (GetSize() == 0) return 0;
    uint i = 0;
    int count = 0;
    do {
        if (GetAt(i)->eDirective == OrderTypes::ORDER_TRAIN && GetAt(i)->GetUnitType() == index) ++count;
    } while (++i < GetSize());
    return count;
}

// Linux XP2 RVA 0x270ac10
int BuildQueue::NumEntries(GameCore::BuildingTypes eBuilding) const {
    const auto index = GameCore::Types::GetIndex(eBuilding);
    if (GetSize() != 0) {
        uint i = 0;
        int count = 0;
        do {
            const auto* node = GetAt(i);
            if (node->eDirective == OrderTypes::ORDER_CONSTRUCT && node->GetBuildingType() == index) ++count;
        } while (++i < GetSize());
        return count;
    }
    return 0;
}

// Linux XP2 RVA 0x270ac90
int BuildQueue::NumEntries(GameCore::DistrictTypes eDistrict) const {
    const auto index = GameCore::Types::GetIndex(eDistrict);
    if (GetSize() != 0) {
        uint i = 0;
        int count = 0;
        do {
            const auto* node = GetAt(i);
            if (node->eDirective == OrderTypes::ORDER_ZONE && node->GetDistrictType() == index) ++count;
        } while (++i < GetSize());
        return count;
    }
    return 0;
}

// Linux XP2 RVA 0x270ad10
int BuildQueue::NumEntries(GameCore::ProjectTypes eProject) const {
    const auto index = GameCore::Types::GetIndex(eProject);
    if (GetSize() != 0) {
        uint i = 0;
        int count = 0;
        do {
            const auto* node = GetAt(i);
            if (node->eDirective == OrderTypes::ORDER_ADVANCE && node->GetProjectType() == index) ++count;
        } while (++i < GetSize());
        return count;
    }
    return 0;
}

// Linux XP2 RVA 0x270aef0
void BuildQueue::GetConstructionsAtLocation(int iPlotIndex, GameCore::Cache::City::BuildQueue::BuildingTypeArray & kBuildings) const {
    int index = 0;
    for (short location : m_kValues.m_aiConstructionLoc) {
        if (location == iPlotIndex) kBuildings.push_back(static_cast<BuildingTypes>(index));
        ++index;
    }
}

// Linux XP2 RVA 0x2709730
void BuildQueue::Check(const GameCore::City::BuildQueue * pkCityBuildQueue, const GameCore::Cache::City::BuildQueue::Values & kValues) {
    // The release sync pass re-queries the lists and discards the results.
    const auto locations = pkCityBuildQueue->GetConstructionLocationListSize();
    ConstructionLocationArray plots;
    plots.resize(locations);
    pkCityBuildQueue->GetConstructionLocationList(plots.data(), locations);

    ProductionProgressArray progress;
    ProductionCostArray cost, corps, army, resource, corpsResource, armyResource;
    uint uiSize = pkCityBuildQueue->GetUnitListSize();
    progress.resize(uiSize);
    cost.resize(uiSize);
    pkCityBuildQueue->GetUnitsProgress(progress.data(), uiSize);
    pkCityBuildQueue->GetUnitsCost(cost.data(), uiSize);
    // XP2 leaves these two scratch arrays empty, so both calls receive null.
    pkCityBuildQueue->GetUnitsCorpsCost(corps.data(), uiSize);
    pkCityBuildQueue->GetUnitsArmyCost(army.data(), uiSize);
    resource.resize(uiSize);
    corpsResource.resize(uiSize);
    armyResource.resize(uiSize);
    pkCityBuildQueue->GetUnitsResourceCost(resource.data(), uiSize);
    pkCityBuildQueue->GetUnitsCorpsResourceCost(corpsResource.data(), uiSize);
    pkCityBuildQueue->GetUnitsArmyResourceCost(armyResource.data(), uiSize);

    uiSize = pkCityBuildQueue->GetBuildingListSize();
    progress.resize(uiSize);
    cost.resize(uiSize);
    pkCityBuildQueue->GetBuildingsProgress(progress.data(), uiSize);
    pkCityBuildQueue->GetBuildingsCost(cost.data(), uiSize);

    uiSize = pkCityBuildQueue->GetDistrictListSize();
    progress.resize(uiSize);
    cost.resize(uiSize);
    pkCityBuildQueue->GetDistrictsProgress(progress.data(), uiSize);
    pkCityBuildQueue->GetDistrictsCost(cost.data(), uiSize);

    uiSize = pkCityBuildQueue->GetProjectListSize();
    progress.resize(uiSize);
    cost.resize(uiSize);
    pkCityBuildQueue->GetProjectsProgress(progress.data(), uiSize);
    pkCityBuildQueue->GetProjectsCost(cost.data(), uiSize);
}

// Linux XP2 RVA 0x2709a90
void BuildQueue::Fill(const GameCore::City::BuildQueue * pkCityBuildQueue, GameCore::Cache::City::BuildQueue::Values & kValues) {
    kValues.m_iProductionYield = pkCityBuildQueue->GetProductionYield().AsInt();
    kValues.m_uiCurrentProductionTypeHash = pkCityBuildQueue->GetCurrentProductionTypeHash();
    kValues.m_uiPreviousProductionTypeHash = pkCityBuildQueue->GetPreviousProductionTypeHash();
    kValues.m_uiCurrentProductionTypeModifier = pkCityBuildQueue->GetCurrentProductionTypeModifier();
    kValues.m_eCurrentProductionBuilding = pkCityBuildQueue->GetCurrentProductionBuilding();
    kValues.m_eCurrentProductionDistrict = pkCityBuildQueue->GetCurrentProductionDistrict();
    kValues.m_eCurrentProductionUnit = pkCityBuildQueue->GetCurrentProductionUnit();
    kValues.m_eCurrentProductionProject = pkCityBuildQueue->GetCurrentProductionProject();
    kValues.m_iCurrentProductionTurnsLeft = pkCityBuildQueue->GetTurnsLeft();
    kValues.m_iCurrentProductionPercentComplete = kValues.m_iCurrentProductionTurnsLeft < 0
        ? 100 : pkCityBuildQueue->GetPercentComplete(HashID(pkCityBuildQueue->GetCurrentProductionTypeHash()));

    const auto locations = pkCityBuildQueue->GetConstructionLocationListSize();
    kValues.m_aiConstructionLoc.resize(locations);
    pkCityBuildQueue->GetConstructionLocationList(kValues.m_aiConstructionLoc.data(), locations);

    const auto units = pkCityBuildQueue->GetUnitListSize();
    kValues.m_aiUnitProgress.resize(units);
    pkCityBuildQueue->GetUnitsProgress(kValues.m_aiUnitProgress.data(), units);
    kValues.m_aiUnitCost.resize(units);
    pkCityBuildQueue->GetUnitsCost(kValues.m_aiUnitCost.data(), units);
    kValues.m_aiUnitCorpsCost.resize(units);
    pkCityBuildQueue->GetUnitsCorpsCost(kValues.m_aiUnitCorpsCost.data(), units);
    kValues.m_aiUnitArmyCost.resize(units);
    pkCityBuildQueue->GetUnitsArmyCost(kValues.m_aiUnitArmyCost.data(), units);
    kValues.m_aiUnitResourceCost.resize(units);
    pkCityBuildQueue->GetUnitsResourceCost(kValues.m_aiUnitResourceCost.data(), units);
    kValues.m_aiUnitCorpsResourceCost.resize(units);
    pkCityBuildQueue->GetUnitsCorpsResourceCost(kValues.m_aiUnitCorpsResourceCost.data(), units);
    kValues.m_aiUnitArmyResourceCost.resize(units);
    pkCityBuildQueue->GetUnitsArmyResourceCost(kValues.m_aiUnitArmyResourceCost.data(), units);

    const auto buildings = pkCityBuildQueue->GetBuildingListSize();
    kValues.m_aiBuildingProgress.resize(buildings);
    pkCityBuildQueue->GetBuildingsProgress(kValues.m_aiBuildingProgress.data(), buildings);
    kValues.m_aiBuildingCost.resize(buildings);
    pkCityBuildQueue->GetBuildingsCost(kValues.m_aiBuildingCost.data(), buildings);

    const auto districts = pkCityBuildQueue->GetDistrictListSize();
    kValues.m_aiDistrictProgress.resize(districts);
    pkCityBuildQueue->GetDistrictsProgress(kValues.m_aiDistrictProgress.data(), districts);
    kValues.m_aiDistrictCost.resize(districts);
    pkCityBuildQueue->GetDistrictsCost(kValues.m_aiDistrictCost.data(), districts);

    const auto projects = pkCityBuildQueue->GetProjectListSize();
    kValues.m_aiProjectProgress.resize(projects);
    pkCityBuildQueue->GetProjectsProgress(kValues.m_aiProjectProgress.data(), projects);
    kValues.m_aiProjectCost.resize(projects);
    pkCityBuildQueue->GetProjectsCost(kValues.m_aiProjectCost.data(), projects);

    kValues.m_kQueue = pkCityBuildQueue->GetQueue();
}

// Linux XP2 RVA 0x270ad90
int BuildQueue::NumEntries(GameCore::HashID eProductionHash) const {
    if (!eProductionHash.IsHash()) return 0;
    if (const auto* item = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(eProductionHash)))
        return NumEntries(static_cast<BuildingTypes>(item->GetCollectionIndex()));
    if (const auto* item = Definitions::GetUnitDefinitions().Find(static_cast<uint>(eProductionHash)))
        return NumEntries(static_cast<UnitTypes>(item->GetCollectionIndex()));
    if (const auto* item = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(eProductionHash)))
        return NumEntries(static_cast<DistrictTypes>(item->GetCollectionIndex()));
    if (const auto* item = Definitions::GetProjectDefinitions().Find(static_cast<uint>(eProductionHash)))
        return NumEntries(static_cast<ProjectTypes>(item->GetCollectionIndex()));
    return 0;
}

// Linux XP2 RVA 0x270b130
int BuildQueue::GetPercentComplete(GameCore::ProjectTypes eType) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    int result = -1;
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().GetPercentComplete(eType);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

// Linux XP2 RVA 0x270b050
int BuildQueue::GetPercentComplete(GameCore::BuildingTypes eType) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    int result = -1;
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().GetPercentComplete(eType);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

// Linux XP2 RVA 0x270b0c0
int BuildQueue::GetPercentComplete(GameCore::DistrictTypes eType) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    int result = -1;
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().GetPercentComplete(eType);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

// Linux XP2 RVA 0x270af70
int BuildQueue::GetPercentComplete(GameCore::HashID eType) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    int result = -1;
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().GetPercentComplete(eType);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

// Linux XP2 RVA 0x270afe0
int BuildQueue::GetPercentComplete(GameCore::UnitTypes eType) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    int result = -1;
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().GetPercentComplete(eType);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

// Linux XP2 RVA 0x270a270
GameCore::UnitTypes BuildQueue::GetCurrentProductionUnit() const {
    if (GameCore::Context::Globals::GetEngineUtility()->TryGameCoreLock()) {
        GameCore::UnitTypes result = GameCore::UnitTypes(-1);
        if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().GetCurrentProductionUnit();
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        return result;
    }
    return m_kValues.m_eCurrentProductionUnit;
}

// Linux XP2 RVA 0x270a2e0
GameCore::ProjectTypes BuildQueue::GetCurrentProductionProject() const {
    if (GameCore::Context::Globals::GetEngineUtility()->TryGameCoreLock()) {
        GameCore::ProjectTypes result = GameCore::ProjectTypes(-1);
        if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().GetCurrentProductionProject();
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        return result;
    }
    return m_kValues.m_eCurrentProductionProject;
}

// Linux XP2 RVA 0x270a190
GameCore::BuildingTypes BuildQueue::GetCurrentProductionBuilding() const {
    if (GameCore::Context::Globals::GetEngineUtility()->TryGameCoreLock()) {
        GameCore::BuildingTypes result = GameCore::BuildingTypes(-1);
        if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().GetCurrentProductionBuilding();
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        return result;
    }
    return m_kValues.m_eCurrentProductionBuilding;
}

// Linux XP2 RVA 0x270a200
GameCore::DistrictTypes BuildQueue::GetCurrentProductionDistrict() const {
    if (GameCore::Context::Globals::GetEngineUtility()->TryGameCoreLock()) {
        GameCore::DistrictTypes result = GameCore::DistrictTypes(-1);
        if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().GetCurrentProductionDistrict();
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        return result;
    }
    return m_kValues.m_eCurrentProductionDistrict;
}

// Linux XP2 RVA 0x270a120
uint32 BuildQueue::GetCurrentProductionTypeHash() const {
    if (GameCore::Context::Globals::GetEngineUtility()->TryGameCoreLock()) {
        uint32 result = 0;
        if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().GetCurrentProductionTypeHash();
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        return result;
    }
    return m_kValues.m_uiCurrentProductionTypeHash;
}

// Linux XP2 RVA 0x270a6c0
int BuildQueue::GetTurnsLeft() const {
    if (!GameCore::Context::Globals::GetEngineUtility()->TryGameCoreLock()) return m_kValues.m_iCurrentProductionTurnsLeft;
    int result = 0;
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().GetTurnsLeft();
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

// Linux XP2 RVA 0x2709e60
int BuildQueue::GetProductionProgress(GameCore::HashID eProductionHash) const {
    if (GameCore::Context::Globals::GetEngineUtility()->TryGameCoreLock()) {
        int result = -1;
        if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().GetProgress(eProductionHash);
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        return result;
    } else {
        GameCore::OrderTypes eOrder;
        int iType;
        if (GameCore::City::BuildQueue::ProductionHashToOrderType(eProductionHash, &eOrder, &iType)) {
            switch (eOrder) {
            case OrderTypes::ORDER_TRAIN: return GetUnitProgress(static_cast<GameCore::UnitTypes>(iType));
            case OrderTypes::ORDER_CONSTRUCT: return GetBuildingProgress(static_cast<GameCore::BuildingTypes>(iType));
            case OrderTypes::ORDER_ZONE: return GetDistrictProgress(static_cast<GameCore::DistrictTypes>(iType));
            case OrderTypes::ORDER_ADVANCE: return GetProjectProgress(static_cast<GameCore::ProjectTypes>(iType));
            default: break;
            }
        }
    }
    return -1;
}

// Linux XP2 RVA 0x270a900
bool BuildQueue::HasProductionProgress(GameCore::HashID eProductionHash) const {
    if (GameCore::Context::Globals::GetEngineUtility()->TryGameCoreLock()) {
        bool result = false;
        if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().HasProductionProgress(eProductionHash);
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        return result;
    } else {
        GameCore::OrderTypes eOrder;
        int iType;
        if (GameCore::City::BuildQueue::ProductionHashToOrderType(eProductionHash, &eOrder, &iType)) {
            switch (eOrder) {
            case OrderTypes::ORDER_TRAIN: return HasProductionProgress(static_cast<GameCore::UnitTypes>(iType));
            case OrderTypes::ORDER_CONSTRUCT: return HasProductionProgress(static_cast<GameCore::BuildingTypes>(iType));
            case OrderTypes::ORDER_ZONE: return HasProductionProgress(static_cast<GameCore::DistrictTypes>(iType));
            case OrderTypes::ORDER_ADVANCE: return HasProductionProgress(static_cast<GameCore::ProjectTypes>(iType));
            default: break;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x270a730
int BuildQueue::GetTurnsLeft(GameCore::HashID eProductionHash) const {
    if (GameCore::Context::Globals::GetEngineUtility()->TryGameCoreLock()) {
        int result = 0;
        if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().GetTurnsLeft(eProductionHash, 0);
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        return result;
    } else {
        GameCore::OrderTypes eOrder;
        int iType;
        if (GameCore::City::BuildQueue::ProductionHashToOrderType(eProductionHash, &eOrder, &iType)) {
            switch (eOrder) {
            case OrderTypes::ORDER_TRAIN:
                if (static_cast<GameCore::UnitTypes>(iType) == m_kValues.m_eCurrentProductionUnit) return m_kValues.m_iCurrentProductionTurnsLeft;
                break;
            case OrderTypes::ORDER_CONSTRUCT:
                if (static_cast<GameCore::BuildingTypes>(iType) == m_kValues.m_eCurrentProductionBuilding) return m_kValues.m_iCurrentProductionTurnsLeft;
                break;
            case OrderTypes::ORDER_ZONE:
                if (static_cast<GameCore::DistrictTypes>(iType) == m_kValues.m_eCurrentProductionDistrict) return m_kValues.m_iCurrentProductionTurnsLeft;
                break;
            case OrderTypes::ORDER_ADVANCE:
                if (static_cast<GameCore::ProjectTypes>(iType) == m_kValues.m_eCurrentProductionProject) return m_kValues.m_iCurrentProductionTurnsLeft;
                break;
            default: break;
            }
        }
        return 0;
    }
}

// Linux XP2 RVA 0x270a360
bool BuildQueue::CanProduce(uint uiProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, GameCore::City::Operations::ResultsType * pkResults) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    bool result = false;
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID()))
        result = pkCity->GetBuildQueue().CanProduce(GameCore::HashID(uiProductionHash), bIsExclusionTest, kLocation, pkResults);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

// Linux XP2 RVA 0x270aaa0
bool BuildQueue::HasBeenPlaced(GameCore::DistrictTypes eDistrict) const {
    return GetConstructionPlot(GameCore::HashID(GameCore::Types::GetHash(eDistrict))) >= 0;
}

// Linux XP2 RVA 0x270aae0
int BuildQueue::GetConstructionPlot(GameCore::HashID eProductionHash) const {
    if (eProductionHash.IsIndex()) return GetConstructionPlot(static_cast<GameCore::BuildingTypes>(eProductionHash.ID));
    const GameCore::BuildingTypes eBuilding = GameCore::Types::GetIndex(static_cast<GameCore::BuildingTypes>(eProductionHash.ID));
    if (eBuilding != BuildingTypes::NO_BUILDING) return GetConstructionPlot(eBuilding);
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    int result = -1;
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().GetConstructionPlot(eProductionHash);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;

}

// Linux XP2 RVA 0x270ab80
bool BuildQueue::HasBeenPlaced(GameCore::HashID eProductionHash) const {
    return GetConstructionPlot(eProductionHash) >= 0;
}

// Linux XP2 RVA 0x270b1e0
int BuildQueue::GetConstructionPlot(GameCore::DistrictTypes eDistrict) const {
    return GetConstructionPlot(GameCore::HashID(GameCore::Types::GetHash(eDistrict)));
}

// Linux XP2 RVA 0x270a480
bool BuildQueue::CanProduce(uint eProductionHash, const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const {
    ::Data::TypedVariantMap parameters;
    parameters = kParameters;
    parameters.SetVariant(0x053af4aeu, eProductionHash);
    return Manager::CanStartOperation(GetCity()->GetComponentID(), BuildOperation, parameters, bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x270a530
bool BuildQueue::CanProduce(uint eProductionHash, const ::Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const {
    const auto* exclusionTest = GameCore::Utilities::FindVariant(kParameters, 0x9d2d8804u);
    bool isExclusionTest;
    if (exclusionTest) isExclusionTest = static_cast<bool>(*exclusionTest);
    else isExclusionTest = false;
    ::Data::TypedVariantMap parameters;
    parameters = kParameters;
    parameters.SetVariant(0x053af4aeu, eProductionHash);
    return Manager::CanStartOperation(GetCity()->GetComponentID(), BuildOperation, parameters, isExclusionTest, pkResults);
}

// Linux XP2 RVA 0x270a600
bool BuildQueue::CanProduce(const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const {
    return Manager::CanStartOperation(GetCity()->GetComponentID(), BuildOperation, kParameters, bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x270a650
bool BuildQueue::CanProduce(const ::Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const {
    const auto* exclusionTest = GameCore::Utilities::FindVariant(kParameters, 0x9d2d8804u);
    const bool isExclusionTest = exclusionTest ? static_cast<bool>(*exclusionTest) : false;
    return Manager::CanStartOperation(GetCity()->GetComponentID(), BuildOperation, kParameters, isExclusionTest, pkResults);
}

// Linux XP2 RVA 0x270a810
int BuildQueue::GetTurnsLeft(GameCore::HashID eProductionHash, uint eTypeModifier) const {
    if (GameCore::Context::Globals::GetEngineUtility()->TryGameCoreLock()) {
        int result = 0;
        if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID())) result = pkCity->GetBuildQueue().GetTurnsLeft(eProductionHash, eTypeModifier);
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        return result;
    } else {
        GameCore::OrderTypes eOrder;
        int iType;
        if (GameCore::City::BuildQueue::ProductionHashToOrderType(eProductionHash, &eOrder, &iType)) {
            switch (eOrder) {
            case OrderTypes::ORDER_TRAIN:
                if (m_kValues.m_eCurrentProductionUnit == static_cast<GameCore::UnitTypes>(iType) && m_kValues.m_uiCurrentProductionTypeModifier == eTypeModifier) return m_kValues.m_iCurrentProductionTurnsLeft;
                break;
            case OrderTypes::ORDER_CONSTRUCT:
                if (static_cast<GameCore::BuildingTypes>(iType) == m_kValues.m_eCurrentProductionBuilding) return m_kValues.m_iCurrentProductionTurnsLeft;
                break;
            case OrderTypes::ORDER_ZONE:
                if (static_cast<GameCore::DistrictTypes>(iType) == m_kValues.m_eCurrentProductionDistrict) return m_kValues.m_iCurrentProductionTurnsLeft;
                break;
            case OrderTypes::ORDER_ADVANCE:
                if (static_cast<GameCore::ProjectTypes>(iType) == m_kValues.m_eCurrentProductionProject) return m_kValues.m_iCurrentProductionTurnsLeft;
                break;
            default: break;
            }
        }
        return 0;
    }
}

int BuildQueue::GetProductionYield() const {
    return m_kValues.m_iProductionYield;
}

uint BuildQueue::GetUnitListSize() const {
    return m_kValues.m_aiUnitProgress.size();
}

// Linux XP2 RVA 0x270a070
int BuildQueue::GetUnitCorpsResourceCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitCorpsResourceCost[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x270a090
int BuildQueue::GetUnitArmyResourceCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitArmyResourceCost[static_cast<int>(eUnit)];
}

// Linux XP2 RVA 0x270aea0
int BuildQueue::GetNumConstructionsAtLocation(int iPlotIndex) const {
    const auto& plots = m_kValues.m_aiConstructionLoc;
    int count = 0;
    auto it = plots.begin();
    const auto end = plots.end();
    if (it != end) {
        do {
            if (*it == iPlotIndex) ++count;
            ++it;
        } while (it != end);
    }
    return count;
}

// Linux XP2 RVA 0x270b350
void BuildQueue::GetUnitsCorpsCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitCorpsCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b3b0
void BuildQueue::GetUnitsArmyCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitArmyCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b410
void BuildQueue::GetUnitsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitResourceCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b470
void BuildQueue::GetUnitsCorpsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitCorpsResourceCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

// Linux XP2 RVA 0x270b4d0
void BuildQueue::GetUnitsArmyResourceCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitArmyResourceCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}

} // namespace GameCore::Cache::City
