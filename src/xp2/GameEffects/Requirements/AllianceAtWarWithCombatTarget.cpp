#include "xp2/GameEffects/Requirements/AllianceAtWarWithCombatTarget.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23af840
void AllianceAtWarWithCombatTarget::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23af840: ret
    */
    xp2::unimplemented(0x23af840);
}

// XP2 pending 0x2436f90
AllianceAtWarWithCombatTarget::~AllianceAtWarWithCombatTarget() {
    /* XP2 assembly
    0x2436f90: push   rbx
    0x2436f91: mov    rbx,rdi
    0x2436f94: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2436f99: mov    rdi,rbx
    0x2436f9c: pop    rbx
    0x2436f9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436f90);
}

// XP2 pending 0x25a47f0
AllianceAtWarWithCombatTarget::AllianceAtWarWithCombatTarget() {
    /* XP2 assembly
    0x25a47f0: push   rbx
    0x25a47f1: mov    rbx,rdi
    0x25a47f4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25a47f9: mov    rax,QWORD PTR [rip+0x1566ab0]        # 3b0b2b0 <vtable for GameEffects::Requirements::AllianceAtWarWithCombatTarget+0xb5888>
    0x25a4800: add    rax,0x10
    0x25a4804: mov    QWORD PTR [rbx],rax
    0x25a4807: pop    rbx
    0x25a4808: ret
    */
    xp2::unimplemented(0x25a47f0);
}

} // namespace xp2::GameEffects::Requirements
