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
