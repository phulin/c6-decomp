#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/MemberDamage.inl"

namespace GameCore::Combat {

// Linux XP2 RVA 0x21678a0
inline int Results::GetDamageTo(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetDamageTo();
}

} // namespace GameCore::Combat
