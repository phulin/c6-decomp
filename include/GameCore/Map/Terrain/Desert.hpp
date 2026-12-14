#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Map::Terrain {

class Desert {
public:
    // XP2 declaration 0x2df27f0
    Desert();
    // XP2 declaration 0x2df2830
    ~Desert();
    // XP2 declaration 0x2df3110
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2df4910
    Desert(GameCore::Map::Terrain::Desert &&);
    // XP2 declaration 0x2df4a70
    GameCore::Map::Terrain::Desert & operator=(GameCore::Map::Terrain::Desert &&);
    // XP2 declaration 0x2df7d00
    GameCore::Map::Terrain::Desert & operator=(const GameCore::Map::Terrain::Desert &);
    // XP2 declaration 0x2df7dc0
    Desert(const GameCore::Map::Terrain::Desert &);
private:
    GameCore::NamedDesertTypes m_eDesert;  // 0x0
    int m_iTerritory;  // 0x4
    unsigned int m_uiDiscoveringCivHash;  // 0x8
    String::Basic m_szCustomName;  // 0x10
};

} // namespace GameCore::Map::Terrain
