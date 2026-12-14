#include "xp2/GameCore/Cache/Unit/MovementNode.hpp"

namespace xp2::GameCore::Cache::Unit {

// XP2 pending 0x2805f10
void MovementNode::Copy(const GameCore::Pathfinder::ResultNode & kSrc) {
    /* XP2 assembly
    0x2805f10: jmp    1e81410 <GameCore::Pathfinder::ResultNode::operator=(GameCore::Pathfinder::ResultNode const&)@plt>
    */
    xp2::unimplemented(0x2805f10);
}

// XP2 pending 0x2807cc0
MovementNode::MovementNode() {
    /* XP2 assembly
    0x2807cc0: push   rbx
    0x2807cc1: mov    rbx,rdi
    0x2807cc4: call   1f12770 <GameCore::Pathfinder::ResultNode::ResultNode()@plt>
    0x2807cc9: mov    DWORD PTR [rbx+0x10],0xffffffff
    0x2807cd0: pop    rbx
    0x2807cd1: ret
    */
    xp2::unimplemented(0x2807cc0);
}

// XP2 pending 0x2807d60
MovementNode::MovementNode(GameCore::Cache::Unit::MovementNode &&) {
    /* XP2 assembly
    0x2807d60: push   r14
    0x2807d62: push   rbx
    0x2807d63: push   rax
    0x2807d64: mov    rbx,rsi
    0x2807d67: mov    r14,rdi
    0x2807d6a: call   1f4ccf0 <GameCore::Pathfinder::ResultNode::ResultNode(GameCore::Pathfinder::ResultNode&&)@plt>
    0x2807d6f: mov    eax,DWORD PTR [rbx+0x10]
    0x2807d72: mov    DWORD PTR [r14+0x10],eax
    0x2807d76: add    rsp,0x8
    0x2807d7a: pop    rbx
    0x2807d7b: pop    r14
    0x2807d7d: ret
    */
    xp2::unimplemented(0x2807d60);
}

} // namespace xp2::GameCore::Cache::Unit
