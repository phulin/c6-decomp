#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2602650
inline uint32 RandomEvent::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2974410
inline int32 RandomEvent::GetClimateChangePoints() const {
    return m_ClimateChangePoints;
}

} // namespace GameCore::Definition
