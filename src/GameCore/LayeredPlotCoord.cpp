#include "GameCore/LayeredPlotCoord.hpp"

namespace GameCore {

// Linux XP2 RVA 0x21a3f90
LayeredPlotCoord::LayeredPlotCoord(const PlotCoord& plotCoord, uint layerID)
    : PlotCoord(plotCoord), hLayerID(layerID) {}

// Linux XP2 RVA 0x2807b20
LayeredPlotCoord::LayeredPlotCoord(const LayeredPlotCoord& rhs)
    : PlotCoord(rhs.x, rhs.y), hLayerID(rhs.hLayerID) {}

// Linux XP2 RVA 0x2beef60
uint LayeredPlotCoord::GetLayerID() const {
    return hLayerID;
}

} // namespace GameCore
