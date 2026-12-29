#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Defeat.h"

// Linux XP2 RVA 0x295c750
inline uint32 GameCore::Definition::Defeat::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2a34a00
inline bool GameCore::Definition::Defeat::IsGlobal() const {
    return m_Global;
}
