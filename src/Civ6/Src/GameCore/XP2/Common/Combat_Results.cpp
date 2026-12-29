#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Combat/Results.cpp.h"

namespace GameCore::Combat {

// Linux XP2 RVA 0x28e2eb0
Results::Results()
    : m_eCombatType(CombatTypes::NO_COMBAT), m_eDefenseType(DefenseTypes::NO_DEFENSE),
      m_bAttackerAdvances(false), m_bDefenderRetaliates(true), m_bDefenderCaptured(false),
      m_bLocationPillaged(false), m_eWMDType(WMDTypes::NO_WMD), m_iWMDStrikeRange(0),
      m_eWMDStatus(WMD_NONE), m_bVisualize(false), m_bAttackedAdvancedVis(false),
      m_iDamageMemberCount(0) {
    for (int i = 0; i < MEMBER_COUNT; ++i) {
        m_pUnits[i] = nullptr;
        m_pDistricts[i] = nullptr;
    }
}

} // namespace GameCore::Combat

namespace GameCore::Combat {

// Linux XP2 RVA 0x28e31d0
void Results::SetUnit(CombatMemberTypes memberType, Unit::Instance* pkUnit) {
    m_pUnits[memberType] = pkUnit;
    auto& member = m_kCombatMembers[memberType];
    member.SetID(pkUnit ? Player::ComponentID(pkUnit->GetComponentID()) : Player::ComponentID());
    member.SetLocation(pkUnit ? pkUnit->GetLocation() : PlotCoord());
}

// Linux XP2 RVA 0x28e3280
District::Instance* Results::GetDistrict(CombatMemberTypes memberType) const { return m_pDistricts[memberType]; }

// Linux XP2 RVA 0x28e3910
void Results::SetDistrict(CombatMemberTypes memberType, District::Instance* pkDistrict) {
    m_pDistricts[memberType] = pkDistrict;
    auto& member = m_kCombatMembers[memberType];
    member.SetID(pkDistrict ? Player::ComponentID(pkDistrict->GetComponentID()) : Player::ComponentID());
    member.SetLocation(pkDistrict ? pkDistrict->GetLocation() : PlotCoord());
}

// Linux XP2 RVA 0x28e31b0
void Results::ClearSupportMembers() {
    SetUnit(MEMBER_ANTI_AIR, nullptr);
    SetUnit(MEMBER_INTERCEPTOR, nullptr);
}

// Linux XP2 RVA 0x28e3a70
PlotCoord Results::GetLocation(CombatMemberTypes memberType) const {
    const auto* member = GetCombatMember(memberType);
    if (member) return member->GetLocation();
    return PlotCoord();
}

// Linux XP2 RVA 0x28e32b0
CombatVersusTypes Results::GetVersusType() const {
    if (GetUnit(MEMBER_ATTACKER)) {
        if (GetDistrict(MEMBER_DEFENDER)) return CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT;
        return GetUnit(MEMBER_DEFENDER) ? CombatVersusTypes::COMBAT_UNIT_VS_UNIT
                                        : CombatVersusTypes::COMBAT_UNIT_VS_LOCATION;
    }
    if (GetDistrict(MEMBER_ATTACKER)) {
        if (GetDistrict(MEMBER_DEFENDER)) return CombatVersusTypes::COMBAT_DISTRICT_VS_DISTRICT;
        return GetUnit(MEMBER_DEFENDER) ? CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT
                                        : CombatVersusTypes::COMBAT_DISTRICT_VS_LOCATION;
    }
    return CombatVersusTypes::COMBAT_VS_UNKNOWN;
}

// Linux XP2 RVA 0x28e3350
void Results::Write(::Data::TypedVariantMap& kTo) {
    using Data::VariantValueType;
    kTo.SetVariant(0x95f2cf6e, m_kTargetLocation, VariantValueType::dvt_Coord2DInt32, 0x01000000);
    kTo.SetVariant(0xfb690aab, m_kAltSourceLocation, VariantValueType::dvt_Coord2DInt32, 0x01000000);
    kTo.SetVariant(0x82a7e998, static_cast<int>(m_eCombatType));
    kTo.SetVariant(0x3399a202, m_bAttackerAdvances);
    kTo.SetVariant(0x23adddf8, m_bDefenderRetaliates);
    kTo.SetVariant(0x38e3f060, m_bDefenderCaptured);
    kTo.SetVariant(0xef680bed, m_bLocationPillaged);
    kTo.SetVariant(0x19cc5583, m_bVisualize);
    kTo.SetVariant(0xffa71056, m_bAttackedAdvancedVis);
    kTo.SetVariant(0xf142173d, static_cast<int>(m_eDefenseType));
    kTo.SetVariant(0xa7c79e07, static_cast<int>(m_eWMDType));
    kTo.SetVariant(0x1bf8bff0, m_iWMDStrikeRange);
    kTo.SetVariant(0x2a10b898, static_cast<int>(m_eWMDStatus));

    auto* attacker = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Combat_Results.cpp"), 323, 51, 0)
        Data::TypedVariantMap;
    m_kCombatMembers[MEMBER_ATTACKER].Write(*attacker);
    kTo.SetVariant(0x55592f25, attacker);

    auto* defender = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Combat_Results.cpp"), 327, 51, 0)
        Data::TypedVariantMap;
    m_kCombatMembers[MEMBER_DEFENDER].Write(*defender);
    kTo.SetVariant(0x9eb82c8b, defender);

    auto* interceptor = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Combat_Results.cpp"), 331, 51, 0)
        Data::TypedVariantMap;
    m_kCombatMembers[MEMBER_INTERCEPTOR].Write(*interceptor);
    kTo.SetVariant(0x2eea931f, interceptor);

    auto* antiAir = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Combat_Results.cpp"), 335, 51, 0)
        Data::TypedVariantMap;
    m_kCombatMembers[MEMBER_ANTI_AIR].Write(*antiAir);
    kTo.SetVariant(0x1d6a8599, antiAir);
    kTo.SetVariant(0x19d2b3f6, 0);
}

} // namespace GameCore::Combat
