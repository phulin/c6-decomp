#pragma once

#include "GameCore/Definition/UnitAiType.hpp"

// Linux XP2 RVA 0x214f220
inline uint32 GameCore::Definition::UnitAiType::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2159a40
inline uint32 GameCore::Definition::UnitAiType::GetAiTypeHash() const {
    return m_AiTypeHash;
}
