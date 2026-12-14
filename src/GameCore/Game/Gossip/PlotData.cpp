#include "GameCore/Game/Gossip/PlotData.hpp"

namespace GameCore::Game::Gossip {

// XP2 pending 0x29c8980
PlotData::PlotData() {
    /* XP2 assembly
    0x29c8980: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    xp2::unimplemented(0x29c8980);
}

} // namespace GameCore::Game::Gossip
