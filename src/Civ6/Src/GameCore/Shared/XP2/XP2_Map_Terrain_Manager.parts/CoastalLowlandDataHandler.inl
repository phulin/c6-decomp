#pragma once

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2df2660
inline GameCore::Map::Terrain::CoastalLowlandList & CoastalLowlandDataHandler::EditList() {
    return m_aCoastalLowlands.edit();
}

} // namespace GameCore::Map::Terrain
