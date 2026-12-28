#pragma once
#include "GameCore/Map/Terrain/NamedTerritory.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Map::Terrain {
inline AutoVariableString NamedTerritory::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eNamedTerritory=%i, m_iTerritory=%i, m_uiDiscoveringCivHash=%i, m_szCustomName=%s",
        m_eNamedTerritory, m_iTerritory, m_uiDiscoveringCivHash, m_szCustomName.c_str());
    return text;
}
}
