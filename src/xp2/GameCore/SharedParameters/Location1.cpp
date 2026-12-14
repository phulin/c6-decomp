#include "xp2/GameCore/SharedParameters/Location1.hpp"

namespace xp2::GameCore::SharedParameters {

// XP2 pending 0x281fe00
Location1::Location1() {
    /* XP2 assembly
    0x281fe00: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    xp2::unimplemented(0x281fe00);
}

} // namespace xp2::GameCore::SharedParameters
