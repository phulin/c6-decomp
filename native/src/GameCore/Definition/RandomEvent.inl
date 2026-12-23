#pragma once

#include "GameCore/Definition/RandomEvent.hpp"

// Linux XP2 RVA 0x2973fd0
inline int32 GameCore::Definition::RandomEvent::GetHexes() const {
    return m_Hexes;
}

// Linux XP2 RVA 0x2974670
inline bool GameCore::Definition::RandomEvent::IsGlobal() const {
    return m_Global;
}

// Linux XP2 RVA 0x2974940
inline int32 GameCore::Definition::RandomEvent::GetSpacing() const {
    return m_Spacing;
}

// Linux XP2 RVA 0x2752700
inline uint32 GameCore::Definition::RandomEvent::GetEffectOperatorTypeHash() const {
    return m_EffectOperatorTypeHash;
}

// Linux XP2 RVA 0x2a134e0
inline const GameCore::Definition::Feature * GameCore::Definition::RandomEvent::GetNaturalWonderReference() const { return m_NaturalWonderReference; }
