#include "xp2/GameCore/Formation/MovementPathFinder.hpp"

namespace xp2::GameCore::Formation {

// XP2 pending 0x294b940
// XP2 pending 0x294b950
MovementPathFinder::~MovementPathFinder() {
    /* XP2 assembly
    0x294b940: jmp    1ead6e0 <GameCore::Pathfinder::TwoLayer::~TwoLayer()@plt>
    */
    /* XP2 assembly
    0x294b950: push   rbx
    0x294b951: mov    rbx,rdi
    0x294b954: call   1f7f0a0 <GameCore::Formation::MovementPathFinder::~MovementPathFinder()@plt>
    0x294b959: mov    rdi,rbx
    0x294b95c: pop    rbx
    0x294b95d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x294b940);
}

} // namespace xp2::GameCore::Formation
