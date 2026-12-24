#pragma once

#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"

// Linux XP2 RVA 0x21b6f80
inline uint32 GameCore::Definition::DiplomaticVisibilitySource::GetTypeHash() const {
    return m_VisibilitySourceTypeHash;
}

// Linux XP2 RVA 0x21b6fa0
inline uint32 GameCore::Definition::DiplomaticVisibilitySource::GetCollectionIndex() const {
    return m_CollectionIndex;
}
