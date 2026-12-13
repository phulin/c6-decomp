#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Movement::PlotEntryWithTurns
namespace GameCore::Unit::Movement {
struct PlotEntryWithTurns {
public:
    int plotIndex;  // offset 0x0
    int turns;  // offset 0x4
    // No separate body
    PlotEntryWithTurns();
    // XP2 declaration 0x2807bb0
    PlotEntryWithTurns(int iPlot, int iTurns);
};
}
#endif // XP2 scaffold
