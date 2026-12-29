#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "au/GameCore/Cache/District/InstanceUpdate.cpp.h"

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

} // namespace GameCore::Cache::District
