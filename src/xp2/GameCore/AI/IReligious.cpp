#include "xp2/GameCore/AI/IReligious.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x21796f0
IReligious::IReligious() {
    /* XP2 assembly
    0x21796f0: mov    rax,QWORD PTR [rip+0x19a5fb1]        # 3b1f6a8 <vtable for GameCore::AI::IReligious+0x1003a0>
    0x21796f7: add    rax,0x10
    0x21796fb: mov    QWORD PTR [rdi],rax
    0x21796fe: ret
    */
    xp2::unimplemented(0x21796f0);
}

// XP2 pending 0x217a5f0
// XP2 pending 0x217a600
IReligious::~IReligious() {
    /* XP2 assembly
    0x217a5f0: ret
    */
    /* XP2 assembly
    0x217a600: push   rbx
    0x217a601: mov    rbx,rdi
    0x217a604: call   1e50f50 <GameCore::AI::IReligious::~IReligious()@plt>
    0x217a609: mov    rdi,rbx
    0x217a60c: pop    rbx
    0x217a60d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x217a5f0);
}

} // namespace xp2::GameCore::AI
