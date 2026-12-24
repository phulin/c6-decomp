#pragma once

#include "GameCore/Map/River/Instance.hpp"

namespace GameCore::Map::River {

// Linux XP2 RVA 0x21d5a00
inline const GameCore::Map::River::PlotIndexVector & Instance::GetRiverFloodplains() const {
    return m_aFloodplainIndices;
}

} // namespace GameCore::Map::River
