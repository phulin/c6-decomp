#include "xp2/GameEffects/Requirements/CombatDefenderIsEmergencyMemberWithScore.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f2430
void CombatDefenderIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2430: ret
    */
    xp2::unimplemented(0x23f2430);
}

// XP2 pending 0x2438d40
CombatDefenderIsEmergencyMemberWithScore::~CombatDefenderIsEmergencyMemberWithScore() {
    /* XP2 assembly
    0x2438d40: push   rbx
    0x2438d41: mov    rbx,rdi
    0x2438d44: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2438d49: mov    rdi,rbx
    0x2438d4c: pop    rbx
    0x2438d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438d40);
}

// XP2 pending 0x262dcb0
CombatDefenderIsEmergencyMemberWithScore::CombatDefenderIsEmergencyMemberWithScore() {
    /* XP2 assembly
    0x262dcb0: push   rbx
    0x262dcb1: mov    rbx,rdi
    0x262dcb4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x262dcb9: mov    rax,QWORD PTR [rip+0x14e66a8]        # 3b14368 <vtable for GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore+0xb49c0>
    0x262dcc0: add    rax,0x10
    0x262dcc4: mov    QWORD PTR [rbx],rax
    0x262dcc7: pop    rbx
    0x262dcc8: ret
    */
    xp2::unimplemented(0x262dcb0);
}

} // namespace xp2::GameEffects::Requirements
