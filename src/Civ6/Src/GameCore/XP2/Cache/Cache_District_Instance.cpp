#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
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
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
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
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore::Cache::District {

// Linux XP2 RVA 0x2728120
void Instance::Initialize(const GameCore::District::Instance* pkDistrict, bool) {
    Fill(pkDistrict, &m_kConstants);
    Fill(pkDistrict, &m_kVariants, false);
}

// Linux XP2 RVA 0x2728150
void Instance::Fill(const GameCore::District::Instance* pkDistrict, GameCore::District::Reflection::Constants1* pkData) {
    pkData->m_id = pkDistrict->m_id.get();
    pkData->m_kLocation = pkDistrict->m_kLocation.get();
    pkData->m_eDistrictType = pkDistrict->m_eDistrictType.get();
    pkData->m_bIsCityCenter = Definitions::GetDistrictDefinitions()
                                  .At(static_cast<uint>(pkData->m_eDistrictType))
                                  ->GetTypeHash() == 0x8a32007d;
}

// Linux XP2 RVA 0x27281a0
void Instance::Fill(const GameCore::District::Instance* pkDistrict, GameCore::District::Reflection::Variants1* pkData, bool) {
    pkData->m_eOwner = pkDistrict->GetOwner();
    pkData->m_iCityID = pkDistrict->m_iCityID.get();
    pkData->m_iGarrisonDamage = pkDistrict->m_iGarrisonDamage.get();
    pkData->m_iOuterDefensesDamage = pkDistrict->m_iOuterDefensesDamage.get();
    pkData->m_iRemainingAttacks = pkDistrict->m_iRemainingAttacks.get();
    pkData->m_iExtraRegionalRange = pkDistrict->m_iExtraRegionalRange.get();
    pkData->m_iExtraRegionalEntertainment = pkDistrict->m_iExtraRegionalEntertainment.get();
    pkData->m_bIsComplete = pkDistrict->m_bIsComplete.get();
    pkData->m_bUnderSiege = pkDistrict->m_bUnderSiege.get();
    pkDistrict->GetCity();
    pkData->m_bIsPillaged = pkDistrict->IsPillaged();
    pkData->m_bIsComplete = pkDistrict->IsComplete();
    pkData->m_iAirSlots = pkDistrict->GetAirSlots();
    pkData->m_aChildUnits.clear();
    pkDistrict->GetAirUnits(pkData->m_aChildUnits);
}

// Linux XP2 RVA 0x2728260
void Instance::Update(const GameCore::District::Instance* pkDistrict, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::District::Reflection::Constants1 kConstants;
        GameCore::District::Reflection::Variants1 kVariants;
        Fill(pkDistrict, &kConstants);
        Fill(pkDistrict, &kVariants, false);
    }
    Fill(pkDistrict, &m_kConstants);
    Fill(pkDistrict, &m_kVariants, false);
}

// Linux XP2 RVA 0x27282f0
void Instance::Update(const GameCore::Cache::District::EventStream::Entry & kEventData, bool) {
    m_kConstants = kEventData.m_kConstants;
    m_kVariants = kEventData.m_kVariants;
}

// Linux XP2 RVA 0x2728310
GameCore::PlayerTypes Instance::GetOwner() const {
    return m_kVariants.m_eOwner;
}

// Linux XP2 RVA 0x2728320
int Instance::GetDamage(GameCore::DefenseTypes eDefenseType) const {
    switch (static_cast<unsigned int>(eDefenseType)) {
    case 0x5e97d629: return m_kVariants.m_iGarrisonDamage;
    case 0x6da56a3d: return m_kVariants.m_iOuterDefensesDamage;
    default: return -1;
    }
}

// Linux XP2 RVA 0x2728610
int Instance::GetAirUnitCount() const {
    return m_kVariants.m_aChildUnits.size();
}

// Linux XP2 RVA 0x2728710
int Instance::GetAirSlots() const {
    return m_kVariants.m_iAirSlots;
}

// Linux XP2 RVA 0x2728340
int Instance::GetMaxDamage(GameCore::DefenseTypes eDefenseType) const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->GetMaxDamage(eDefenseType);
    return -1;
}

// Linux XP2 RVA 0x2728380
GameCore::FixedPoint Instance::GetBaseDefenseStrength() const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->GetBaseDefenseStrength();
    return -1;
}

// Linux XP2 RVA 0x27283d0
GameCore::FixedPoint Instance::GetDefenseStrength() const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->GetDefenseStrength(false);
    return -1;
}

// Linux XP2 RVA 0x2728420
GameCore::FixedPoint Instance::GetAttackStrength() const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->GetAttackStrength(false);
    return -1;
}

// Linux XP2 RVA 0x2728470
bool Instance::CanAttack() const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->CanAttack();
    return false;
}

// Linux XP2 RVA 0x27284b0
GameCore::FixedPoint Instance::GetYield(GameCore::YieldTypes eYield) const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->GetYield(eYield);
    return -1;
}

// Linux XP2 RVA 0x2728510
GameCore::FixedPoint Instance::GetAdjacencyYield(GameCore::YieldTypes eYield) const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->GetAdjacencyYield(eYield, true);
    return -1;
}

// Linux XP2 RVA 0x27285d0
int Instance::GetYieldIncludingBuildings(GameCore::YieldTypes eYield) const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->GetYieldIncludingBuildings(eYield);
    return -1;
}

// Linux XP2 RVA 0x2728620
bool Instance::GetAirUnits(ComponentIDArray& kUnitList) {
    for (auto child = m_kVariants.m_aChildUnits.begin(); child != m_kVariants.m_aChildUnits.end(); ++child) {
        if (child->GetType() != 1) continue;
        auto* unit = Context::GetPlayer(GetOwner()).GetUnits().Find(child->GetID());
        if (unit && !unit->IsDelayedDeath() && unit->GetDomain() == static_cast<GameCore::DomainTypes>(1)) kUnitList.push_back(unit->GetComponentID());
    }
    return kUnitList.size() != 0;
}

Instance::Instance() = default;
}

namespace GameCore::Cache::District {

// Linux XP2 RVA 0x2728250
void Instance::Uninitialize() {
    m_kVariants.m_aChildUnits.clear();
}

} // namespace GameCore::Cache::District
