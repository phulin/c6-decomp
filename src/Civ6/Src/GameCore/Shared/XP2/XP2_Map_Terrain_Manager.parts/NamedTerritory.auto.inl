#pragma once
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Map::Terrain {
inline AutoVariableString NamedTerritory::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eNamedTerritory=%i, m_iTerritory=%i, m_uiDiscoveringCivHash=%i, m_szCustomName=%s",
        m_eNamedTerritory, m_iTerritory, m_uiDiscoveringCivHash, m_szCustomName.c_str());
    return text;
}
}
