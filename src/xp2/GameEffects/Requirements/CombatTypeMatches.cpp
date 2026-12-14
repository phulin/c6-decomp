#include "xp2/GameEffects/Requirements/CombatTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2378080
void CombatTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2378080: ret
    */
    xp2::unimplemented(0x2378080);
}

// XP2 pending 0x2435080
CombatTypeMatches::~CombatTypeMatches() {
    /* XP2 assembly
    0x2435080: push   rbx
    0x2435081: mov    rbx,rdi
    0x2435084: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435089: mov    rdi,rbx
    0x243508c: pop    rbx
    0x243508d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435080);
}

// XP2 pending 0x25080c0
CombatTypeMatches::CombatTypeMatches() {
    /* XP2 assembly
    0x25080c0: push   rbx
    0x25080c1: mov    rbx,rdi
    0x25080c4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25080c9: mov    rax,QWORD PTR [rip+0x16068e0]        # 3b0e9b0 <vtable for GameEffects::Requirements::CombatTypeMatches+0xc32b8>
    0x25080d0: add    rax,0x10
    0x25080d4: mov    QWORD PTR [rbx],rax
    0x25080d7: pop    rbx
    0x25080d8: ret
    */
    xp2::unimplemented(0x25080c0);
}

} // namespace xp2::GameEffects::Requirements
