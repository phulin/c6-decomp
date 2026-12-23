#pragma once

#include "GameCore/Definition/Discussion.hpp"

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
