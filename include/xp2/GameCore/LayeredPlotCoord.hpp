#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore {

// Native base: public GameCore::PlotCoord
class LayeredPlotCoord {
public:
    // XP2 declaration 0x2807b20
    LayeredPlotCoord(const GameCore::LayeredPlotCoord & rhs);
private:
    unsigned int hLayerID;  // 0x8
};

} // namespace xp2::GameCore
