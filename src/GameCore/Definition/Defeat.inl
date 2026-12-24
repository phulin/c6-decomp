#pragma once

#include "GameCore/Definition/Defeat.hpp"

// Linux XP2 RVA 0x295c750
inline uint32 GameCore::Definition::Defeat::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2a34a00
inline bool GameCore::Definition::Defeat::IsGlobal() const {
    return m_Global;
}
