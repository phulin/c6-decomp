#include "xp2/GameCore/City/Placement.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x263d9b0
Placement::Parameters::Parameters() {
    /* XP2 assembly
    0x263d9b0: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    xp2::unimplemented(0x263d9b0);
}

// XP2 pending 0x28bcf00
Placement::Parameters::Parameters(const GameCore::PlotCoord & kWhere) {
    /* XP2 assembly
    0x28bcf00: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x28bcf00);
}

} // namespace xp2::GameCore::City
