#include "xp2/GameEffects/Requirements/CombatDefenderIsPlayer.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b4830
void CombatDefenderIsPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4830: ret
    */
    xp2::unimplemented(0x23b4830);
}

// XP2 pending 0x2437010
CombatDefenderIsPlayer::~CombatDefenderIsPlayer() {
    /* XP2 assembly
    0x2437010: push   rbx
    0x2437011: mov    rbx,rdi
    0x2437014: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437019: mov    rdi,rbx
    0x243701c: pop    rbx
    0x243701d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437010);
}

// XP2 pending 0x25b05b0
CombatDefenderIsPlayer::CombatDefenderIsPlayer() {
    /* XP2 assembly
    0x25b05b0: push   rbx
    0x25b05b1: mov    rbx,rdi
    0x25b05b4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b05b9: mov    rax,QWORD PTR [rip+0x1559710]        # 3b09cd0 <vtable for GameEffects::Requirements::CombatDefenderIsPlayer+0xb3ce8>
    0x25b05c0: add    rax,0x10
    0x25b05c4: mov    QWORD PTR [rbx],rax
    0x25b05c7: pop    rbx
    0x25b05c8: ret
    */
    xp2::unimplemented(0x25b05b0);
}

} // namespace xp2::GameEffects::Requirements
