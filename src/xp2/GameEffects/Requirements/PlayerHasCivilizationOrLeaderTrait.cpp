#include "xp2/GameEffects/Requirements/PlayerHasCivilizationOrLeaderTrait.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2380280
void PlayerHasCivilizationOrLeaderTrait::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2380280: ret
    */
    xp2::unimplemented(0x2380280);
}

// XP2 pending 0x2380320
PlayerHasCivilizationOrLeaderTrait::~PlayerHasCivilizationOrLeaderTrait() {
    /* XP2 assembly
    0x2380320: push   rbx
    0x2380321: mov    rbx,rdi
    0x2380324: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2380329: mov    rdi,rbx
    0x238032c: pop    rbx
    0x238032d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2380320);
}

// XP2 pending 0x25210d0
PlayerHasCivilizationOrLeaderTrait::PlayerHasCivilizationOrLeaderTrait() {
    /* XP2 assembly
    0x25210d0: push   rbx
    0x25210d1: mov    rbx,rdi
    0x25210d4: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x25210d9: mov    rax,QWORD PTR [rip+0x15f8a58]        # 3b19b38 <vtable for GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait+0xcd300>
    0x25210e0: add    rax,0x10
    0x25210e4: mov    QWORD PTR [rbx],rax
    0x25210e7: pop    rbx
    0x25210e8: ret
    */
    xp2::unimplemented(0x25210d0);
}

} // namespace xp2::GameEffects::Requirements
