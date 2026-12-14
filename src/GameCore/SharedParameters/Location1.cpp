#include "GameCore/SharedParameters/Location1.hpp"

namespace GameCore::SharedParameters {

// XP2 pending 0x281fe00
Location1::Location1() {
    /* XP2 assembly
    0x281fe00: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    xp2::unimplemented(0x281fe00);
}

} // namespace GameCore::SharedParameters
