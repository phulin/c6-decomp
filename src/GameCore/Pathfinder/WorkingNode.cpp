#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Pathfinder {

// XP2 pending 0x2a545d0
void WorkingNode::Destruct() {
    /* XP2 assembly
    0x2a545d0: add    rdi,0x38
    0x2a545d4: jmp    1e24e40 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::~NodeVector()@plt>
    */
    ::xp2::unimplemented(0x2a545d0);
}

} // namespace GameCore::Pathfinder
