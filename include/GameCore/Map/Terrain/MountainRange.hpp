#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Map::Terrain {

class MountainRange {
public:
    MountainRange();
    ~MountainRange();
    // XP2 declaration 0x2df3190
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    MountainRange(GameCore::Map::Terrain::MountainRange &&);
    GameCore::Map::Terrain::MountainRange & operator=(GameCore::Map::Terrain::MountainRange &&);
    GameCore::Map::Terrain::MountainRange & operator=(const GameCore::Map::Terrain::MountainRange &);
    MountainRange(const GameCore::Map::Terrain::MountainRange &);
    GameCore::NamedMountainTypes m_eMountainRange;  // 0x0
    int m_iTerritory;  // 0x4
    unsigned int m_uiDiscoveringCivHash;  // 0x8
    String::Basic m_szCustomName;  // 0x10
};

} // namespace GameCore::Map::Terrain
