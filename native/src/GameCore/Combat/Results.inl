#pragma once

#include "GameCore/Combat/Results.hpp"

namespace GameCore::Combat {

// Linux XP2 RVA 0x21009d0
inline Unit::Instance* Results::GetUnit(CombatMemberTypes memberType) const {
    return m_pUnits[memberType];
}

// Linux XP2 RVA 0x21009e0
inline const Member* Results::GetCombatMember(CombatMemberTypes memberType) const {
    return static_cast<unsigned>(memberType) < MEMBER_COUNT ? &m_kCombatMembers[memberType] : nullptr;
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

} // namespace GameCore::Combat
