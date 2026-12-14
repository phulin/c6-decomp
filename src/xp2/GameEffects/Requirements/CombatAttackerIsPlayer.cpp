#include "xp2/GameEffects/Requirements/CombatAttackerIsPlayer.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b4670
void CombatAttackerIsPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4670: ret
    */
    xp2::unimplemented(0x23b4670);
}

// XP2 pending 0x2436fd0
CombatAttackerIsPlayer::~CombatAttackerIsPlayer() {
    /* XP2 assembly
    0x2436fd0: push   rbx
    0x2436fd1: mov    rbx,rdi
    0x2436fd4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2436fd9: mov    rdi,rbx
    0x2436fdc: pop    rbx
    0x2436fdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436fd0);
}

// XP2 pending 0x25af5f0
CombatAttackerIsPlayer::CombatAttackerIsPlayer() {
    /* XP2 assembly
    0x25af5f0: push   rbx
    0x25af5f1: mov    rbx,rdi
    0x25af5f4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25af5f9: mov    rax,QWORD PTR [rip+0x1564978]        # 3b13f78 <vtable for GameEffects::Requirements::CombatAttackerIsPlayer+0xbe150>
    0x25af600: add    rax,0x10
    0x25af604: mov    QWORD PTR [rbx],rax
    0x25af607: pop    rbx
    0x25af608: ret
    */
    xp2::unimplemented(0x25af5f0);
}

} // namespace xp2::GameEffects::Requirements
