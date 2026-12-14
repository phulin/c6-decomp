#include "xp2/GameEffects/Requirements/OpponentIsFreeCity.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b6a20
void OpponentIsFreeCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b6a20: ret
    */
    xp2::unimplemented(0x23b6a20);
}

// XP2 pending 0x24370f0
OpponentIsFreeCity::~OpponentIsFreeCity() {
    /* XP2 assembly
    0x24370f0: push   rbx
    0x24370f1: mov    rbx,rdi
    0x24370f4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24370f9: mov    rdi,rbx
    0x24370fc: pop    rbx
    0x24370fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24370f0);
}

// XP2 pending 0x25b6f00
OpponentIsFreeCity::OpponentIsFreeCity() {
    /* XP2 assembly
    0x25b6f00: push   rbx
    0x25b6f01: mov    rbx,rdi
    0x25b6f04: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b6f09: mov    rax,QWORD PTR [rip+0x155adb8]        # 3b11cc8 <vtable for GameEffects::Requirements::OpponentIsFreeCity+0xbb530>
    0x25b6f10: add    rax,0x10
    0x25b6f14: mov    QWORD PTR [rbx],rax
    0x25b6f17: pop    rbx
    0x25b6f18: ret
    */
    xp2::unimplemented(0x25b6f00);
}

} // namespace xp2::GameEffects::Requirements
