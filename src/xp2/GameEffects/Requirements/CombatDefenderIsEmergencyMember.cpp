#include "xp2/GameEffects/Requirements/CombatDefenderIsEmergencyMember.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b4740
void CombatDefenderIsEmergencyMember::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b4740: ret
    */
    xp2::unimplemented(0x23b4740);
}

// XP2 pending 0x2436ff0
CombatDefenderIsEmergencyMember::~CombatDefenderIsEmergencyMember() {
    /* XP2 assembly
    0x2436ff0: push   rbx
    0x2436ff1: mov    rbx,rdi
    0x2436ff4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2436ff9: mov    rdi,rbx
    0x2436ffc: pop    rbx
    0x2436ffd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436ff0);
}

// XP2 pending 0x25afdd0
CombatDefenderIsEmergencyMember::CombatDefenderIsEmergencyMember() {
    /* XP2 assembly
    0x25afdd0: push   rbx
    0x25afdd1: mov    rbx,rdi
    0x25afdd4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25afdd9: mov    rax,QWORD PTR [rip+0x155bb80]        # 3b0b960 <vtable for GameEffects::Requirements::CombatDefenderIsEmergencyMember+0xb5a58>
    0x25afde0: add    rax,0x10
    0x25afde4: mov    QWORD PTR [rbx],rax
    0x25afde7: pop    rbx
    0x25afde8: ret
    */
    xp2::unimplemented(0x25afdd0);
}

} // namespace xp2::GameEffects::Requirements
