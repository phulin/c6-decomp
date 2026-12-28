#include "GameCore/Combat/AttackType.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Combat/Results.inl"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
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





// Linux XP2 RVA 0x28e3e10
void GameCore::Combat::Results::SetDefenderCaptured(bool value) { this->m_bDefenderCaptured = value; }







// Linux XP2 RVA 0x28e3e20
void GameCore::Combat::Results::SetWMDStrikeRange(int value) { this->m_iWMDStrikeRange = value; }















namespace GameCore::Combat {

// Linux XP2 RVA 0x28e3120
void Results::Clear() {
    m_kTargetLocation.SetInvalid();
    m_kAltSourceLocation.SetInvalid();
    m_eCombatType = CombatTypes::NO_COMBAT;
    m_eDefenseType = DefenseTypes::NO_DEFENSE;
    m_bAttackerAdvances = m_bDefenderRetaliates = false;
    m_bDefenderCaptured = m_bLocationPillaged = false;
    m_eWMDType = WMDTypes::NO_WMD;
    m_bVisualize = m_bAttackedAdvancedVis = false;
    m_iWMDStrikeRange = 0;
    m_eWMDStatus = WMD_NONE;
    for (int i = 0; i < MEMBER_COUNT; ++i) {
        m_pUnits[i] = nullptr;
        m_pDistricts[i] = nullptr;
        m_kCombatMembers[i].Clear();
    }
    m_iDamageMemberCount = 0;
}

// Linux XP2 RVA 0x28e3000
Results& Results::operator=(const Results& rhs) {
    m_kTargetLocation = rhs.m_kTargetLocation;
    m_kAltSourceLocation = rhs.m_kAltSourceLocation;
    m_eCombatType = rhs.m_eCombatType;
    m_bAttackerAdvances = rhs.m_bAttackerAdvances;
    m_bDefenderCaptured = rhs.m_bDefenderCaptured;
    m_bLocationPillaged = rhs.m_bLocationPillaged;
    m_bDefenderRetaliates = rhs.m_bDefenderRetaliates;
    m_bVisualize = rhs.m_bVisualize;
    m_bAttackedAdvancedVis = rhs.m_bAttackedAdvancedVis;
    m_eWMDType = rhs.m_eWMDType;
    m_iWMDStrikeRange = rhs.m_iWMDStrikeRange;
    m_eWMDStatus = rhs.m_eWMDStatus;
    m_eDefenseType = rhs.m_eDefenseType;
    for (int i = 0; i < MEMBER_COUNT; ++i) {
        m_pUnits[i] = rhs.m_pUnits[i];
        m_pDistricts[i] = rhs.m_pDistricts[i];
        m_kCombatMembers[i] = rhs.m_kCombatMembers[i];
    }
    m_iDamageMemberCount = rhs.m_iDamageMemberCount;
    for (int i = 0; i < m_iDamageMemberCount; ++i)
        m_kDamageMembers[i] = rhs.m_kDamageMembers[i];
    return *this;
}

// Linux XP2 RVA 0x28e3290
void Results::SetDamageMemberCount(int iDamageMemberCount) {
    m_iDamageMemberCount = iDamageMemberCount > MAX_DAMAGE_MEMBER_COUNT
        ? MAX_DAMAGE_MEMBER_COUNT : iDamageMemberCount;
}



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

// Linux XP2 RVA 0x28e3df0
void Results::SetLocation(const PlotCoord* pkLocation) { if (pkLocation) m_kTargetLocation = *pkLocation; }

// Linux XP2 RVA 0x28e3e00
void Results::SetAltSourceLocation(const PlotCoord* pkLocation) {
    if (pkLocation) m_kAltSourceLocation = *pkLocation;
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

// Linux XP2 RVA 0x28e39c0
const char* Results::GetMemberTypeName(CombatMemberTypes eMemberType) const {
    const auto* member = GetCombatMember(eMemberType);
    if (!member || !member->IsValid()) return "Unknown";
    if (member->IsUnit()) {
        if (const auto* unit = Unit::CManager::GetUnit(member->GetUnitID()))
            return Types::GetName(unit->GetType());
    } else if (member->IsDistrict()) {
        if (const auto* district = City::CManager::GetDistrict(member->GetDistrictID()))
            return Types::GetName(district->GetType());
    }
    return "Unknown";
}





// Linux XP2 RVA 0x28e3b60
const char* Results::GetDefenseName(DefenseTypes eType) {
    switch (eType) {
    case DefenseTypes::NO_DEFENSE: return "NO_DEFENSE";
    case DefenseTypes::DISTRICT_DEFENSE_OUTER: return "DISTRICT_DEFENSE_OUTER";
    case DefenseTypes::DISTRICT_DEFENSE_GARRISON: return "DISTRICT_DEFENSE_GARRISON";
    default: return "Unknown";
    }
}

// Linux XP2 RVA 0x28e3ab0
const char* Results::GetCombatName() const { return GetCombatName(m_eCombatType); }

// Linux XP2 RVA 0x28e3b50
const char* Results::GetDefenseName() const { return GetDefenseName(m_eDefenseType); }

// Linux XP2 RVA 0x28e3ba0
const char* Results::GetCombatVsName() const { return GetCombatVsName(GetVersusType()); }





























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
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Combat_Results.cpp", 323, 51, 0)
        Data::TypedVariantMap;
    m_kCombatMembers[MEMBER_ATTACKER].Write(*attacker);
    kTo.SetVariant(0x55592f25, attacker);

    auto* defender = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Combat_Results.cpp", 327, 51, 0)
        Data::TypedVariantMap;
    m_kCombatMembers[MEMBER_DEFENDER].Write(*defender);
    kTo.SetVariant(0x9eb82c8b, defender);

    auto* interceptor = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Combat_Results.cpp", 331, 51, 0)
        Data::TypedVariantMap;
    m_kCombatMembers[MEMBER_INTERCEPTOR].Write(*interceptor);
    kTo.SetVariant(0x2eea931f, interceptor);

    auto* antiAir = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Combat_Results.cpp", 335, 51, 0)
        Data::TypedVariantMap;
    m_kCombatMembers[MEMBER_ANTI_AIR].Write(*antiAir);
    kTo.SetVariant(0x1d6a8599, antiAir);
    kTo.SetVariant(0x19d2b3f6, 0);
}

} // namespace GameCore::Combat
