#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Map::Terrain {

class NamedTerritory {
public:
    // XP2 declaration 0x2df2850
    NamedTerritory();
    // XP2 declaration 0x2df2910
    ~NamedTerritory();
    // XP2 declaration 0x2df3210
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2df73b0
    NamedTerritory(GameCore::Map::Terrain::NamedTerritory &&);
    // XP2 declaration 0x2df7510
    GameCore::Map::Terrain::NamedTerritory & operator=(GameCore::Map::Terrain::NamedTerritory &&);
    // XP2 declaration 0x2df8420
    GameCore::Map::Terrain::NamedTerritory & operator=(const GameCore::Map::Terrain::NamedTerritory &);
    // XP2 declaration 0x2df84e0
    NamedTerritory(const GameCore::Map::Terrain::NamedTerritory &);
private:
    int m_eNamedTerritory;  // 0x0
    int m_iTerritory;  // 0x4
    unsigned int m_uiDiscoveringCivHash;  // 0x8
    String::Basic m_szCustomName;  // 0x10
};

} // namespace GameCore::Map::Terrain
