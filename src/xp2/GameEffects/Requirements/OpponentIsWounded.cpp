#include "xp2/GameEffects/Requirements/OpponentIsWounded.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237b8c0
void OpponentIsWounded::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237b8c0: ret
    */
    xp2::unimplemented(0x237b8c0);
}

// XP2 pending 0x2435180
OpponentIsWounded::~OpponentIsWounded() {
    /* XP2 assembly
    0x2435180: push   rbx
    0x2435181: mov    rbx,rdi
    0x2435184: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435189: mov    rdi,rbx
    0x243518c: pop    rbx
    0x243518d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435180);
}

// XP2 pending 0x2514da0
OpponentIsWounded::OpponentIsWounded() {
    /* XP2 assembly
    0x2514da0: push   rbx
    0x2514da1: mov    rbx,rdi
    0x2514da4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2514da9: mov    rax,QWORD PTR [rip+0x15f2ce0]        # 3b07a90 <vtable for GameEffects::Requirements::OpponentIsWounded+0xbb9a8>
    0x2514db0: add    rax,0x10
    0x2514db4: mov    QWORD PTR [rbx],rax
    0x2514db7: pop    rbx
    0x2514db8: ret
    */
    xp2::unimplemented(0x2514da0);
}

} // namespace xp2::GameEffects::Requirements
