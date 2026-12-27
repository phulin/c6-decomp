#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "FixedPointT.hpp"
#include "GameCore/TPlotCoord2.hpp"

namespace GameCore::Map {

using CircumCircleFuncPtr = std::function<bool (const GameCore::PlotCoord &, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::TPlotCoord2<FixedPointT<8> > &, FixedPointT<8> &)>;

} // namespace GameCore::Map
