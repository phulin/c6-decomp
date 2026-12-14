#include "xp2/GameEffects/Requirements/OpponentIsStronger.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237b740
void OpponentIsStronger::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237b740: ret
    */
    xp2::unimplemented(0x237b740);
}

// XP2 pending 0x2435160
OpponentIsStronger::~OpponentIsStronger() {
    /* XP2 assembly
    0x2435160: push   rbx
    0x2435161: mov    rbx,rdi
    0x2435164: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435169: mov    rdi,rbx
    0x243516c: pop    rbx
    0x243516d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435160);
}

// XP2 pending 0x25145c0
OpponentIsStronger::OpponentIsStronger() {
    /* XP2 assembly
    0x25145c0: push   rbx
    0x25145c1: mov    rbx,rdi
    0x25145c4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25145c9: mov    rax,QWORD PTR [rip+0x1609c40]        # 3b1e210 <vtable for GameEffects::Requirements::OpponentIsStronger+0xd2208>
    0x25145d0: add    rax,0x10
    0x25145d4: mov    QWORD PTR [rbx],rax
    0x25145d7: pop    rbx
    0x25145d8: ret
    */
    xp2::unimplemented(0x25145c0);
}

} // namespace xp2::GameEffects::Requirements
