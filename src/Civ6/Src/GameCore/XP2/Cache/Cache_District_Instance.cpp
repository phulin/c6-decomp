#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"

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
    if (eDefenseType == static_cast<GameCore::DefenseTypes>(0x5e97d629)) return m_kVariants.m_iGarrisonDamage;
    if (eDefenseType == static_cast<GameCore::DefenseTypes>(0x6da56a3d)) return m_kVariants.m_iOuterDefensesDamage;
    return -1;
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
    for (auto it = m_kVariants.m_aChildUnits.begin(); it != m_kVariants.m_aChildUnits.end(); ++it) {
        if (it->GetType() == 1) {
            const auto & pkPlayer = Context::GetPlayer(GetOwner());
            const auto & pkPlayerUnits = pkPlayer.GetUnits();
            const auto * pkUnit = pkPlayerUnits.Find(it->GetID());
            if (pkUnit && !pkUnit->IsDelayedDeath() && pkUnit->GetDomain() == static_cast<GameCore::DomainTypes>(1)) {
                kUnitList.push_back(pkUnit->GetComponentID());
            }
        }
    }
    return kUnitList.size() > 0;
}

Instance::Instance() = default;
}

namespace GameCore::Cache::District {

// Linux XP2 RVA 0x2728250
void Instance::Uninitialize() {
    m_kVariants.m_aChildUnits.clear();
}

} // namespace GameCore::Cache::District

using CacheDistrict = GameCore::Cache::District::Instance;
template uint ReflectedIDContainer<CacheDistrict, 8, 16>::Size() const;
template const CacheDistrict* ReflectedIDContainer<CacheDistrict, 8, 16>::BeginIndex(int*) const;
template const CacheDistrict* ReflectedIDContainer<CacheDistrict, 8, 16>::NextIndex(int*) const;
