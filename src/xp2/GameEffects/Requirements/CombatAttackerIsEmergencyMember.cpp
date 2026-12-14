#include "xp2/GameEffects/Requirements/CombatAttackerIsEmergencyMember.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b4580
void CombatAttackerIsEmergencyMember::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4580: ret
    */
    xp2::unimplemented(0x23b4580);
}

// XP2 pending 0x2436fb0
CombatAttackerIsEmergencyMember::~CombatAttackerIsEmergencyMember() {
    /* XP2 assembly
    0x2436fb0: push   rbx
    0x2436fb1: mov    rbx,rdi
    0x2436fb4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2436fb9: mov    rdi,rbx
    0x2436fbc: pop    rbx
    0x2436fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436fb0);
}

// XP2 pending 0x25aee10
CombatAttackerIsEmergencyMember::CombatAttackerIsEmergencyMember() {
    /* XP2 assembly
    0x25aee10: push   rbx
    0x25aee11: mov    rbx,rdi
    0x25aee14: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25aee19: mov    rax,QWORD PTR [rip+0x155b9c8]        # 3b0a7e8 <vtable for GameEffects::Requirements::CombatAttackerIsEmergencyMember+0xb4aa0>
    0x25aee20: add    rax,0x10
    0x25aee24: mov    QWORD PTR [rbx],rax
    0x25aee27: pop    rbx
    0x25aee28: ret
    */
    xp2::unimplemented(0x25aee10);
}

} // namespace xp2::GameEffects::Requirements
