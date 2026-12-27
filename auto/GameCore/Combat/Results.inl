#pragma once
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Combat/Results.inl"
#include "Localization/String.hpp"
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
