#pragma once

#include "GameCore/Combat/Results.inl"
#include "GameCore/Combat/MemberDamage.inl"

namespace GameCore::Combat {

// Linux XP2 RVA 0x21678a0
inline int Results::GetDamageTo(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetDamageTo();
}

} // namespace GameCore::Combat
