#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
inline const GameEffects::ModifierObjectReferenceList & GameEffects::CombatProposals::GetCollection() const { return m_Objects; }
inline GameEffects::CombatProposals::CombatProposedEvent & GameEffects::CombatProposals::GetCombatProposedEvent() { return m_CombatProposedEvent; }
