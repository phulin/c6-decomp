#include "GameEffects/CombatProposals.hpp"

// Linux XP2 RVA 0x2341480
const GameEffects::ModifierObjectReferenceList & GameEffects::CombatProposals::GetCollection() const { return m_Objects; }

// Linux XP2 RVA 0x2399890
GameEffects::CombatProposals::CombatProposedEvent & GameEffects::CombatProposals::GetCombatProposedEvent() { return m_CombatProposedEvent; }
