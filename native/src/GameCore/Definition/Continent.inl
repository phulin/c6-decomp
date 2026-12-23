#pragma once

#include "GameCore/Definition/Continent.hpp"

// Linux XP2 RVA 0x295bd10
inline uint32 GameCore::Definition::Continent::GetCollectionIndex() const {
    return m_CollectionIndex;
}
