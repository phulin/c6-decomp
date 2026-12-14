#include "xp2/GameEffects/Requirements/OpponentUnitDomainMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237b9c0
void OpponentUnitDomainMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237b9c0: ret
    */
    xp2::unimplemented(0x237b9c0);
}

// XP2 pending 0x24351a0
OpponentUnitDomainMatches::~OpponentUnitDomainMatches() {
    /* XP2 assembly
    0x24351a0: push   rbx
    0x24351a1: mov    rbx,rdi
    0x24351a4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24351a9: mov    rdi,rbx
    0x24351ac: pop    rbx
    0x24351ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24351a0);
}

// XP2 pending 0x2515580
OpponentUnitDomainMatches::OpponentUnitDomainMatches() {
    /* XP2 assembly
    0x2515580: push   rbx
    0x2515581: mov    rbx,rdi
    0x2515584: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2515589: mov    rax,QWORD PTR [rip+0x15fac90]        # 3b10220 <vtable for GameEffects::Requirements::OpponentUnitDomainMatches+0xc4058>
    0x2515590: add    rax,0x10
    0x2515594: mov    QWORD PTR [rbx],rax
    0x2515597: pop    rbx
    0x2515598: ret
    */
    xp2::unimplemented(0x2515580);
}

} // namespace xp2::GameEffects::Requirements
