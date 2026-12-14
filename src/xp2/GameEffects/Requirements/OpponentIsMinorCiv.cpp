#include "xp2/GameEffects/Requirements/OpponentIsMinorCiv.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b6bb0
void OpponentIsMinorCiv::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b6bb0: ret
    */
    xp2::unimplemented(0x23b6bb0);
}

// XP2 pending 0x2437110
OpponentIsMinorCiv::~OpponentIsMinorCiv() {
    /* XP2 assembly
    0x2437110: push   rbx
    0x2437111: mov    rbx,rdi
    0x2437114: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437119: mov    rdi,rbx
    0x243711c: pop    rbx
    0x243711d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437110);
}

// XP2 pending 0x25b76e0
OpponentIsMinorCiv::OpponentIsMinorCiv() {
    /* XP2 assembly
    0x25b76e0: push   rbx
    0x25b76e1: mov    rbx,rdi
    0x25b76e4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b76e9: mov    rax,QWORD PTR [rip+0x1553a70]        # 3b0b160 <vtable for GameEffects::Requirements::OpponentIsMinorCiv+0xb48e8>
    0x25b76f0: add    rax,0x10
    0x25b76f4: mov    QWORD PTR [rbx],rax
    0x25b76f7: pop    rbx
    0x25b76f8: ret
    */
    xp2::unimplemented(0x25b76e0);
}

} // namespace xp2::GameEffects::Requirements
