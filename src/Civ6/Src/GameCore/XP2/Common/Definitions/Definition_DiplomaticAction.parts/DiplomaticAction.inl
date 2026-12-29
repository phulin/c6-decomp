#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"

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
