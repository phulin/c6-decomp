#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit::Movement {

struct PlotEntry {
    int plotIndex;
    PlotEntry();
    // XP2 declaration 0x26b1000
    PlotEntry(int iPlot);
};

} // namespace GameCore::Unit::Movement

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Unit::Movement {

using PlotList = ::Types::Vector<GameCore::Unit::Movement::PlotEntry, ::Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256, 51, 0> >;

} // namespace GameCore::Unit::Movement

namespace GameCore::Unit::Movement {

struct PlotEntryWithTurns {
    int plotIndex;
    int turns;
    PlotEntryWithTurns();
    // XP2 declaration 0x2807bb0
    PlotEntryWithTurns(int iPlot, int iTurns);
};

} // namespace GameCore::Unit::Movement

namespace GameCore::Unit::Movement {

using PlotListWithTurns = ::Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, ::Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256, 51, 0> >;

} // namespace GameCore::Unit::Movement
