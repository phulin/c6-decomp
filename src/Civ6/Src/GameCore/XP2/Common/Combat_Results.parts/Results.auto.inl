#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.inl"
#include "Reconstruction/inc/Localization/String.hpp"
inline const GameCore::PlotCoord & GameCore::Combat::Results::GetAltSourceLocation() const { return m_kAltSourceLocation; }
inline bool GameCore::Combat::Results::GetAttackerAdvances() const { return m_bAttackerAdvances; }
inline bool GameCore::Combat::Results::GetLocationIsPillaged() const { return m_bLocationPillaged; }
inline void GameCore::Combat::Results::SetLocationIsPillaged(bool value) { this->m_bLocationPillaged = value; }
inline GameCore::WMDTypes GameCore::Combat::Results::GetWMDType() const { return m_eWMDType; }
inline GameCore::WMDStatus GameCore::Combat::Results::GetWMDStatus() const { return m_eWMDStatus; }
inline void GameCore::Combat::Results::SetWMDStatus(GameCore::WMDStatus value) { this->m_eWMDStatus = value; }
inline void GameCore::Combat::Results::SetVisualizeCombat(bool value) { this->m_bVisualize = value; }
inline bool GameCore::Combat::Results::GetAttackerAdvancedVisualization() const { return m_bAttackedAdvancedVis; }
inline void GameCore::Combat::Results::SetAttackerAdvancedVisualization(bool value) { this->m_bAttackedAdvancedVis = value; }
inline GameCore::DefenseTypes GameCore::Combat::Results::GetDefenseType() const { return m_eDefenseType; }
inline void GameCore::Combat::Results::SetDefenseType(GameCore::DefenseTypes value) { this->m_eDefenseType = value; }
namespace GameCore::Combat {
inline Member* Results::EditCombatMember(CombatMemberTypes memberType) {
    return static_cast<unsigned>(memberType) < MEMBER_COUNT ? &m_kCombatMembers[memberType] : nullptr;
}
}
namespace GameCore::Combat {
inline const char* Results::GetCombatName(CombatTypes eType) {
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
}
namespace GameCore::Combat {
inline const char* Results::GetCombatVsName(CombatVersusTypes eType) {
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
}
namespace GameCore::Combat {
inline void Results::AddPreviewText(CombatMemberTypes memberType, Member::PreviewTextType eType,
        const Localization::String& str) {
    m_kCombatMembers[memberType].AddPreviewText(eType, str);
}
}
namespace GameCore::Combat {
inline int Results::GetDamageFrom(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetDamageFrom();
}
}
namespace GameCore::Combat {
inline int Results::GetDefenseDamageTo(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetDefenseDamageTo();
}
}
namespace GameCore::Combat {
inline void Results::SetDefenseDamageTo(CombatMemberTypes memberType, int iDamage) {
    m_kCombatMembers[memberType].SetDefenseDamageTo(iDamage);
}
}
namespace GameCore::Combat {
inline void Results::SetFinalDefenseDamageTo(CombatMemberTypes memberType, int iFinalDamage) {
    m_kCombatMembers[memberType].SetFinalDefenseDamageTo(iFinalDamage);
}
}
namespace GameCore::Combat {
inline void Results::SetMaxHitPoints(CombatMemberTypes memberType, int iMaxHitPoints) {
    m_kCombatMembers[memberType].SetMaxHitPoints(iMaxHitPoints);
}
}
namespace GameCore::Combat {
inline void Results::SetMaxDefenseHitPoints(CombatMemberTypes memberType, int iMaxDefenseHitPoints) {
    m_kCombatMembers[memberType].SetMaxDefenseHitPoints(iMaxDefenseHitPoints);
}
}
namespace GameCore::Combat {
inline int Results::GetCombatStrength(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetCombatStrength();
}
}
namespace GameCore::Combat {
inline void Results::SetCombatStrength(CombatMemberTypes memberType, int iCombatStrength) {
    m_kCombatMembers[memberType].SetCombatStrength(iCombatStrength);
}
}
namespace GameCore::Combat {
inline int Results::GetStrengthModifier(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetStrengthModifier();
}
}
namespace GameCore::Combat {
inline void Results::SetStrengthModifier(CombatMemberTypes memberType, int iStrengthModifier) {
    m_kCombatMembers[memberType].SetStrengthModifier(iStrengthModifier);
}
}
namespace GameCore::Combat {
inline int Results::GetExperience(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetExperience();
}
}
namespace GameCore::Combat {
inline void Results::SetExperience(CombatMemberTypes memberType, int iExperience) {
    m_kCombatMembers[memberType].SetExperience(iExperience);
}
}
namespace GameCore::Combat {
inline void Results::SetEra(CombatMemberTypes memberType, EraTypes kEra) { m_kCombatMembers[memberType].SetEra(kEra); }
}
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
inline void GameCore::Combat::Results::SetDefenderCaptured(bool value) { this->m_bDefenderCaptured = value; }
inline void GameCore::Combat::Results::SetWMDStrikeRange(int value) { this->m_iWMDStrikeRange = value; }
namespace GameCore::Combat {
inline void Results::Clear() {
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
}
namespace GameCore::Combat {
inline Results& Results::operator=(const Results& rhs) {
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
}
namespace GameCore::Combat {
inline void Results::SetDamageMemberCount(int iDamageMemberCount) {
    m_iDamageMemberCount = iDamageMemberCount > MAX_DAMAGE_MEMBER_COUNT
        ? MAX_DAMAGE_MEMBER_COUNT : iDamageMemberCount;
}
}
namespace GameCore::Combat {
inline void Results::SetLocation(const PlotCoord* pkLocation) { if (pkLocation) m_kTargetLocation = *pkLocation; }
}
namespace GameCore::Combat {
inline void Results::SetAltSourceLocation(const PlotCoord* pkLocation) {
    if (pkLocation) m_kAltSourceLocation = *pkLocation;
}
}
namespace GameCore::Combat {
inline const char* Results::GetMemberTypeName(CombatMemberTypes eMemberType) const {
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
}
namespace GameCore::Combat {
inline const char* Results::GetDefenseName(DefenseTypes eType) {
    switch (eType) {
    case DefenseTypes::NO_DEFENSE: return "NO_DEFENSE";
    case DefenseTypes::DISTRICT_DEFENSE_OUTER: return "DISTRICT_DEFENSE_OUTER";
    case DefenseTypes::DISTRICT_DEFENSE_GARRISON: return "DISTRICT_DEFENSE_GARRISON";
    default: return "Unknown";
    }
}
}
namespace GameCore::Combat {
inline const char* Results::GetCombatName() const { return GetCombatName(m_eCombatType); }
}
namespace GameCore::Combat {
inline const char* Results::GetDefenseName() const { return GetDefenseName(m_eDefenseType); }
}
namespace GameCore::Combat {
inline const char* Results::GetCombatVsName() const { return GetCombatVsName(GetVersusType()); }
}
