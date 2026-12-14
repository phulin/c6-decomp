#include "xp2/GameCore/AI/HomelandAiControlCallbacks.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2134bd0
HomelandAiControlCallbacks::HomelandAiControlCallbacks(GameCore::AI::Homeland * ai) {
    /* XP2 assembly
    0x2134bd0: push   r14
    0x2134bd2: push   rbx
    0x2134bd3: push   rax
    0x2134bd4: mov    r14,rsi
    0x2134bd7: mov    rbx,rdi
    0x2134bda: call   1e42e50 <GameCore::AI::Control::Callbacks::Callbacks()@plt>
    0x2134bdf: mov    rax,QWORD PTR [rip+0x19db752]        # 3b10338 <vtable for GameCore::AI::HomelandAiControlCallbacks+0xf3200>
    0x2134be6: add    rax,0x10
    0x2134bea: mov    QWORD PTR [rbx],rax
    0x2134bed: mov    QWORD PTR [rbx+0x8],r14
    0x2134bf1: add    rsp,0x8
    0x2134bf5: pop    rbx
    0x2134bf6: pop    r14
    0x2134bf8: ret
    */
    xp2::unimplemented(0x2134bd0);
}

} // namespace xp2::GameCore::AI
