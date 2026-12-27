#pragma once

#include "Libraries.hpp"

#include "FGXInt2.hpp"
#include "GameCore/PlotCoord.hpp"
#include "uint.hpp"

namespace GameCore {

struct LayeredPlotCoord : public GameCore::PlotCoord {
    uint hLayerID;
    LayeredPlotCoord();
    LayeredPlotCoord(int, int);
    LayeredPlotCoord(const FGXInt2 &);
    LayeredPlotCoord(const GameCore::PlotCoord &);
    LayeredPlotCoord(int, int, uint);
    LayeredPlotCoord(const FGXInt2 &, uint);
    // XP2 declaration 0x21a3f90
    LayeredPlotCoord(const GameCore::PlotCoord & plotCoord, uint layerID);
    // XP2 declaration 0x2807b20
    LayeredPlotCoord(const GameCore::LayeredPlotCoord & rhs);
    // XP2 declaration 0x2beef60
    uint GetLayerID() const;
    bool HasValidLayerID() const;
};

} // namespace GameCore
