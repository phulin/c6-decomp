#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Map::Terrain {

class Desert {
public:
    Desert();
    ~Desert();
    // XP2 declaration 0x2df3110
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    Desert(GameCore::Map::Terrain::Desert &&);
    GameCore::Map::Terrain::Desert & operator=(GameCore::Map::Terrain::Desert &&);
    GameCore::Map::Terrain::Desert & operator=(const GameCore::Map::Terrain::Desert &);
    Desert(const GameCore::Map::Terrain::Desert &);
    GameCore::NamedDesertTypes m_eDesert;  // 0x0
    int m_iTerritory;  // 0x4
    unsigned int m_uiDiscoveringCivHash;  // 0x8
    String::Basic m_szCustomName;  // 0x10
};

} // namespace GameCore::Map::Terrain
