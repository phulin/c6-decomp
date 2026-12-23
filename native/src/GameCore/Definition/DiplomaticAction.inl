#pragma once

#include "GameCore/Definition/DiplomaticAction.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2017fb0
inline uint32 DiplomaticAction::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
