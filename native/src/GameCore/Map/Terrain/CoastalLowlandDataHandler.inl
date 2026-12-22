#pragma once

#include "GameCore/Map/Terrain/CoastalLowlandDataHandler.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2df2660
inline GameCore::Map::Terrain::CoastalLowlandList & CoastalLowlandDataHandler::EditList() {
    return m_aCoastalLowlands.edit();
}

} // namespace GameCore::Map::Terrain
