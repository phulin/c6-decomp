#pragma once

#include "GameCore/Combat/Results.inl"

namespace GameCore::Combat {

// Linux XP2 RVA 0x265afe0
inline int Results::GetFinalDamageTo(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetFinalDamageTo();
}

} // namespace GameCore::Combat
