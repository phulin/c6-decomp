#include "xp2/GameEffects/Requirements/CivilizationLevel.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x2377b50
void CivilizationLevel::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2377b50: ret
    */
    xp2::unimplemented(0x2377b50);
}

// XP2 pending 0x2435020
CivilizationLevel::~CivilizationLevel() {
    /* XP2 assembly
    0x2435020: push   rbx
    0x2435021: mov    rbx,rdi
    0x2435024: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2435029: mov    rdi,rbx
    0x243502c: pop    rbx
    0x243502d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435020);
}

// XP2 pending 0x2506140
CivilizationLevel::CivilizationLevel() {
    /* XP2 assembly
    0x2506140: push   rbx
    0x2506141: mov    rbx,rdi
    0x2506144: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x2506149: mov    rax,QWORD PTR [rip+0x1613bc8]        # 3b19d18 <vtable for GameEffects::Requirements::CivilizationLevel+0xce9c0>
    0x2506150: add    rax,0x10
    0x2506154: mov    QWORD PTR [rbx],rax
    0x2506157: pop    rbx
    0x2506158: ret
    */
    xp2::unimplemented(0x2506140);
}

} // namespace xp2::GameEffects::Requirements
