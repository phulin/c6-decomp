#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"

// Linux XP2 RVA 0x295bd10
inline uint32 GameCore::Definition::Continent::GetCollectionIndex() const {
    return m_CollectionIndex;
}
