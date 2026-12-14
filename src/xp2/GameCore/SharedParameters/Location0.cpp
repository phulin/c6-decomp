#include "xp2/GameCore/SharedParameters/Location0.hpp"

namespace xp2::GameCore::SharedParameters {

// XP2 pending 0x281ad30
Location0::Location0() {
    /* XP2 assembly
    0x281ad30: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    xp2::unimplemented(0x281ad30);
}

} // namespace xp2::GameCore::SharedParameters
