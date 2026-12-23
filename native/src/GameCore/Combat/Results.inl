#pragma once

#include "GameCore/Combat/Results.hpp"

namespace GameCore::Combat {

// Linux XP2 RVA 0x21009e0
inline const Member* Results::GetCombatMember(CombatMemberTypes memberType) const {
    return static_cast<unsigned>(memberType) < MEMBER_COUNT ? &m_kCombatMembers[memberType] : nullptr;
}

} // namespace GameCore::Combat
