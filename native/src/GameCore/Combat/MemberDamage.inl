#pragma once

#include "GameCore/Combat/Member.inl"

namespace GameCore::Combat {

// Linux XP2 RVA 0x2168330
inline int Member::GetDamageTo() const { return m_iDamageTo; }

// Linux XP2 RVA 0x28e0830
inline int Member::GetCombatStrength() const { return m_iCombatStrength; }

// Linux XP2 RVA 0x28e0840
inline int Member::GetStrengthModifier() const { return m_iStrengthModifier; }

} // namespace GameCore::Combat
