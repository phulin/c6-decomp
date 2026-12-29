#pragma once

#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2bd0fe0
inline int Route::Portal::Instance::GetEntrancePlotIndex() const {
    return m_iEntrancePlotIndex;
}

// Linux XP2 RVA 0x26b1140
inline const GameCore::Map::Route::Portal::Instance::SourcePlotVector & Route::Portal::Instance::GetSourcePlots() const {
    return m_aSourcePlots;
}

} // namespace GameCore::Map
