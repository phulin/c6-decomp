#pragma once

#include "GameCore/Map/Route/Portal/Instance.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2bd0fe0
inline int Route::Portal::Instance::GetEntrancePlotIndex() const {
    return m_iEntrancePlotIndex;
}

} // namespace GameCore::Map
