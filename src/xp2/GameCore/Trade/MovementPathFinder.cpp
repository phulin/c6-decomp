#include "xp2/GameCore/Trade/MovementPathFinder.hpp"

namespace xp2::GameCore::Trade {

// XP2 pending 0x26aebd0
// XP2 pending 0x26aebe0
MovementPathFinder::~MovementPathFinder() {
    /* XP2 assembly
    0x26aebd0: jmp    1f1f200 <GameCore::Pathfinder::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x26aebe0: push   rbx
    0x26aebe1: mov    rbx,rdi
    0x26aebe4: call   1eb4c20 <GameCore::Trade::MovementPathFinder::~MovementPathFinder()@plt>
    0x26aebe9: mov    rdi,rbx
    0x26aebec: pop    rbx
    0x26aebed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x26aebd0);
}

} // namespace xp2::GameCore::Trade
