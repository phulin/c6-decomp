#include "xp2/GameEffects/Requirements/CombatAttackerIsEmergencyMemberWithScore.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23f2330
void CombatAttackerIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2330: ret
    */
    xp2::unimplemented(0x23f2330);
}

// XP2 pending 0x2438d20
CombatAttackerIsEmergencyMemberWithScore::~CombatAttackerIsEmergencyMemberWithScore() {
    /* XP2 assembly
    0x2438d20: push   rbx
    0x2438d21: mov    rbx,rdi
    0x2438d24: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2438d29: mov    rdi,rbx
    0x2438d2c: pop    rbx
    0x2438d2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438d20);
}

// XP2 pending 0x262d4d0
CombatAttackerIsEmergencyMemberWithScore::CombatAttackerIsEmergencyMemberWithScore() {
    /* XP2 assembly
    0x262d4d0: push   rbx
    0x262d4d1: mov    rbx,rdi
    0x262d4d4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x262d4d9: mov    rax,QWORD PTR [rip+0x14e32c0]        # 3b107a0 <vtable for GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore+0xb0ed8>
    0x262d4e0: add    rax,0x10
    0x262d4e4: mov    QWORD PTR [rbx],rax
    0x262d4e7: pop    rbx
    0x262d4e8: ret
    */
    xp2::unimplemented(0x262d4d0);
}

} // namespace xp2::GameEffects::Requirements
