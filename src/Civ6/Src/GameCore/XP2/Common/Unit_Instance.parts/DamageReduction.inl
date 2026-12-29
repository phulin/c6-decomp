#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"

// Linux XP2 RVA 0x28e07b0
inline bool GameCore::Unit::CombatModifiers::IsNoReductionForDamage() const { return m_bNoReductionForDamage; }

// Linux XP2 RVA 0x28e07a0
inline int GameCore::Unit::CombatModifiers::GetStrengthReductionForDamageModifier() const { return m_iStrengthReductionForDamageModifier; }
