#include "xp2/GameCore/Pathfinder/WorkingNode.hpp"

namespace xp2::GameCore::Pathfinder {

// XP2 pending 0x2a545d0
WorkingNode::~WorkingNode() {
    /* XP2 assembly
    0x2a545d0: add    rdi,0x38
    0x2a545d4: jmp    1e24e40 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::~NodeVector()@plt>
    */
    xp2::unimplemented(0x2a545d0);
}

} // namespace xp2::GameCore::Pathfinder
