#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2038e00
inline uint32 Discussion::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2c4f9d0
inline uint32 Discussion::GetDiscussionTypeHash() const {
    return m_DiscussionTypeHash;
}

} // namespace GameCore::Definition
