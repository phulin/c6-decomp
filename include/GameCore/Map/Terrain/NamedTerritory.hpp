#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Map::Terrain {

class NamedTerritory {
public:
    NamedTerritory();
    ~NamedTerritory();
    // XP2 declaration 0x2df3210
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    NamedTerritory(GameCore::Map::Terrain::NamedTerritory &&);
    GameCore::Map::Terrain::NamedTerritory & operator=(GameCore::Map::Terrain::NamedTerritory &&);
    GameCore::Map::Terrain::NamedTerritory & operator=(const GameCore::Map::Terrain::NamedTerritory &);
    NamedTerritory(const GameCore::Map::Terrain::NamedTerritory &);
    int m_eNamedTerritory;  // 0x0
    int m_iTerritory;  // 0x4
    unsigned int m_uiDiscoveringCivHash;  // 0x8
    String::Basic m_szCustomName;  // 0x10
};

} // namespace GameCore::Map::Terrain
