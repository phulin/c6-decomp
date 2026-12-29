#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map {

using CircumCircleFuncPtr = std::function<bool (const GameCore::PlotCoord &, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::TPlotCoord2<FixedPointT<8> > &, FixedPointT<8> &)>;

} // namespace GameCore::Map
