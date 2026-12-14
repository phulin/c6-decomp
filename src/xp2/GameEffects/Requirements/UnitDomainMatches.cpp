#include "xp2/GameEffects/Requirements/UnitDomainMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23968d0
void UnitDomainMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23968d0: ret
    */
    xp2::unimplemented(0x23968d0);
}

// XP2 pending 0x2435630
UnitDomainMatches::~UnitDomainMatches() {
    /* XP2 assembly
    0x2435630: push   rbx
    0x2435631: mov    rbx,rdi
    0x2435634: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435639: mov    rdi,rbx
    0x243563c: pop    rbx
    0x243563d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435630);
}

// XP2 pending 0x2558460
UnitDomainMatches::UnitDomainMatches() {
    /* XP2 assembly
    0x2558460: push   rbx
    0x2558461: mov    rbx,rdi
    0x2558464: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2558469: mov    rax,QWORD PTR [rip+0x15b01a8]        # 3b08618 <vtable for GameEffects::Requirements::UnitDomainMatches+0xb97e0>
    0x2558470: add    rax,0x10
    0x2558474: mov    QWORD PTR [rbx],rax
    0x2558477: pop    rbx
    0x2558478: ret
    */
    xp2::unimplemented(0x2558460);
}

} // namespace xp2::GameEffects::Requirements
