#pragma once
#include "GameCore/Map/Terrain/MountainRange.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Map::Terrain {
inline AutoVariableString MountainRange::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eMountainRange=%i, m_iTerritory=%i, m_uiDiscoveringCivHash=%i, m_szCustomName=%s",
        m_eMountainRange, m_iTerritory, m_uiDiscoveringCivHash, m_szCustomName.c_str());
    return text;
}
}
