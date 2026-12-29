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

struct PlotEntryWithTurns {
    int plotIndex;
    int turns;
    PlotEntryWithTurns();
    // XP2 declaration 0x2807bb0
    PlotEntryWithTurns(int iPlot, int iTurns);
};

using PlotListWithTurns = ::Types::Vector<GameCore::Unit::Movement::PlotEntryWithTurns, ::Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntryWithTurns, 256, 51, 0> >;

// Linux XP2 RVA 0x26b1000
inline PlotEntry::PlotEntry(int iPlot) : plotIndex(iPlot) {}

} // namespace GameCore::Unit::Movement

#ifdef _MSC_VER
namespace GameCore::Unit::Movement {

inline PlotEntryWithTurns::PlotEntryWithTurns(int plot, int count) : plotIndex(plot), turns(count) {}

} // namespace GameCore::Unit::Movement
#endif
