#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Advisor.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_City_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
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
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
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
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Gold.inl"

namespace GameCore { extern int NUM_YIELD_TYPES; }

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271a7c0
void Instance::Fill(const GameCore::City::Instance * pkCity, GameCore::Cache::City::Instance::Values & kValues) {
    Fill(pkCity, &kValues.m_kConstants);
    Fill(pkCity, &kValues.m_kVariants, C6_CACHE_FULL);
    pkCity->GetCityYields(kValues.m_axCityYields);
    pkCity->GetCityBuildingYields(kValues.m_aCityBuildingYields);
    pkCity->GetCityBuildingPotentialYields(kValues.m_aCityBuildingPotentialYieldsWithCityPower, true);
    pkCity->GetCityBuildingPotentialYields(kValues.m_aCityBuildingPotentialYieldsWithoutCityPower, false);
}

// Linux XP2 RVA 0x271abe0
void Instance::Fill(const GameCore::City::Instance * pkCity, GameCore::City::Reflection::Variants1 * pkData, bool) {
    pkData->m_iPopulation = pkCity->m_iPopulation.get();
    pkData->m_eOwner = pkCity->m_eOwner.get();
    pkData->m_eOwnerBeforeOccupation = pkCity->m_eOwnerBeforeOccupation.get();
    pkData->m_szName = pkCity->m_szName.get();
    pkData->m_bCapital = pkCity->m_bCapital.get();
    pkData->m_bDelayedDeath = pkCity->m_bDelayedDeath.get();
    pkData->m_bTransferring = pkCity->m_bTransferring.get();
    pkData->m_bOccupied = pkCity->IsOccupied(false);
}

// Linux XP2 RVA 0x271a5f0
void Instance::Initialize(const GameCore::City::Instance* pkCity, bool bInitializeChildObjects) {
    Fill(pkCity, m_kValues);
    if (!bInitializeChildObjects) return;
    m_kBuildings.Initialize(&pkCity->GetBuildings(), true);
    m_kCitizens.Initialize(&pkCity->GetCitizens(), true);
    m_kDistricts.Initialize(&pkCity->GetDistricts(), true);
    m_kGrowth.Initialize(&pkCity->GetGrowth(), true);
    m_kCulture.Initialize(&pkCity->GetCulture(), true);
    m_kGold.Initialize(&pkCity->GetGold(), true);
    m_kBuildQueue.Initialize(&pkCity->GetBuildQueue(), true);
    m_kReligion.Initialize(&pkCity->GetReligion(), true);
    m_kTrade.Initialize(&pkCity->GetTrade(), true);
    m_kCulturalIdentity.Initialize(&pkCity->GetCulturalIdentity(), true);
    m_kPower.Initialize(&pkCity->GetPower(), true);
    if (pkCity->HasCityBuildAI()) m_kCityAi.Initialize(&pkCity->GetCityBuildAI(), true);
    m_kProperties.Copy(pkCity->GetDynamicProperties(), nullptr, false);
}

// Linux XP2 RVA 0x271a830
void Instance::Update(const GameCore::City::Instance* pkCity, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkCity, m_kValues);
    Fill(pkCity, m_kValues);
    if (!bUpdateChildObjects) return;
    m_kBuildings.Update(&pkCity->GetBuildings(), bSyncCheck, false);
    m_kCitizens.Update(&pkCity->GetCitizens(), bUpdateChildObjects, bSyncCheck);
    m_kDistricts.Update(&pkCity->GetDistricts(), bSyncCheck, false);
    m_kGrowth.Update(&pkCity->GetGrowth(), bSyncCheck, false);
    m_kCulture.Update(&pkCity->GetCulture(), bSyncCheck, false);
    m_kGold.Update(&pkCity->GetGold(), bSyncCheck, false);
    m_kBuildQueue.Update(&pkCity->GetBuildQueue(), bSyncCheck, false);
    m_kReligion.Update(&pkCity->GetReligion(), bSyncCheck, false);
    m_kTrade.Update(&pkCity->GetTrade(), bSyncCheck, false);
    m_kCulturalIdentity.Update(&pkCity->GetCulturalIdentity(), bSyncCheck, false);
    m_kPower.Update(&pkCity->GetPower(), bSyncCheck, false);
    if (pkCity->HasCityBuildAI()) m_kCityAi.Update(&pkCity->GetCityBuildAI(), bSyncCheck);
    m_kProperties.Copy(pkCity->GetDynamicProperties(), nullptr, false);
}

