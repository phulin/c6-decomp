#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Landmass {

class Instance {
public:
    // XP2 declaration 0x2cefaa0
    Instance(const GameCore::Map::Landmass::Instance &);
    // XP2 declaration 0x2d026c0
    ~Instance();
private:
    int m_iID;  // 0x0
    int m_iNumPlots;  // 0x4
    bool m_bWater;  // 0x8
    GameCore::PlotCoord m_kCentroidDelta;  // 0xc
    GameCore::PlotCoord m_kCentroid;  // 0x14
};

} // namespace xp2::GameCore::Map::Landmass
