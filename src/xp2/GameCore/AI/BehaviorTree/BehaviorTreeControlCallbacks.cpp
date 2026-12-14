#include "xp2/GameCore/AI/BehaviorTree/BehaviorTreeControlCallbacks.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26b3d20
BehaviorTreeControlCallbacks::BehaviorTreeControlCallbacks(GameCore::AI::BehaviorTree::BehaviorTree * tree) {
    /* XP2 assembly
    0x26b3d20: push   r14
    0x26b3d22: push   rbx
    0x26b3d23: push   rax
    0x26b3d24: mov    r14,rsi
    0x26b3d27: mov    rbx,rdi
    0x26b3d2a: call   1e42e50 <GameCore::AI::Control::Callbacks::Callbacks()@plt>
    0x26b3d2f: mov    rax,QWORD PTR [rip+0x1455972]        # 3b096a8 <vtable for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x562f8>
    0x26b3d36: add    rax,0x10
    0x26b3d3a: mov    QWORD PTR [rbx],rax
    0x26b3d3d: mov    QWORD PTR [rbx+0x8],r14
    0x26b3d41: add    rsp,0x8
    0x26b3d45: pop    rbx
    0x26b3d46: pop    r14
    0x26b3d48: ret
    */
    xp2::unimplemented(0x26b3d20);
}

// XP2 pending 0x26b3d50
const String::Basic & BehaviorTreeControlCallbacks::GetName() const {
    /* XP2 assembly
    0x26b3d50: push   rax
    0x26b3d51: mov    rdi,QWORD PTR [rdi+0x8]
    0x26b3d55: call   1e57830 <GameCore::AI::BehaviorTree::BehaviorTree::GetTreeName() const@plt>
    0x26b3d5a: pop    rcx
    0x26b3d5b: ret
    */
    xp2::unimplemented(0x26b3d50);
}

} // namespace xp2::GameCore::AI::BehaviorTree
