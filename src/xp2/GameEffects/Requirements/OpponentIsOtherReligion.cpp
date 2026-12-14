#include "xp2/GameEffects/Requirements/OpponentIsOtherReligion.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237b530
void OpponentIsOtherReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237b530: ret
    */
    xp2::unimplemented(0x237b530);
}

// XP2 pending 0x2435140
OpponentIsOtherReligion::~OpponentIsOtherReligion() {
    /* XP2 assembly
    0x2435140: push   rbx
    0x2435141: mov    rbx,rdi
    0x2435144: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435149: mov    rdi,rbx
    0x243514c: pop    rbx
    0x243514d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435140);
}

// XP2 pending 0x2513de0
OpponentIsOtherReligion::OpponentIsOtherReligion() {
    /* XP2 assembly
    0x2513de0: push   rbx
    0x2513de1: mov    rbx,rdi
    0x2513de4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2513de9: mov    rax,QWORD PTR [rip+0x15fa748]        # 3b0e538 <vtable for GameEffects::Requirements::OpponentIsOtherReligion+0xc2610>
    0x2513df0: add    rax,0x10
    0x2513df4: mov    QWORD PTR [rbx],rax
    0x2513df7: pop    rbx
    0x2513df8: ret
    */
    xp2::unimplemented(0x2513de0);
}

} // namespace xp2::GameEffects::Requirements
