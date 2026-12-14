#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::StartRegion {

class Instance {
public:
    // XP2 declaration 0x2d03de0
    ~Instance();
private:
    int m_iID;  // 0x0
    int m_iLandmassID;  // 0x4
    int m_iNumPlots;  // 0x8
    GameCore::ContinentTypes m_eContinentType;  // 0xc
    unsigned int m_uiFertility;  // 0x10
    int m_iNumDivisions;  // 0x14
    GameCore::Map::Area::Boundaries m_Boundaries;  // 0x18
    bool m_bUsed;  // 0x28
    bool m_bChoppedNorth;  // 0x29
    bool m_bChoppedSouth;  // 0x2a
    bool m_bChoppedEast;  // 0x2b
    bool m_bChoppedWest;  // 0x2c
};

} // namespace xp2::GameCore::Map::StartRegion
