#pragma once

#include "GameCore/Definition/GreatPersonIndividual.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20591d0
inline uint32 GreatPersonIndividual::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
