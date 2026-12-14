#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Region {

class Container {
public:
    // XP2 declaration 0x2127a30
    // DWARF: GameCore::Map::Region::Container::const_iterator begin() const;
    xp2::Type<"GameCore::Map::Region::Container::const_iterator"> begin() const;
    // XP2 declaration 0x2127a40
    // DWARF: GameCore::Map::Region::Container::const_iterator end() const;
    xp2::Type<"GameCore::Map::Region::Container::const_iterator"> end() const;
    // XP2 declaration 0x2d06470
    // DWARF: GameCore::Map::Region::Container::iterator begin();
    xp2::Type<"GameCore::Map::Region::Container::iterator"> begin();
    // XP2 declaration 0x2d06480
    // DWARF: GameCore::Map::Region::Container::iterator end();
    xp2::Type<"GameCore::Map::Region::Container::iterator"> end();
    // XP2 declaration 0x2d09920
    ~Container();
private:
    GameCore::Map::Instance * m_map;  // 0x0
    GameCore::Map::Region::RegionArray m_regions;  // 0x8
    GameCore::Map::Region::ChokepointArray m_chokepoints;  // 0x50
};

} // namespace xp2::GameCore::Map::Region
