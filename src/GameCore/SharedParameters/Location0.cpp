#include "GameCore/SharedParameters/Location0.hpp"

namespace GameCore::SharedParameters {

// XP2 pending 0x281ad30
Location0::Location0() {
    /* XP2 assembly
    0x281ad30: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    xp2::unimplemented(0x281ad30);
}

} // namespace GameCore::SharedParameters
