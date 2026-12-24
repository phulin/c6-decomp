#pragma once

#include "GameCore/Definition/DiplomaticAction.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2017fb0
inline uint32 DiplomaticAction::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2ab6dd0
inline int32 DiplomaticAction::GetDuration() const {
    return m_Duration;
}

} // namespace GameCore::Definition
