#include "xp2/GameCore/Unit/MovementNode.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x26b1700
MovementNode::MovementNode(GameCore::Unit::MovementNode &&) {
    /* XP2 assembly
    0x26b1700: push   r14
    0x26b1702: push   rbx
    0x26b1703: push   rax
    0x26b1704: mov    rbx,rsi
    0x26b1707: mov    r14,rdi
    0x26b170a: call   1f4ccf0 <GameCore::Pathfinder::ResultNode::ResultNode(GameCore::Pathfinder::ResultNode&&)@plt>
    0x26b170f: mov    eax,DWORD PTR [rbx+0x10]
    0x26b1712: mov    DWORD PTR [r14+0x10],eax
    0x26b1716: add    rsp,0x8
    0x26b171a: pop    rbx
    0x26b171b: pop    r14
    0x26b171d: ret
    */
    xp2::unimplemented(0x26b1700);
}

} // namespace xp2::GameCore::Unit
