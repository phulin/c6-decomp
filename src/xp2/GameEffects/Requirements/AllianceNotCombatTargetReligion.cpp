#include "xp2/GameEffects/Requirements/AllianceNotCombatTargetReligion.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b4900
void AllianceNotCombatTargetReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4900: ret
    */
    xp2::unimplemented(0x23b4900);
}

// XP2 pending 0x2437030
AllianceNotCombatTargetReligion::~AllianceNotCombatTargetReligion() {
    /* XP2 assembly
    0x2437030: push   rbx
    0x2437031: mov    rbx,rdi
    0x2437034: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437039: mov    rdi,rbx
    0x243703c: pop    rbx
    0x243703d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437030);
}

// XP2 pending 0x25b0d90
AllianceNotCombatTargetReligion::AllianceNotCombatTargetReligion() {
    /* XP2 assembly
    0x25b0d90: push   rbx
    0x25b0d91: mov    rbx,rdi
    0x25b0d94: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25b0d99: mov    rax,QWORD PTR [rip+0x1562d10]        # 3b13ab0 <vtable for GameEffects::Requirements::AllianceNotCombatTargetReligion+0xbd9e8>
    0x25b0da0: add    rax,0x10
    0x25b0da4: mov    QWORD PTR [rbx],rax
    0x25b0da7: pop    rbx
    0x25b0da8: ret
    */
    xp2::unimplemented(0x25b0d90);
}

} // namespace xp2::GameEffects::Requirements
