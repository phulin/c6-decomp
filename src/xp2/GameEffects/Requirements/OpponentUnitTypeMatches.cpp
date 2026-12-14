#include "xp2/GameEffects/Requirements/OpponentUnitTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237bef0
void OpponentUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237bef0: ret
    */
    xp2::unimplemented(0x237bef0);
}

// XP2 pending 0x2435200
OpponentUnitTypeMatches::~OpponentUnitTypeMatches() {
    /* XP2 assembly
    0x2435200: push   rbx
    0x2435201: mov    rbx,rdi
    0x2435204: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435209: mov    rdi,rbx
    0x243520c: pop    rbx
    0x243520d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435200);
}

// XP2 pending 0x2516d20
OpponentUnitTypeMatches::OpponentUnitTypeMatches() {
    /* XP2 assembly
    0x2516d20: push   rbx
    0x2516d21: mov    rbx,rdi
    0x2516d24: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2516d29: mov    rax,QWORD PTR [rip+0x1609600]        # 3b20330 <vtable for GameEffects::Requirements::OpponentUnitTypeMatches+0xd3ec8>
    0x2516d30: add    rax,0x10
    0x2516d34: mov    QWORD PTR [rbx],rax
    0x2516d37: pop    rbx
    0x2516d38: ret
    */
    xp2::unimplemented(0x2516d20);
}

} // namespace xp2::GameEffects::Requirements
