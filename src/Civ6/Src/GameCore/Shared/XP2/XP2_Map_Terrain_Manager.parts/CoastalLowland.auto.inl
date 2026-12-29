#pragma once
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Map::Terrain {
inline AutoVariableString CoastalLowland::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eLowland=%i, m_iPlotIndex=%i, m_bFlooded=%i, m_bSubmerged=%i, m_bProtected=%i",
        m_eLowland, m_iPlotIndex, m_bFlooded, m_bSubmerged, m_bProtected);
    return text;
}
}
