#include "xp2/GameEffects/Requirements/OpponentIsDistrict.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237b380
void OpponentIsDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237b380: ret
    */
    xp2::unimplemented(0x237b380);
}

// XP2 pending 0x2435100
OpponentIsDistrict::~OpponentIsDistrict() {
    /* XP2 assembly
    0x2435100: push   rbx
    0x2435101: mov    rbx,rdi
    0x2435104: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435109: mov    rdi,rbx
    0x243510c: pop    rbx
    0x243510d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435100);
}

// XP2 pending 0x2512e20
OpponentIsDistrict::OpponentIsDistrict() {
    /* XP2 assembly
    0x2512e20: push   rbx
    0x2512e21: mov    rbx,rdi
    0x2512e24: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2512e29: mov    rax,QWORD PTR [rip+0x15f9d10]        # 3b0cb40 <vtable for GameEffects::Requirements::OpponentIsDistrict+0xc0dd8>
    0x2512e30: add    rax,0x10
    0x2512e34: mov    QWORD PTR [rbx],rax
    0x2512e37: pop    rbx
    0x2512e38: ret
    */
    xp2::unimplemented(0x2512e20);
}

} // namespace xp2::GameEffects::Requirements
