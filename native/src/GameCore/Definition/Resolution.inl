#pragma once

#include "GameCore/Definition/Resolution.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x203c6b0
inline uint32 Resolution::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x242c460
inline const ResolutionEffectReferenceCollection & Resolution::GetEffects() const {
    return m_Effects;
}

} // namespace GameCore::Definition
