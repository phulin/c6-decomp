#include "xp2/GameEffects/Requirements/OpponentUnitTagMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237bd60
void OpponentUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237bd60: ret
    */
    xp2::unimplemented(0x237bd60);
}

// XP2 pending 0x24351e0
OpponentUnitTagMatches::~OpponentUnitTagMatches() {
    /* XP2 assembly
    0x24351e0: push   rbx
    0x24351e1: mov    rbx,rdi
    0x24351e4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24351e9: mov    rdi,rbx
    0x24351ec: pop    rbx
    0x24351ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24351e0);
}

// XP2 pending 0x2516540
OpponentUnitTagMatches::OpponentUnitTagMatches() {
    /* XP2 assembly
    0x2516540: push   rbx
    0x2516541: mov    rbx,rdi
    0x2516544: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2516549: mov    rax,QWORD PTR [rip+0x1606850]        # 3b1cda0 <vtable for GameEffects::Requirements::OpponentUnitTagMatches+0xd0a18>
    0x2516550: add    rax,0x10
    0x2516554: mov    QWORD PTR [rbx],rax
    0x2516557: pop    rbx
    0x2516558: ret
    */
    xp2::unimplemented(0x2516540);
}

} // namespace xp2::GameEffects::Requirements
