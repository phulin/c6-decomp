#pragma once
#include "GameEffects/CombatProposals.hpp"
inline const GameEffects::ModifierObjectReferenceList & GameEffects::CombatProposals::GetCollection() const { return m_Objects; }
inline GameEffects::CombatProposals::CombatProposedEvent & GameEffects::CombatProposals::GetCombatProposedEvent() { return m_CombatProposedEvent; }
