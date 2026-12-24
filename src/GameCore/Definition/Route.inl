#pragma once

#include "GameCore/Definition/Route.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x261fb00
inline uint32 Route::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
