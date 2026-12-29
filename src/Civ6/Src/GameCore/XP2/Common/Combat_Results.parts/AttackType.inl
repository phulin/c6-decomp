#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"

namespace GameCore::Combat {

// Linux XP2 RVA 0x21b9930
inline CombatTypes Results::GetType() const { return m_eCombatType; }

// Linux XP2 RVA 0x28e0a00
inline bool Results::GetAttackIsRanged() const { return m_eCombatType == CombatTypes::COMBAT_RANGED; }

// Linux XP2 RVA 0x28e0a10
inline bool Results::GetAttackIsBombard() const { return m_eCombatType == CombatTypes::COMBAT_BOMBARD; }

// Linux XP2 RVA 0x28e0a20
inline bool Results::GetDefenderRetaliates() const { return m_bDefenderRetaliates; }

} // namespace GameCore::Combat