// Linux XP2 RVA 0x271aa30
void Instance::Check(const GameCore::City::Instance * pkCity, const GameCore::Cache::City::Instance::Values & kValues) {
    Values scratch;
    Fill(pkCity, scratch);
}

// Linux XP2 RVA 0x271a440
Instance::Instance()
    : m_kBuildings(this), m_kBuildQueue(this), m_kCitizens(this), m_kDistricts(this),
      m_kGrowth(this), m_kCulture(this), m_kGold(this), m_kReligion(this), m_kTrade(this),
      m_kCulturalIdentity(this), m_kPower(this), m_kCityAi(this) {}

// Linux XP2 RVA 0x271aa80
void Instance::Update(const GameCore::Cache::City::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kValues = kEventData.m_kCommon.m_kValues;
    m_kCulture.Update(kEventData);
    m_kDistricts.Update(kEventData);
    m_kGrowth.Update(kEventData);
    m_kGold.Update(kEventData);
    m_kReligion.Update(kEventData);
    m_kTrade.Update(kEventData);
    m_kCulturalIdentity.Update(kEventData);
    m_kPower.Update(kEventData);
    m_kCityAi.Update(kEventData, true);
    m_kProperties.Copy(kEventData.m_kProperties, nullptr, false);
}

// Linux XP2 RVA 0x271abb0
void Instance::Fill(const GameCore::City::Instance * pkCity, GameCore::City::Reflection::Constants1 * pkData) {
    pkData->m_id = pkCity->m_id.get();
    pkData->m_kLocation = pkCity->m_kLocation.get();
    pkData->m_eOriginalOwner = pkCity->m_eOriginalOwner.get();
    pkData->m_bOriginalCapital = pkCity->m_bOriginalCapital.get();
}

// Linux XP2 RVA 0x271ac90
GameCore::FixedPoint Instance::GetYield(uint uiYieldType) const {
    if (const GameCore::Definition::Yield * pkYield = GameCore::Definitions::GetYieldDefinitions().Find(uiYieldType)) {
        const uint uiIndex = pkYield->GetCollectionIndex();
        if (uiIndex < m_kValues.m_axCityYields.size()) return m_kValues.m_axCityYields[uiIndex].Value();
    }
    return 0;
}

// Linux XP2 RVA 0x271ac50
uint Instance::GetDistrictID() const {
    if (const auto* district = Manager::GetDistrictAt(GetLocation())) return district->GetID();
    return static_cast<uint>(-1);
}

// Linux XP2 RVA 0x271ad10
GameCore::FixedPoint Instance::GetBuildingYield(uint uiBuildingType, uint uiYieldType) const {
    if (const GameCore::Definition::Yield * pkYield = GameCore::Definitions::GetYieldDefinitions().Find(uiYieldType)) {
        const int iIndex = pkYield->GetCollectionIndex();
        if (iIndex < GameCore::NUM_YIELD_TYPES) {
            if (const auto* yields = GetBuildingYields(uiBuildingType)) return yields->m_axYields[iIndex];
        }
    }
    return 0;
}

// Linux XP2 RVA 0x271adf0
GameCore::FixedPoint Instance::GetBuildingPotentialYield(uint uiBuildingType, uint uiYieldType, bool bWithCityPower) const {
    if (const GameCore::Definition::Yield * pkYield = GameCore::Definitions::GetYieldDefinitions().Find(uiYieldType)) {
        const int iIndex = pkYield->GetCollectionIndex();
        if (iIndex < GameCore::NUM_YIELD_TYPES) {
            if (const auto* yields = GetBuildingPotentialYields(uiBuildingType, bWithCityPower)) return yields->m_axYields[iIndex];
        }
    }
    return 0;
}

