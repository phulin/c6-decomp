#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x261fb00
inline uint32 Route::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
