#include "GameCore/Player/ComponentID.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Combat/Results.hpp"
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

// Linux XP2 RVA 0x2100a10
const GameCore::PlotCoord & GameCore::Combat::Results::GetLocation() const { return m_kTargetLocation; }

// Linux XP2 RVA 0x28e07d0
const GameCore::PlotCoord & GameCore::Combat::Results::GetAltSourceLocation() const { return m_kAltSourceLocation; }

// Linux XP2 RVA 0x21b9930
GameCore::CombatTypes GameCore::Combat::Results::GetType() const { return m_eCombatType; }

// Linux XP2 RVA 0x26de520
void GameCore::Combat::Results::SetType(GameCore::CombatTypes value) { this->m_eCombatType = value; }

// Linux XP2 RVA 0x28e09b0
bool GameCore::Combat::Results::GetAttackerAdvances() const { return m_bAttackerAdvances; }

// Linux XP2 RVA 0x28e06f0
void GameCore::Combat::Results::SetAttackerAdvances(bool value) { this->m_bAttackerAdvances = value; }

// Linux XP2 RVA 0x28e0a20
bool GameCore::Combat::Results::GetDefenderRetaliates() const { return m_bDefenderRetaliates; }

// Linux XP2 RVA 0x28e0700
void GameCore::Combat::Results::SetDefenderRetaliates(bool value) { this->m_bDefenderRetaliates = value; }

// Linux XP2 RVA 0x28e3e10
void GameCore::Combat::Results::SetDefenderCaptured(bool value) { this->m_bDefenderCaptured = value; }

// Linux XP2 RVA 0x28e0a40
bool GameCore::Combat::Results::GetLocationIsPillaged() const { return m_bLocationPillaged; }

// Linux XP2 RVA 0x28e07c0
void GameCore::Combat::Results::SetLocationIsPillaged(bool value) { this->m_bLocationPillaged = value; }

// Linux XP2 RVA 0x28e0510
GameCore::WMDTypes GameCore::Combat::Results::GetWMDType() const { return m_eWMDType; }

// Linux XP2 RVA 0x28e0480
void GameCore::Combat::Results::SetWMDType(GameCore::WMDTypes value) { this->m_eWMDType = value; }

// Linux XP2 RVA 0x28e3e20
void GameCore::Combat::Results::SetWMDStrikeRange(int value) { this->m_iWMDStrikeRange = value; }

// Linux XP2 RVA 0x28e0a30
GameCore::WMDStatus GameCore::Combat::Results::GetWMDStatus() const { return m_eWMDStatus; }

// Linux XP2 RVA 0x28e3e30
void GameCore::Combat::Results::SetWMDStatus(GameCore::WMDStatus value) { this->m_eWMDStatus = value; }

// Linux XP2 RVA 0x28e07e0
void GameCore::Combat::Results::SetVisualizeCombat(bool value) { this->m_bVisualize = value; }

// Linux XP2 RVA 0x28e09c0
bool GameCore::Combat::Results::GetAttackerAdvancedVisualization() const { return m_bAttackedAdvancedVis; }

// Linux XP2 RVA 0x28e07f0
void GameCore::Combat::Results::SetAttackerAdvancedVisualization(bool value) { this->m_bAttackedAdvancedVis = value; }

// Linux XP2 RVA 0x28e09d0
GameCore::DefenseTypes GameCore::Combat::Results::GetDefenseType() const { return m_eDefenseType; }

// Linux XP2 RVA 0x28e0750
void GameCore::Combat::Results::SetDefenseType(GameCore::DefenseTypes value) { this->m_eDefenseType = value; }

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

// Linux XP2 RVA 0x21009e0
const Member* Results::GetCombatMember(CombatMemberTypes memberType) const {
    return static_cast<unsigned>(memberType) < MEMBER_COUNT ? &m_kCombatMembers[memberType] : nullptr;
}

// Linux XP2 RVA 0x28e0520
Member* Results::EditCombatMember(CombatMemberTypes memberType) {
    return static_cast<unsigned>(memberType) < MEMBER_COUNT ? &m_kCombatMembers[memberType] : nullptr;
}

// Linux XP2 RVA 0x21009d0
Unit::Instance* Results::GetUnit(CombatMemberTypes memberType) const { return m_pUnits[memberType]; }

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
    return member ? member->GetLocation() : PlotCoord();
}

// Linux XP2 RVA 0x21b9920
void Results::SetLocation(const PlotCoord& kLocation) { m_kTargetLocation = kLocation; }

// Linux XP2 RVA 0x28e3df0
void Results::SetLocation(const PlotCoord* pkLocation) { if (pkLocation) m_kTargetLocation = *pkLocation; }

// Linux XP2 RVA 0x28e0490
void Results::SetAltSourceLocation(const PlotCoord& kLocation) { m_kAltSourceLocation = kLocation; }

// Linux XP2 RVA 0x28e3e00
void Results::SetAltSourceLocation(const PlotCoord* pkLocation) {
    if (pkLocation) m_kAltSourceLocation = *pkLocation;
}

// Linux XP2 RVA 0x28e0a00
bool Results::GetAttackIsRanged() const { return m_eCombatType == CombatTypes::COMBAT_RANGED; }

// Linux XP2 RVA 0x28e0a10
bool Results::GetAttackIsBombard() const { return m_eCombatType == CombatTypes::COMBAT_BOMBARD; }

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

