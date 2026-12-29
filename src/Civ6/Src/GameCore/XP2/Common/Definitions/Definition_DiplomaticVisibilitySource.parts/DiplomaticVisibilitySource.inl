#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"

// Linux XP2 RVA 0x21b6f80
inline uint32 GameCore::Definition::DiplomaticVisibilitySource::GetTypeHash() const {
    return m_VisibilitySourceTypeHash;
}

// Linux XP2 RVA 0x21b6fa0
inline uint32 GameCore::Definition::DiplomaticVisibilitySource::GetCollectionIndex() const {
    return m_CollectionIndex;
}
