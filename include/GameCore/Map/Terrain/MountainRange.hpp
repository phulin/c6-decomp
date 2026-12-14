#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Map::Terrain {

class MountainRange {
public:
    // XP2 declaration 0x2df2790
    MountainRange();
    // XP2 declaration 0x2df27d0
    ~MountainRange();
    // XP2 declaration 0x2df3190
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2df5e60
    MountainRange(GameCore::Map::Terrain::MountainRange &&);
    // XP2 declaration 0x2df5fc0
    GameCore::Map::Terrain::MountainRange & operator=(GameCore::Map::Terrain::MountainRange &&);
    // XP2 declaration 0x2df8090
    GameCore::Map::Terrain::MountainRange & operator=(const GameCore::Map::Terrain::MountainRange &);
    // XP2 declaration 0x2df8150
    MountainRange(const GameCore::Map::Terrain::MountainRange &);
private:
    GameCore::NamedMountainTypes m_eMountainRange;  // 0x0
    int m_iTerritory;  // 0x4
    unsigned int m_uiDiscoveringCivHash;  // 0x8
    String::Basic m_szCustomName;  // 0x10
};

} // namespace GameCore::Map::Terrain
