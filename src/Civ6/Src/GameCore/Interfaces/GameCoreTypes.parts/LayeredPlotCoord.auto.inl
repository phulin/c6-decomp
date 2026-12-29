#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
namespace GameCore {
inline LayeredPlotCoord::LayeredPlotCoord(const PlotCoord& plotCoord, uint layerID)
    : PlotCoord(plotCoord), hLayerID(layerID) {}
}
namespace GameCore {
inline LayeredPlotCoord::LayeredPlotCoord(const LayeredPlotCoord& rhs)
    : PlotCoord(rhs.x, rhs.y), hLayerID(rhs.hLayerID) {}
}
namespace GameCore {
inline uint LayeredPlotCoord::GetLayerID() const {
    return hLayerID;
}
}
