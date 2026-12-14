#include "xp2/GameCore/Unit/Movement/PlotEntryWithTurns.hpp"

namespace xp2::GameCore::Unit::Movement {

// XP2 pending 0x2807bb0
PlotEntryWithTurns::PlotEntryWithTurns(int iPlot, int iTurns) {
    /* XP2 assembly
    0x2807bb0: mov    DWORD PTR [rdi],esi
    0x2807bb2: mov    DWORD PTR [rdi+0x4],edx
    0x2807bb5: ret
    */
    xp2::unimplemented(0x2807bb0);
}

} // namespace xp2::GameCore::Unit::Movement
