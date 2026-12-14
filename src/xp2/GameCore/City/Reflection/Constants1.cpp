#include "xp2/GameCore/City/Reflection/Constants1.hpp"

namespace xp2::GameCore::City::Reflection {

// XP2 pending 0x2718050
Constants1::Constants1() {
    /* XP2 assembly
    0x2718050: add    rdi,0x4
    0x2718054: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    xp2::unimplemented(0x2718050);
}

} // namespace xp2::GameCore::City::Reflection