// Linux XP2 RVA 0x28e3ac0
const char* Results::GetCombatName(CombatTypes eType) {
    switch (eType) {
    case CombatTypes::NO_COMBAT: return "NO_COMBAT";
    case CombatTypes::COMBAT_MELEE: return "COMBAT_MELEE";
    case CombatTypes::COMBAT_RANGED: return "COMBAT_RANGED";
    case CombatTypes::COMBAT_BOMBARD: return "COMBAT_BOMBARD";
    case CombatTypes::COMBAT_AIR: return "COMBAT_AIR";
    case CombatTypes::COMBAT_ICBM: return "COMBAT_ICBM";
    case CombatTypes::COMBAT_RELIGIOUS: return "COMBAT_RELIGIOUS";
    default: return "Unknown";
    }
}

// Linux XP2 RVA 0x28e3bb0
const char* Results::GetCombatVsName(CombatVersusTypes eType) {
    switch (eType) {
    case CombatVersusTypes::COMBAT_VS_UNKNOWN: return "COMBAT_VS_UNKNOWN";
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT: return "COMBAT_UNIT_VS_UNIT";
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT: return "COMBAT_UNIT_VS_DISTRICT";
    case CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT: return "COMBAT_DISTRICT_VS_UNIT";
    case CombatVersusTypes::COMBAT_DISTRICT_VS_DISTRICT: return "COMBAT_DISTRICT_VS_DISTRICT";
    case CombatVersusTypes::COMBAT_UNIT_VS_LOCATION: return "COMBAT_UNIT_VS_LOCATION";
    case CombatVersusTypes::COMBAT_DISTRICT_VS_LOCATION: return "COMBAT_DISTRICT_VS_LOCATION";
    default: return "Unknown";
    }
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

// Linux XP2 RVA 0x26acd10
void Results::AddPreviewText(CombatMemberTypes memberType, Member::PreviewTextType eType,
        const Localization::String& str) {
    m_kCombatMembers[memberType].AddPreviewText(eType, str);
}

// Linux XP2 RVA 0x28e09e0
int Results::GetDamageFrom(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetDamageFrom();
}

// Linux XP2 RVA 0x28e0630
void Results::SetDamageFrom(CombatMemberTypes memberType, int iDamage) {
    m_kCombatMembers[memberType].SetDamageFrom(iDamage);
}

// Linux XP2 RVA 0x21678a0
int Results::GetDamageTo(CombatMemberTypes memberType) const { return m_kCombatMembers[memberType].GetDamageTo(); }

// Linux XP2 RVA 0x28e0610
void Results::SetDamageTo(CombatMemberTypes memberType, int iDamage) {
    m_kCombatMembers[memberType].SetDamageTo(iDamage);
}

// Linux XP2 RVA 0x265afe0
int Results::GetFinalDamageTo(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetFinalDamageTo();
}

// Linux XP2 RVA 0x28e0650
void Results::SetFinalDamageTo(CombatMemberTypes memberType, int iFinalDamage) {
    m_kCombatMembers[memberType].SetFinalDamageTo(iFinalDamage);
}

// Linux XP2 RVA 0x21678c0
int Results::GetDefenseDamageTo(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetDefenseDamageTo();
}

// Linux XP2 RVA 0x28e0710
void Results::SetDefenseDamageTo(CombatMemberTypes memberType, int iDamage) {
    m_kCombatMembers[memberType].SetDefenseDamageTo(iDamage);
}

// Linux XP2 RVA 0x28e0730
void Results::SetFinalDefenseDamageTo(CombatMemberTypes memberType, int iFinalDamage) {
    m_kCombatMembers[memberType].SetFinalDefenseDamageTo(iFinalDamage);
}

// Linux XP2 RVA 0x28e06b0
void Results::SetMaxHitPoints(CombatMemberTypes memberType, int iMaxHitPoints) {
    m_kCombatMembers[memberType].SetMaxHitPoints(iMaxHitPoints);
}

// Linux XP2 RVA 0x28e0760
void Results::SetMaxDefenseHitPoints(CombatMemberTypes memberType, int iMaxDefenseHitPoints) {
    m_kCombatMembers[memberType].SetMaxDefenseHitPoints(iMaxDefenseHitPoints);
}

// Linux XP2 RVA 0x28e1320
int Results::GetCombatStrength(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetCombatStrength();
}

// Linux XP2 RVA 0x28e0670
void Results::SetCombatStrength(CombatMemberTypes memberType, int iCombatStrength) {
    m_kCombatMembers[memberType].SetCombatStrength(iCombatStrength);
}

// Linux XP2 RVA 0x28e1340
int Results::GetStrengthModifier(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetStrengthModifier();
}

// Linux XP2 RVA 0x28e0690
void Results::SetStrengthModifier(CombatMemberTypes memberType, int iStrengthModifier) {
    m_kCombatMembers[memberType].SetStrengthModifier(iStrengthModifier);
}

// Linux XP2 RVA 0x28e0970
int Results::GetExperience(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetExperience();
}

// Linux XP2 RVA 0x28e06d0
void Results::SetExperience(CombatMemberTypes memberType, int iExperience) {
    m_kCombatMembers[memberType].SetExperience(iExperience);
}

// Linux XP2 RVA 0x28e0780
void Results::SetEra(CombatMemberTypes memberType, EraTypes kEra) { m_kCombatMembers[memberType].SetEra(kEra); }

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
