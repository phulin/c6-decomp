#pragma once
#include "GameCore/Map/Terrain/Desert.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Map::Terrain {
inline AutoVariableString Desert::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDesert=%i, m_iTerritory=%i, m_uiDiscoveringCivHash=%i, m_szCustomName=%s",
        m_eDesert, m_iTerritory, m_uiDiscoveringCivHash, m_szCustomName.c_str());
    return text;
}
}
