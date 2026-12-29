#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.inl"

namespace GameCore::Combat {

// Linux XP2 RVA 0x265afe0
inline int Results::GetFinalDamageTo(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetFinalDamageTo();
}

} // namespace GameCore::Combat
