#include "xp2/GameEffects/Requirements/UnitTagMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23986e0
void UnitTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23986e0: ret
    */
    xp2::unimplemented(0x23986e0);
}

// XP2 pending 0x2435710
UnitTagMatches::~UnitTagMatches() {
    /* XP2 assembly
    0x2435710: push   rbx
    0x2435711: mov    rbx,rdi
    0x2435714: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435719: mov    rdi,rbx
    0x243571c: pop    rbx
    0x243571d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435710);
}

// XP2 pending 0x255f690
UnitTagMatches::UnitTagMatches() {
    /* XP2 assembly
    0x255f690: push   rbx
    0x255f691: mov    rbx,rdi
    0x255f694: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x255f699: mov    rax,QWORD PTR [rip+0x15b21a0]        # 3b11840 <vtable for GameEffects::Requirements::UnitTagMatches+0xc2308>
    0x255f6a0: add    rax,0x10
    0x255f6a4: mov    QWORD PTR [rbx],rax
    0x255f6a7: pop    rbx
    0x255f6a8: ret
    */
    xp2::unimplemented(0x255f690);
}

} // namespace xp2::GameEffects::Requirements
