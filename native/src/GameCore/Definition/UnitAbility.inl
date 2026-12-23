#pragma once

#include "GameCore/Definition/UnitAbility.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e3340
inline uint32 UnitAbility::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
