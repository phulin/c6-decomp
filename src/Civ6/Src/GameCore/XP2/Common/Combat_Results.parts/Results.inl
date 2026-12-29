#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"

namespace GameCore::Combat {

// Linux XP2 RVA 0x21009d0
inline Unit::Instance* Results::GetUnit(CombatMemberTypes memberType) const {
    return m_pUnits[memberType];
}

// Linux XP2 RVA 0x21009e0
inline const Member* Results::GetCombatMember(CombatMemberTypes memberType) const {
    return static_cast<unsigned>(memberType) < MEMBER_COUNT ? &m_kCombatMembers[memberType] : nullptr;
}

// Linux XP2 RVA 0x2100a10
inline const PlotCoord& Results::GetLocation() const {
    return m_kTargetLocation;
}

// Linux XP2 RVA 0x21b9920
inline void Results::SetLocation(const PlotCoord& kLocation) {
    m_kTargetLocation = kLocation;
}

// Linux XP2 RVA 0x26de520
inline void Results::SetType(GameCore::CombatTypes value) {
    this->m_eCombatType = value;
}

// Linux XP2 RVA 0x28e0480
inline void Results::SetWMDType(GameCore::WMDTypes value) {
    this->m_eWMDType = value;
}

// Linux XP2 RVA 0x28e0490
inline void Results::SetAltSourceLocation(const PlotCoord& kLocation) {
    m_kAltSourceLocation = kLocation;
}

// Linux XP2 RVA 0x28e06f0
inline void Results::SetAttackerAdvances(bool value) {
    m_bAttackerAdvances = value;
}

// Linux XP2 RVA 0x28e0700
inline void Results::SetDefenderRetaliates(bool value) {
    m_bDefenderRetaliates = value;
}

// Linux XP2 RVA 0x28e0610
inline void Results::SetDamageTo(CombatMemberTypes memberType, int iDamage) {
    m_kCombatMembers[memberType].SetDamageTo(iDamage);
}

// Linux XP2 RVA 0x28e0630
inline void Results::SetDamageFrom(CombatMemberTypes memberType, int iDamage) {
    m_kCombatMembers[memberType].SetDamageFrom(iDamage);
}

// Linux XP2 RVA 0x28e0650
inline void Results::SetFinalDamageTo(CombatMemberTypes memberType, int iFinalDamage) {
    m_kCombatMembers[memberType].SetFinalDamageTo(iFinalDamage);
}

} // namespace GameCore::Combat
