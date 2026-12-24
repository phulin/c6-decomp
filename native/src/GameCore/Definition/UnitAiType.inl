#pragma once

#include "GameCore/Definition/UnitAiType.hpp"

// Linux XP2 RVA 0x214f220
inline uint32 GameCore::Definition::UnitAiType::GetCollectionIndex() const {
    return m_CollectionIndex;
}
