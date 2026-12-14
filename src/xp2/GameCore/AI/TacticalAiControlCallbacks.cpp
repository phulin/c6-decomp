#include "xp2/GameCore/AI/TacticalAiControlCallbacks.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2195b40
TacticalAiControlCallbacks::TacticalAiControlCallbacks(GameCore::AI::Tactical * ai) {
    /* XP2 assembly
    0x2195b40: push   r14
    0x2195b42: push   rbx
    0x2195b43: push   rax
    0x2195b44: mov    r14,rsi
    0x2195b47: mov    rbx,rdi
    0x2195b4a: call   1e42e50 <GameCore::AI::Control::Callbacks::Callbacks()@plt>
    0x2195b4f: mov    rax,QWORD PTR [rip+0x1989602]        # 3b1f158 <vtable for GameCore::AI::TacticalAiControlCallbacks+0xfe850>
    0x2195b56: add    rax,0x10
    0x2195b5a: mov    QWORD PTR [rbx],rax
    0x2195b5d: mov    QWORD PTR [rbx+0x8],r14
    0x2195b61: add    rsp,0x8
    0x2195b65: pop    rbx
    0x2195b66: pop    r14
    0x2195b68: ret
    */
    xp2::unimplemented(0x2195b40);
}

} // namespace xp2::GameCore::AI
