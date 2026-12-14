#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Region {

class Instance {
public:
    // XP2 declaration 0x2127e90
    // DWARF: GameCore::Map::Region::Instance::const_iterator begin() const;
    xp2::Type<"GameCore::Map::Region::Instance::const_iterator"> begin() const;
    // XP2 declaration 0x2127ea0
    // DWARF: GameCore::Map::Region::Instance::const_iterator end() const;
    xp2::Type<"GameCore::Map::Region::Instance::const_iterator"> end() const;
    // XP2 declaration 0x2d02890
    void Reset();
    // XP2 declaration 0x2d029e0
    ~Instance();
    // XP2 declaration 0x2d0a2f0
    Instance(const GameCore::Map::Region::Instance &);
private:
    GameCore::IDType m_id;  // 0x0
    int m_plotCount;  // 0x4
    bool m_chokepoint;  // 0x8
    GameCore::IDType m_area;  // 0xc
    GameCore::IdList m_joinedRegions;  // 0x10
    GameCore::ContinentTypes m_eContinentType;  // 0x28
};

} // namespace xp2::GameCore::Map::Region