// Linux XP2 RVA 0x271ae80
const GameCore::City::Instance::BuildingYields * Instance::GetBuildingPotentialYields(uint uiBuildingType, bool bWithCityPower) const {
    if (const GameCore::Definition::Building * pkBuilding = GameCore::Definitions::GetBuildingDefinitions().Find(uiBuildingType)) {
        const uint uiIndex = pkBuilding->GetCollectionIndex();
        if (bWithCityPower) {
            if (uiIndex < m_kValues.m_aCityBuildingPotentialYieldsWithCityPower.size())
                return &m_kValues.m_aCityBuildingPotentialYieldsWithCityPower[uiIndex];
        } else {
            if (uiIndex < m_kValues.m_aCityBuildingPotentialYieldsWithoutCityPower.size())
                return &m_kValues.m_aCityBuildingPotentialYieldsWithoutCityPower[uiIndex];
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x271af20
std::string Instance::GetYieldToolTip(uint uiYieldType) const {
    if (const GameCore::Definition::Yield * pkYield = GameCore::Definitions::GetYieldDefinitions().Find(uiYieldType)) {
        const uint uiIndex = pkYield->GetCollectionIndex();
        if (uiIndex < m_kValues.m_axCityYields.size()) return m_kValues.m_axCityYields[uiIndex].GenerateToolTip();
    }
    return std::string();
}

// Linux XP2 RVA 0x271afa0
std::string Instance::GetAmenityAdvice() const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(GetComponentID())) return GameCore::City::Advisor::GetAmenityAdvice(pkCity);
    return "";
}

// Linux XP2 RVA 0x271b010
std::string Instance::GetHousingAdvice() const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(GetComponentID())) return GameCore::City::Advisor::GetHousingAdvice(pkCity);
    return "";
}

// Linux XP2 RVA 0x271b160
bool Instance::CanRaze() const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::EditCity(GetComponentID()))
        return GameCore::Rules::Players::Get().CanRaze(pkCity, GameCore::PlayerTypes::NO_PLAYER);
    return true;
}

// Linux XP2 RVA 0x271b1b0
GameCore::CityTransferTypes Instance::GetLastTransferType() const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(GetComponentID())) return pkCity->GetLastTransferType();
    return GameCore::CityTransferTypes::BY_COMBAT;
}

// Linux XP2 RVA 0x271b1f0
GameCore::PlayerTypes Instance::GetJustConqueredFrom() const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(GetComponentID())) return pkCity->GetJustConqueredFrom();
    return GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x271ab50
void Instance::Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kBuildings.Update(kEventData, true);
}

// Linux XP2 RVA 0x271ab70
void Instance::Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kBuildQueue.Update(kEventData, true);
}

// Linux XP2 RVA 0x271ab90
void Instance::Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kCitizens.Update(kEventData, true);
}

} // namespace GameCore::Cache::City

#ifdef _MSC_VER

namespace GameCore::Cache::City {

std::string Instance::GetLoyaltyAdvice() const {
    auto* city = GameCore::City::CManager::GetCity(GetComponentID());
    return city ? GameCore::City::Advisor::GetLoyaltyAdvice(city) : "";
}

std::string Instance::GetPowerAdvice() const {
    auto* city = GameCore::City::CManager::GetCity(GetComponentID());
    return city ? GameCore::City::Advisor::GetPowerAdvice(city) : "";
}

} // namespace GameCore::Cache::City
#endif

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271ad90
const GameCore::City::Instance::BuildingYields * Instance::GetBuildingYields(uint uiBuildingType) const {
    if (const GameCore::Definition::Building * pkBuilding = GameCore::Definitions::GetBuildingDefinitions().Find(uiBuildingType)) {
        const auto eBuilding = static_cast<GameCore::BuildingTypes>(pkBuilding->GetCollectionIndex());
        for (const auto& yields : m_kValues.m_aCityBuildingYields) {
            if (yields.m_eBuildingType == eBuilding) return &yields;
            if (yields.m_eBuildingType > eBuilding) return nullptr;
        }
    }
    return nullptr;
}

} // namespace GameCore::Cache::City
