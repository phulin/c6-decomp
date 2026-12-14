#include "xp2/GameEffects/Requirements/OpponentIsFortified.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237b430
void OpponentIsFortified::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237b430: ret
    */
    xp2::unimplemented(0x237b430);
}

// XP2 pending 0x2435120
OpponentIsFortified::~OpponentIsFortified() {
    /* XP2 assembly
    0x2435120: push   rbx
    0x2435121: mov    rbx,rdi
    0x2435124: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435129: mov    rdi,rbx
    0x243512c: pop    rbx
    0x243512d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435120);
}

// XP2 pending 0x2513600
OpponentIsFortified::OpponentIsFortified() {
    /* XP2 assembly
    0x2513600: push   rbx
    0x2513601: mov    rbx,rdi
    0x2513604: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2513609: mov    rax,QWORD PTR [rip+0x16057a0]        # 3b18db0 <vtable for GameEffects::Requirements::OpponentIsFortified+0xccf68>
    0x2513610: add    rax,0x10
    0x2513614: mov    QWORD PTR [rbx],rax
    0x2513617: pop    rbx
    0x2513618: ret
    */
    xp2::unimplemented(0x2513600);
}

} // namespace xp2::GameEffects::Requirements
